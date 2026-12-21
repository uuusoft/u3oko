/**
\file       modules-appl-main.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Базовый файл системы, для загрузки всех связанных с ней модулей
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"

#ifdef U3_OS_WIN32_DESKTOP
// EAI-REFACT
#  include <shellscalingapi.h>
#endif

#include <regex>
#include "-module-appl-includes-int.hpp"
#include "modules-appl.hpp"

auto
signal_abort_process (int signal) -> void
{
  constexpr std::uint32_t             abort_cycle { 128 };
  static std::atomic< std::uint32_t > abort_counter { 0 };
  if (0 == abort_counter % abort_cycle)
  {
    U3_XLOG_WARN ("START ABORT process signal:{} counter:{} cycle:{}", signal, abort_counter.load (), abort_cycle);
    // std::abort ();   // debug
    std::exit (signal);
  }
  ++abort_counter;
}


auto
signal_stop_process (int signal) -> void
{
  constexpr std::uint32_t             stop_cycle { 128 };
  static std::atomic< std::uint32_t > stop_counter { 0 };
  if (::modules::mappl::g_module_appl && ::modules::mappl::g_module_appl->impl () && 0 == stop_counter)
  {
    U3_XLOG_MARK ("START STOP process signal:{} counter:{} cycle:{}", signal, stop_counter.load (), stop_cycle);
    ::modules::mappl::g_module_appl->impl ()->appl_force_stop ();   // Без затей и блокировок, просто выставляем флаг.
  }
  else
  {
    U3_XLOG_MARK ("WAIT STOP process signal:{} counter:{} cycle:{}", signal, stop_counter.load (), stop_cycle);
    if (stop_counter > stop_cycle)
    {
      // std::abort ();   // debug
      signal_abort_process (signal);
    }
  }
  ++stop_counter;
}


auto
prepare_process () -> void
{
  U3_CALL_TRACE_DBG;
  ::libs::ilink::appl::base::register_events_for_module ();
  auto istorage { ::libs::iproperties::helpers::get_storage () };

  istorage->set_prop (::modules::mappl::syn::keys::demons, std::make_shared< ::modules::mappl::syn::IDemonsProperty > ());
  // основной поток практически ничего не делает, кроме реакции на сбои и прочее, поэтому приоритет у него наивысшый
  ::libs::utility::thread::set_thread_priority (std::this_thread::get_id (), ::libs::utility::thread::Priorities::time_critical);

#ifdef U3_OS_WIN32_DESKTOP
  SetProcessDpiAwareness (PROCESS_SYSTEM_DPI_AWARE);
  ::libs::utility::platforms::win32::add_process_privilage ();

  // debug
  // SetErrorMode (0);
  // Флаг _CRTDBG_CHECK_ALWAYS_DF резко замедляет выполнение кода, возможно его стоит включать в исключительных случаях
  //_CrtSetDbgFlag (_CRTDBG_ALLOC_MEM_DF /*| _CRTDBG_CHECK_ALWAYS_DF*/ | _CRTDBG_CHECK_CRT_DF | _CRTDBG_LEAK_CHECK_DF);
  SetErrorMode (SEM_NOGPFAULTERRORBOX | SEM_FAILCRITICALERRORS);
#endif

#if defined(U3_OS_WIN32_DESKTOP) || defined(U3_OS_GNU_LINUX) || defined(U3_OS_RASPBERRY) || defined(U3_OS_MACX_DESKTOP) || defined(U3_OS_ORANGE_PI)
  istorage->set_prop (::modules::mappl::syn::keys::general, std::make_shared< ::modules::mappl::syn::ISystemProperty > ());
  istorage->set_prop (::modules::mappl::syn::keys::specific, std::make_shared< ::libs::iproperties::vers::system::SystemWin32Property > ());
#elif defined(U3_OS_ANDROID)
#else
#  error select OS
#endif
}


auto
init_process (int argc, char* argv[]) -> void
{
  const std::string curfolder = ::libs::iproperties::appl_paths::get_current_folder ();
  U3_CALL_TRACE_INFO ("argc:{} curfolder{}", argc, curfolder);
  ::modules::mappl::up_links (curfolder, argc, argv);
  ::libs::utility::checks::throw_if (false == ::modules::mappl::check_process (), "call check_process");

  ::modules::mappl::g_module_appl = std::make_shared< ::libs::link::appl::IApplicationProxy > (curfolder, ::modules::mappl::g_init_appl.lib_name_);
  ::modules::mappl::g_module_appl->impl ()->appl_init (::modules::mappl::g_init_appl);
}


auto
work_process () -> void
{
  ::modules::mappl::g_module_appl->impl ()->appl_work ();
}


