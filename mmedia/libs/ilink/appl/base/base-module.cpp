/**
\file       base-module.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../-libs-ilink-includes-int.hpp"
#include "../-libs-ilink-appl-includes-int.hpp"
#include "base-module.hpp"

namespace libs::ilink::appl::base::consts::placeholders
{
// clang-format off
inline const std::string machine_name   { "U3_XML_ID___MACHINE__________NAME__________ID__________PLACEHOLDER" };
inline const std::string machine_guid   { "U3_XML_ID___MACHINE__________GUID__________ID__________PLACEHOLDER" };
// clang-format on
}   // namespace libs::ilink::appl::base::consts::placeholders

namespace libs::ilink::appl::base
{
BaseModule::BaseModule ()
{
  register_events_for_module ();
}

BaseModule::~BaseModule ()
{
  U3_CALL_TRACE_DBG;
  // debug
  links_.reset ();
  paths_.reset ();
  mthreads_.reset ();
  logger_.reset ();
}


auto
register_events_for_module () -> void
{
  ::libs::events::register_events_in_archives ();
  ::libs::events_base::register_events_in_archives ();
  ::libs::events_log::events::register_events_in_archives ();
  ::libs::events_msg::events::register_events_in_archives ();
  ::libs::events_gui::events::register_events_in_archives ();
  ::libs::events_media::events::register_events_in_archives ();
  ::libs::events_http::events::register_events_in_archives ();
  ::libs::events_storage::events::register_events_in_archives ();
  ::libs::events_user::events::register_events_in_archives ();
}


auto
update_template_for_application (
  const std::string& path2folder,
  const std::string& name) -> void
{
  const auto                          bcid { boost::uuids::random_generator () () };
  const ::libs::utility::utils::cuuid machine_cid (bcid);

  const ::libs::utility::strings::syn::replace_val_type tmps2vals[] = {
    { consts::placeholders::machine_name, ::libs::utility::utils::to_string (machine_cid) },
    { consts::placeholders::machine_guid, ::boost::lexical_cast< std::string > (machine_cid.get_raw_uuid_vals ()) }
  };

  if (::libs::utility::files::replace_strings_in_files (
        path2folder,
        tmps2vals,
        std::size (tmps2vals)) <= 0)
  {
    ::libs::utility::checks::test (false, U3_FORMAT ("failed, zero replace in templates {}", path2folder));
  }
}


void
BaseModule::load_events_props ()
{
  const std::string                        name ("sign-ready-init-appl.xml");
  ::libs::iproperties::xml::InitLoaderInfo helper_info (paths_);
  ::libs::iproperties::xml::Loader         helper_xml (helper_info);
  const auto                               active_paths { paths_->get_path (::libs::iproperties::appl_paths::Paths::active_appl_module) };

  if (!helper_xml.is_file_exist (name, ::libs::iproperties::appl_paths::Paths::active_appl_module))
  {
    U3_XLOG_MARK ("file {} not found -> create new application instance", name, active_paths);
    const auto templates_paths { paths_->get_path (libs::iproperties::appl_paths::Paths::templates_appl_module) };
    U3_XLOG_MARK ("prepare assets {} to folder {}", templates_paths, active_paths);

    ::libs::iproperties::xml::helpers::copy_files (
      helper_xml,
      libs::iproperties::appl_paths::Paths::templates_appl_module,
      "",
      active_paths);

    U3_XLOG_MARK ("update templates for new application instance");
    update_template_for_application (active_paths, name);
  }

  try
  {
    ::libs::ilink::appl::helpers::load_event_from_json_file (active_paths, appl_event_props_.hardware_info_);
    ::libs::ilink::appl::helpers::load_event_from_json_file (active_paths, appl_event_props_.module_log_);
    ::libs::ilink::appl::helpers::load_event_from_json_file (active_paths, appl_event_props_.storage_module_);
  }
  catch (const std::exception& excpt)
  {
    U3_XLOG_ERROR ("what:{}", excpt.what ());
  }

  {
    auto* log_appl { ::libs::iproperties::helpers::cast_event< syn::PropertyLogModuleEvent > (appl_event_props_.module_log_) };
    syn::log::g_log_level = ::libs::events_base::props::modules::log::from_raw_val (log_appl->get_val (syn::LogVals::log_level));
  }
}

std::string
deviceTypeToString (VkPhysicalDeviceType type)
{
  switch (type)
  {
  case VK_PHYSICAL_DEVICE_TYPE_OTHER:
    return "Other";
  case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
    return "Integrated GPU";
  case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
    return "Discrete GPU";
  case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
    return "Virtual GPU";
  case VK_PHYSICAL_DEVICE_TYPE_CPU:
    return "CPU";
  default:
    return "Unknown";
  }
}


std::string
physicalDevicePropertiesToString (const VkPhysicalDeviceProperties& props)
{
  std::ostringstream oss;

  // Decode Vulkan API version
  uint32_t major = VK_API_VERSION_MAJOR (props.apiVersion);
  uint32_t minor = VK_API_VERSION_MINOR (props.apiVersion);
  uint32_t patch = VK_API_VERSION_PATCH (props.apiVersion);

  oss << "Device Name:    " << props.deviceName << "\n"
      << "Device Type:    " << deviceTypeToString (props.deviceType) << "\n"
      << "API Version:    " << major << "." << minor << "." << patch << "\n"
      << "Driver Version: " << props.driverVersion << "\n"
      << "Vendor ID:      0x" << std::hex << std::uppercase << props.vendorID << "\n"
      << "Device ID:      0x" << props.deviceID << std::dec << "\n";

  // Optional: Add key limits (e.g., for compute shaders)
  oss << "Max Compute Shared Memory: "
      << props.limits.maxComputeSharedMemorySize << " bytes\n"
      << "Max Compute Workgroup Invocations: "
      << props.limits.maxComputeWorkGroupInvocations << "\n";

  return oss.str ();
}


auto
BaseModule::update_events_props () -> void
{
  auto*                           orinfo { ::libs::iproperties::helpers::get_shared_prop_os () };
  syn::ISharedProperty::lock_type lock { orinfo->get_sync () };
  if (orinfo->get_appl_lockfree ())
  {
    return;
  }

  auto* main_appl { ::libs::iproperties::helpers::cast_event< syn::ApplicationProp > (appl_event_props_.main_appl_properties_) };
  auto* log_appl { ::libs::iproperties::helpers::cast_event< syn::PropertyLogModuleEvent > (appl_event_props_.module_log_) };
  auto* hardware_info { ::libs::iproperties::helpers::cast_event< syn::InfoCPUEvent > (appl_event_props_.hardware_info_) };
  // auto* storage_appl = ::libs::iproperties::helpers::cast_event< ::libs::events_base::props::modules::storage::PropertyStorageModuleEvent > (appl_event_props_.storage_module_);

  orinfo->set_appl_lockfree (main_appl);
  orinfo->set_log_lockfree (log_appl);
  orinfo->set_paths_lockfree (paths_);

  if (::libs::utility::sys::cpu::CpuExts::max == hardware_info->get_cpu_type ())
  {
    U3_XLOG_MARK ("update CPU extension:{}", std::to_underlying (cpu_informer_.get_max ()));
    hardware_info->set_cpu_type (cpu_informer_.get_max ());
  }
  if (0 == hardware_info->get_cpu_count ())
  {
    hardware_info->set_cpu_count (sys_info_->count_cpu ());
  }

#if 1
  {
#  if 0
    /**
     * Information about the current device.
     *
     * @return vk::PhysicalDeviceProperties containing information about the
     *device
     **/
    vk::PhysicalDeviceProperties getDeviceProperties() const;

    /**
     * List the devices available in the current vulkan instance.
     *
     * @return vector of physical devices containing their respective properties
     **/
    std::vector<vk::PhysicalDevice> listDevices() const;

    /**
     * The current Vulkan instance.
     *
     * @return a shared pointer to the current Vulkan instance held by this
     *object
     **/
    std::shared_ptr<vk::Instance> getVkInstance() const;
#  endif

    kp::Manager mngr;
    auto        props   = mngr.getDeviceProperties ();
    auto        devices = mngr.listDevices ();

    const auto device_info = physicalDevicePropertiesToString (props);


    hardware_info->set_gpu_json (U3_FORMAT ("{}", device_info));

    hardware_info->set_cpu_json ("{wtf-cpu-info:'test2'}");
  }
#endif

  {
    mthreads_ = std::make_shared< ::libs::optim::mcalls::CallerImpl > ();
    mthreads_->set_count_threads (::libs::optim::mcalls::get_count_work_threads_by_count_cpu (hardware_info->get_cpu_count ()));
    orinfo->set_mcalls_lockfree (mthreads_);
  }
}


auto
BaseModule::get_recv_link () -> recv_links_type
{
  auto ret { get_recv_link_int () };
  ::libs::utility::checks::test (false == ret.empty (), "BaseModule::get_recv_link empty ret");
  return ret;
}
}   // namespace libs::ilink::appl::base
