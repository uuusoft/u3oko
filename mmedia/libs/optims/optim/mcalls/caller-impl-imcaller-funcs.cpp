/**
\file       caller-impl-imcaller-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "-libs-optims-optim-mcalls-includes-int.hpp"
#include "caller-impl.hpp"
#include "mmedia/libs/utility/statistic/helpers/expanded-times-helpers.hpp"

namespace libs::optim::mcalls
{
auto
CallerImpl::mthreads_call (
  const ::libs::core::graph::NodeId& id_node,
  const MTFuncInfo&                  funct,
  ::libs::optim::io::MCallInfo&      info,
  syn::ExpandedTimes&                expand_time_algs,
  const std::uint16_t                athreads) -> void
{
  try
  {
    lock_type      lock (mtx_);
    const auto     ext_node_id { ::libs::core::graph::get_ext_node_id (id_node) };
    const auto     alg_name { funct.pfunc_->get_algoritm_name () };
    syn::AddOpTime exp_stat { expand_time_algs, ext_node_id, alg_name };

    mthreads_call_int (funct, info, athreads);
  }
  catch (const std::exception& excpt)
  {
    U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
  }
  catch (...)
  {
    U3_LOG_DATA_EXCEPT ("what:...");
  }
}


auto
CallerImpl::set_count_threads (std::uint16_t count) -> void
{
  U3_XLOG_MARK ("update the number of work threads {}", count);
  lock_type lock { mtx_ };
  ::libs::utility::utils::check_bounds_inplace< std::uint16_t > (count, 1, consts::max_threads);
  stop_and_wait_threads ();
  max_threads_ = count;
  create_threads ();
}


auto
CallerImpl::get_count_threads () const -> std::uint16_t
{
  lock_type lock { mtx_ };
  return max_threads_;
}
}   // namespace libs::optim::mcalls
