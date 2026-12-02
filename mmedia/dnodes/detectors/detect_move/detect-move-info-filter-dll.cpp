/**
\file       detect-move-info-filter-dll.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "-detect-move-includes-int.hpp"
#include "detect-move-info-filter-dll.hpp"
#include "detect-move-filter-dll.hpp"

namespace dnodes::detectors::detect_move
{
InfoFilter::InfoFilter ()
{
  init ();
}


void
InfoFilter::init ()
{
  rprops_ = ::libs::iproperties::helpers::create_event_in_list< syn::VideoDetectProp > (ef_props_);
  // str2props_.insert ({ ef_props_.front ()->get_mid (), rprops_ });
  str2props_[ef_props_.front ()->get_mid ()] = rprops_;

  {
    syn::InfoBuffVideoDiffProp detect_prop;

    detect_prop.op_.enable_        = true;
    detect_prop.op_.bound_filling_ = rprops_->bound_;
    detect_prop.op_.val_filling_   = ::dnodes::detectors::detect_move::consts::val_filling;
    detect_prop.bindx_diff_        = rprops_->bufs_.indx_dbuf_;

    diff_props_.diffs_.clear ();
    diff_props_.diffs_.emplace_back (rprops_->bufs_.indx_sbuf_, detect_prop);
    diff_impl_.init ();
    diff_impl_.set_props (&diff_props_);
  }

  {
    auto morph_op = libs::events_base::props::videos::generic::morph::str2type_morph_op (rprops_->id_morph_op_);

    syn::MorphOperationParams morph_param (
      morph_op,
      rprops_->size_core_morph_op_,
      0,
      ::dnodes::detectors::detect_move::consts::val_filling);

    syn::MorphBuffInfo morph_info (
      rprops_->bufs_.indx_dbuf_,
      rprops_->bufs_.indx_dbuf_,
      std::vector< syn::MorphOperationParams > (1, morph_param));

    mops_props_.diffs_.clear ();
    mops_props_.diffs_.push_back (morph_info);
    mops_impl_.init ();
    mops_impl_.set_props (&mops_props_);
  }
}


void
InfoFilter::sync_int (bool force)
{
  if (synced_ && !force)
  {
    return;
  }

  {
    auto& last = diff_props_.diffs_.back ();

    last.first = rprops_->bufs_.indx_sbuf_;

    last.second.op_.enable_        = true;
    last.second.op_.bound_filling_ = rprops_->bound_;
    last.second.op_.val_filling_   = ::dnodes::detectors::detect_move::consts::val_filling;
    last.second.bindx_diff_        = rprops_->bufs_.indx_dbuf_;

    diff_impl_.set_props (&diff_props_);
  }

  {
    const auto                morph_op = libs::events_base::props::videos::generic::morph::str2type_morph_op (rprops_->id_morph_op_);
    syn::MorphOperationParams morph_param (morph_op, rprops_->size_core_morph_op_, 0, 1);
    auto&                     last    = mops_props_.diffs_.back ();
    auto&                     last_op = last.morph_operations_.back ();

    last.sindx_diff_ = rprops_->bufs_.indx_dbuf_;
    last.bindx_diff_ = rprops_->bufs_.indx_dbuf_;

    last_op.morph_type_    = morph_op;
    last_op.size_spot_     = rprops_->size_core_morph_op_;
    last_op.bound_filling_ = 0;
    last_op.val_filling_   = ::dnodes::detectors::detect_move::consts::val_filling;

    mops_impl_.set_props (&mops_props_);
  }

  synced_ = true;
}
}   // namespace dnodes::detectors::detect_move