auto
deinit_impl_application () -> void
{
  U3_CALL_TRACE;
  auto applimpl = ::modules::mappl::g_module_appl->impl ();
  ::libs::utility::checks::throw_if (nullptr == applimpl);
  applimpl->appl_deinit ();
}


auto
deinit_properties () -> void
{
  U3_CALL_TRACE;
  const auto& istorage { ::libs::iproperties::helpers::get_storage () };
  ::libs::utility::checks::throw_if (nullptr == istorage);
  istorage->reset_prop (::modules::mappl::syn::keys::general);
  // istorage->reset_prop (::modules::mappl::syn::keys::demons);
}


auto
deinit_links () -> void
{
  U3_CALL_TRACE;
  ::libs::ilink::LinkCreatorProxy::raw_ptr lproxy { ::libs::ilink::LinkCreatorProxy::instance () };
  ::libs::utility::checks::throw_ifn (lproxy);
  // lproxy->impl ()->close_all ();
}


auto
deinit_process () -> void
{
  U3_CALL_TRACE;
  deinit_impl_application ();
  deinit_properties ();
  deinit_links ();
}


auto
setup_signals_catch () -> void
{
  U3_CALL_TRACE;
  std::signal (SIGINT, signal_stop_process);
  std::signal (SIGTERM, signal_stop_process);
  std::signal (SIGILL, signal_stop_process);
  std::signal (SIGFPE, signal_stop_process);
  std::signal (SIGSEGV, signal_stop_process);
  std::signal (SIGABRT, signal_stop_process);
  // std::signal (SIGILL, signal_abort_process);
  // std::signal (SIGFPE, signal_abort_process);
  // std::signal (SIGSEGV, signal_abort_process);
  // std::signal (SIGABRT, signal_abort_process);
}


extern "C" BOOST_SYMBOL_EXPORT auto
main_impl (int argc, char* argv[]) -> int
{
  U3_CALL_TRACE;
  int ret { 0 };

  try
  {
    setup_signals_catch ();
    prepare_process ();
    init_process (argc, argv);
    work_process ();
  }
  catch (boost::interprocess::interprocess_exception& excpt)
  {
    U3_XLOG_ERROR ("interprocess what:{}", std::string (boost::diagnostic_information (excpt)));
    ret = -1;
  }
  catch (boost::exception& excpt)
  {
    U3_XLOG_ERROR ("boost what:{}", std::string (boost::diagnostic_information (excpt)));
    ret = -2;
  }
  catch (std::exception& excpt)
  {
    U3_XLOG_ERROR ("what:{}", excpt.what ());
    ret = -3;
  }
  catch (...)
  {
    U3_XLOG_ERROR ("what:...");
    ret = -4;
  }

  deinit_process ();
  return ret;
}

#if 0
const std::string kernel_code = R"(
    __kernel void vec_add(__global const float* a,
                          __global const float* b,
                          __global float* c) {
        int id = get_global_id(0);
        c[id] = a[id] + b[id];
})";
#endif

#if (U3_ENABLED_VULKAN_SUPPORT)
using LibHandle = void*;

