/**
\file       isource-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.06.2016
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-gen-lib-includes-int.hpp"
#include "isource-impl.hpp"

namespace dnodes::sources::gen_lib
{
auto
ISourceImpl::init () -> void
{
  try
  {
    init_int ();
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::start () -> void
{
  try
  {
    if (is_source_started ())
    {
      return;
    }

    started_ = true;
    start_int ();
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::stop () -> void
{
  try
  {
    if (!is_source_started ())
    {
      return;
    }

    started_         = false;
    send_interfaces_ = false;
    stop_int ();
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::get_sources (std::vector< syn::DataSourceInfo >& sources) -> void
{
  try
  {
    sources.clear ();
    get_sources_int (sources);
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::get_raw_data (
  syn::pkeys2bufs_type& bufs,
  syn::tevents_type*    events) -> void
{
  try
  {
    get_raw_data_int (bufs, events);
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::set_cpu (syn::CpuExts cpu) -> void
{
  try
  {
    simd_ = cpu;
    set_cpu_int (cpu);
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::update_source_info (const SourceImplInfo& info) -> void
{
  try
  {
    const bool started { is_source_started () };
    if (started)
    {
      stop ();
    }

    srcimpinfo_ = info;
    update_source_info_int (info);

    if (started)
    {
      start ();
    }
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
}


auto
ISourceImpl::is_source_started () -> bool
{
  return is_source_started_int ();
}


auto
ISourceImpl::is_source_started_int () -> bool
{
  return started_;
}
}   // namespace dnodes::sources::gen_lib
