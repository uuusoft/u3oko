/**
\file       desk-vgen-source-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.06.2016
*/
#include "-desk-vgen-includes-int.hpp"
#include "desk-vgen-source-impl.hpp"

namespace dnodes::sources::desk_vgen
{
SourceImpl::SourceImpl ()
{
#ifdef U3_OS_WIN32_DESKTOP
  impl_ = std::make_unique< impls::win32::CaptureDeskImplWin32 > ();
#elif defined(U3_OS_ANDROID)
  impl_ = std::make_unique< impls::android::CaptureDeskImplAndroid > ();
#elif defined(U3_OS_GNU_LINUX) || defined(U3_OS_RASPBERRY) || defined(U3_OS_ORANGE_PI)
#  ifndef U3_EXTLIB_WLSCREENCAPT_FORCE_SKIP_USE
  // impl_ = std::make_unique< impls::linux::x11::CaptureDeskImplLinux > ();
  impl_ = std::make_unique< impls::linux::wl::CaptureDeskImplLinux > ();
#  else
#  endif
#elif defined(U3_OS_MACX_DESKTOP)
  impl_ = std::make_unique< impls::mac::CaptureDeskImplMac > ();
#else
#  pragma error "os selected";
#endif
}


SourceImpl::~SourceImpl ()
{
  free_int ();
}


auto
SourceImpl::init_int () -> void
{
}


auto
SourceImpl::start_int () -> void
{
}


auto
SourceImpl::stop_int () -> void
{
}


auto
SourceImpl::get_sources_int (std::vector< syn::DataSourceInfo >& sources) -> void
{
  sources.emplace_back (
    "screens",
    libs::events_media::events::DataSources::video,
    0,
    1);
}


auto
SourceImpl::get_raw_data_int (
  syn::pkeys2bufs_type& bufs,
  syn::tevents_type*    events) -> void
{
  auto& buf { (*bufs)[::services::dbufs::video::consts::offs::raw] };
  buf->set_flag (::services::dbufs::BufFlags::empty, true);

  if (!rgb_buf_)
  {
    rgb_buf_ = ::libs::iproperties::helpers::cast_prop_demons ()->get_mem_lockfree ()->impl ()->alloc (0);
  }

  CaptureDeskInfo capinfo (rgb_buf_);
  impl_->get_buf (srcimpinfo_, capinfo);

  if (rgb_buf_->get ())
  {
    buf->buf_alloc (
      ::services::dbufs::video::AllocParams (
        capinfo.width_dest_,
        capinfo.height_dest_,
        capinfo.stride_dest_,
        ::libs::utility::uids::minor::id_val::rgb24,
        services::dbufs::video::DimChecks::disable));

    ::libs::utility::checks::throw_if (rgb_buf_->get_size () < capinfo.size_dest_data_, "buffer too small");
    ::libs::utility::mem::mem_copy_raw (rgb_buf_->get (), buf->get_buf (), capinfo.size_dest_data_);
    buf->set_flag (::services::dbufs::BufFlags::empty, false);
    buf->set_mem_var (::services::dbufs::MemVars::size_data, capinfo.size_dest_data_);
  }
}


auto
SourceImpl::set_cpu_int (syn::CpuExts current_optim) -> void
{
}


auto
SourceImpl::free_int () -> void
{
  stop ();
}


auto
SourceImpl::update_source_info_int (const syn::SourceImplInfo& info) -> void
{
}
}   // namespace dnodes::sources::desk_vgen
