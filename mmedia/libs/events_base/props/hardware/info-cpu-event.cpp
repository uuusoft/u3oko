/**
\file       info-cpu-event.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../-events-base-includes-int.hpp"
#include "info-cpu-event.hpp"

namespace libs::events_base::props::hardware
{
InfoCPUEvent::InfoCPUEvent (
  const Acessor&,
  const syn::CpuExts& cpu,
  const syn::GpuExts& gpu,
  const std::uint32_t count_cpu) :
  count_cpu_ (count_cpu),
  cpu_ (cpu),
  gpu_ (gpu)
{
  sync_val2txt ();
}


auto
InfoCPUEvent::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return InfoCPUEvent::gen_get_mid ();
}


auto
InfoCPUEvent::get_cpu_type () const -> syn::CpuExts
{
  return cpu_;
}


auto
InfoCPUEvent::set_cpu_type (const syn::CpuExts& type) -> void
{
  cpu_ = type;
  sync_val2txt ();
}


auto
InfoCPUEvent::get_cpu_count () const -> std::uint32_t
{
  return count_cpu_;
}


auto
InfoCPUEvent::set_cpu_count (const std::uint32_t count_cpu) -> void
{
  count_cpu_ = count_cpu;
}


auto
InfoCPUEvent::get_gpu_type () const -> syn::GpuExts
{
  return gpu_;
}


auto
InfoCPUEvent::set_gpu_type (const syn::GpuExts& type) -> void
{
  gpu_ = type;
  sync_val2txt ();
}


auto
InfoCPUEvent::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< InfoCPUEvent > (this, deep);
}


auto
InfoCPUEvent::load_json_int (const ::boost::json::object& obj) -> void
{
  super::load_json_int (obj);

  text_simd_ = obj.at ("text_simd").as_string ();
  cpu_       = ::libs::utility::casts::static_cast_helper< syn::CpuExts > (::libs::utility::json::get_uint32 (obj.at ("cpu")));
  count_cpu_ = ::libs::utility::json::get_uint32 (obj.at ("count_cpu"));
  gpu_       = ::libs::utility::casts::static_cast_helper< syn::GpuExts > (::libs::utility::json::get_uint32 (obj.at ("gpu")));
  cpu_info_  = ::libs::utility::json::get_string (obj.at ("cpu_info"));
  gpu_info_  = ::libs::utility::json::get_string (obj.at ("gpu_info"));
}


auto
InfoCPUEvent::save_json_int (::boost::json::object& obj) const -> void
{
  super::save_json_int (obj);

  obj["text_simd"] = text_simd_;
  obj["cpu"]       = std::to_underlying (cpu_);
  obj["count_cpu"] = count_cpu_;
  obj["gpu"]       = std::to_underlying (gpu_);
  obj["cpu_info"]  = ::libs::utility::json::to_string (cpu_info_);
  obj["gpu_info"]  = ::libs::utility::json::to_string (gpu_info_);
}


auto
InfoCPUEvent::get_cpu_json () const -> std::string
{
  return cpu_info_;
}


auto
InfoCPUEvent::set_cpu_json (const std::string& val) -> void
{
  //::libs::utility::checks::assert_soft (false == ::libs::utility::json::is_valid_json (val), U3_FORMAT ("{}", val));
  cpu_info_ = val;
}


auto
InfoCPUEvent::get_gpu_json () const -> std::string
{
  return gpu_info_;
}


auto
InfoCPUEvent::set_gpu_json (const std::string& val) -> void
{
  //::libs::utility::checks::assert_soft (false == ::libs::utility::json::is_valid_json (val), U3_FORMAT ("{}", val));
  gpu_info_ = val;
}


auto
InfoCPUEvent::sync_txt2val_int () -> void
{
  ::libs::utility::sys::cpu::TextExtCpu texter;
  cpu_ = texter.get_val (text_simd_);
}


auto
InfoCPUEvent::sync_val2txt_int () -> void
{
  ::libs::utility::sys::cpu::TextExtCpu texter;
  text_simd_ = texter.get_text (cpu_);
}


auto
InfoCPUEvent::copy_int (const IEvent::craw_ptr src) -> void
{
  auto dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< InfoCPUEvent > (src);
  super::copy_int (src);

  text_simd_ = dsrc->text_simd_;
  cpu_       = dsrc->cpu_;
  count_cpu_ = dsrc->count_cpu_;
  gpu_       = dsrc->gpu_;
  cpu_info_  = dsrc->cpu_info_;
  gpu_info_  = dsrc->gpu_info_;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
InfoCPUEvent::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoEvent", super);
  arh& BOOST_SERIALIZATION_NVP (text_simd_);
  arh& BOOST_SERIALIZATION_NVP (cpu_);
  arh& BOOST_SERIALIZATION_NVP (count_cpu_);
  arh& BOOST_SERIALIZATION_NVP (gpu_);
  arh& BOOST_SERIALIZATION_NVP (cpu_info_);
  arh& BOOST_SERIALIZATION_NVP (gpu_info_);
}
#endif
}   // namespace libs::events_base::props::hardware

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::hardware::InfoCPUEvent);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::hardware::InfoCPUEvent);
