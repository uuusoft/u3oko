/**
\file       gen-vgen-filter-dll-ictrldriverdshow.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-gen-vgen-includes-int.hpp"
#include "gen-vgen-info-filter-dll.hpp"
#include "gen-vgen-filter-dll.hpp"
#include "mmedia/services/doptim/-doptim-includes.hpp"

namespace dnodes::sources::gen_vgen
{
auto
Filter::update_source_driver_exactly (
  InfoFilter*        finfo,
  const std::string& impl_name) -> void
{
  U3_CALL_TRACE_INFO ("imp_name:{}", impl_name);
  ::libs::utility::checks::throw_if (impl_name.empty ());

  std::unique_lock< InfoFilter::sync_type > lock (finfo->wdmtx_, consts::ms_wait_capture_device);
  ::libs::utility::checks::throw_ifn (lock.owns_lock (), U3_FORMAT ("update source driver :{}", impl_name));

  finfo->proxy2hardware_.init (impl_name);

  auto driver { finfo->proxy2hardware_.get_source_impl () };
  if (!driver)
  {
    U3_XLOG_ERROR ("failed get source impl for freeze");
    return;
  }

  frozen_dlls_.add (impl_name, finfo->proxy2hardware_.get_source_impl_lib ());
  driver->init ();

  auto pdemons { ::libs::iproperties::helpers::cast_prop_demons () };

  finfo->links_props_.pdriver2buf_ = pdemons->get_bufs_lockfree ();
  finfo->links_props_.pdriver2mem_ = pdemons->get_mem_lockfree ();

  ::libs::utility::checks::throw_if (false == (bool) finfo->links_props_.pdriver2buf_);
  ::libs::utility::checks::throw_if (false == (bool) finfo->links_props_.pdriver2mem_);
  //::dnodes::sources::gen_lib::SourceImplInfo
  driver->update_source_info ({ finfo->rprops_, finfo->capture_props_, &finfo->links_props_ });
  driver->start ();
}


auto
Filter::update_source_driver (InfoFilter* finfo) -> void
{
  U3_CALL_TRACE;
  // Тут обработчик исключения, т.к. одно исключение допустимо для переключения на фальшивый драйвер в нормальной ситуации
  try
  {
    update_source_driver_exactly (finfo, finfo->rprops_->name_impl_dll_);
    return;
  }
  catch (std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }

  // у фальшивого драйвера все всегда должно быть нормально
  update_source_driver_exactly (finfo, "vss_fake_vgen");
}


auto
Filter::init_pts (syn::ConnectInfo* info) -> void
{
  info->count_ins_  = 0;
  info->count_outs_ = 1;

  info->outs_[0].set_info (::libs::icore::impl::base::obj::PointState::enabled);
}
}   // namespace dnodes::sources::gen_vgen