LibHandle
loadVulkanLib ()
{
  LibHandle lib = dlopen ("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
  return lib ? lib : dlopen ("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
}

void*
getProc (LibHandle lib, const char* name)
{
  return dlsym (lib, name);
}

void
closeVulkanLib (LibHandle lib)
{
  if (lib)
    dlclose (lib);
}

bool
isVulkanComputeSupported ()
{
  LibHandle lib = loadVulkanLib ();
  if (!lib)
    return false;   // Vulkan loader not installed

  auto vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr) getProc (lib, "vkGetInstanceProcAddr");
  if (!vkGetInstanceProcAddr)
  {
    closeVulkanLib (lib);
    return false;
  }

  auto vkCreateInstance = (PFN_vkCreateInstance) vkGetInstanceProcAddr (nullptr, "vkCreateInstance");
  if (!vkCreateInstance)
  {
    closeVulkanLib (lib);
    return false;
  }

  // 1. Create a minimal headless instance
  VkApplicationInfo appInfo {};
  appInfo.sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.apiVersion = VK_API_VERSION_1_1;   // Adjust to your minimum required version (e.g., 1.0, 1.2, 1.3)

  VkInstanceCreateInfo createInfo {};
  createInfo.sType            = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  VkInstance instance = VK_NULL_HANDLE;
  if (vkCreateInstance (&createInfo, nullptr, &instance) != VK_SUCCESS)
  {
    closeVulkanLib (lib);
    return false;   // No compatible ICD/driver found
  }

  // Load instance-level functions needed for inspection
  auto vkEnumeratePhysicalDevices               = (PFN_vkEnumeratePhysicalDevices) vkGetInstanceProcAddr (instance, "vkEnumeratePhysicalDevices");
  auto vkGetPhysicalDeviceProperties            = (PFN_vkGetPhysicalDeviceProperties) vkGetInstanceProcAddr (instance, "vkGetPhysicalDeviceProperties");
  auto vkGetPhysicalDeviceQueueFamilyProperties = (PFN_vkGetPhysicalDeviceQueueFamilyProperties) vkGetInstanceProcAddr (instance, "vkGetPhysicalDeviceQueueFamilyProperties");
  auto vkDestroyInstance                        = (PFN_vkDestroyInstance) vkGetInstanceProcAddr (instance, "vkDestroyInstance");

  // 2. Check for physical devices
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices (instance, &deviceCount, nullptr);
  if (deviceCount == 0)
  {
    vkDestroyInstance (instance, nullptr);
    closeVulkanLib (lib);
    return false;
  }

  std::vector< VkPhysicalDevice > devices (deviceCount);
  vkEnumeratePhysicalDevices (instance, &deviceCount, devices.data ());

  bool hasComputeDevice = false;

  // 3. Inspect devices for Compute Queue support
  for (const auto& device : devices)
  {
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties (device, &props);

    // Optional: Skip CPU software rasterizers (like SwiftShader or llvmpipe) if you strictly want hardware GPU compute
    if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU)
    {
      continue;
    }

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties (device, &queueFamilyCount, nullptr);
    std::vector< VkQueueFamilyProperties > queueFamilies (queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties (device, &queueFamilyCount, queueFamilies.data ());

    for (const auto& qf : queueFamilies)
    {
      if (qf.queueFlags & VK_QUEUE_COMPUTE_BIT)
      {
        std::cout << "Compatible compute device found: " << props.deviceName << "\n";
        hasComputeDevice = true;
        break;
      }
    }
    if (hasComputeDevice)
      break;
  }

  vkDestroyInstance (instance, nullptr);
  closeVulkanLib (lib);
  return hasComputeDevice;
}
#endif

auto
main (int argc, char* argv[]) -> int
{
#if 0
  // 1. Discover AMD OpenCL platform and GPU device
  std::vector< cl::Platform > platforms;
  cl::Platform::get (&platforms);
  if (platforms.empty ())
  {
    std::cerr << "No OpenCL platforms found.\n";
    return 1;
  }

  cl::Device gpu_device;
  bool       found_gpu = false;
  for (const auto& p : platforms)
  {
    std::vector< cl::Device > devices;
    p.getDevices (CL_DEVICE_TYPE_GPU, &devices);
    if (!devices.empty ())
    {
      gpu_device = devices[0];
      found_gpu  = true;
      break;
    }
  }

  if (!found_gpu)
  {
    std::cerr << "No GPU device found. Check your ROCm/OpenCL driver.\n";
    return 1;
  }

  std::cout << "Running on: " << gpu_device.getInfo< CL_DEVICE_NAME > () << "\n";

  // 2. Create Context and Command Queue
  cl::Context      context (gpu_device);
  cl::CommandQueue queue (context, gpu_device);

  // 3. Build Kernel
  cl::Program program (context, kernel_code);
  program.build ({ gpu_device });
  cl::Kernel kernel (program, "vec_add");

  // 4. Prepare Data and Device Buffers
  const size_t         N = 1024;
  std::vector< float > h_a (N, 1.5f);
  std::vector< float > h_b (N, 2.5f);
  std::vector< float > h_c (N, 0.0f);

  cl::Buffer d_a (context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, sizeof (float) * N, h_a.data ());
  cl::Buffer d_b (context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, sizeof (float) * N, h_b.data ());
  cl::Buffer d_c (context, CL_MEM_WRITE_ONLY, sizeof (float) * N);

  // 5. Execute Kernel
  kernel.setArg (0, d_a);
  kernel.setArg (1, d_b);
  kernel.setArg (2, d_c);
  queue.enqueueNDRangeKernel (kernel, cl::NullRange, cl::NDRange (N));

  // 6. Read Back Results
  queue.enqueueReadBuffer (d_c, CL_TRUE, 0, sizeof (float) * N, h_c.data ());

  std::cout << "Result[0] = " << h_c[0] << " (Expected: 4.0)\n";

#endif
#if (U3_ENABLED_VULKAN_SUPPORT)
  // U3_XLOG_DEV ("isVulkanComputeSupported:{}", isVulkanComputeSupported ());
#endif
  return main_impl (argc, argv);
}
