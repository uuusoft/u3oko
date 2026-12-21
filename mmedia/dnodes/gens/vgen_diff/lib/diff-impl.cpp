/**
\file       diff-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-vgen-diff-lib-includes-int.hpp"
#include "diff-impl.hpp"
#include "mmedia/services/doptim/-doptim-includes.hpp"

namespace dnodes::gens::vgen_diff::lib
{
auto
DiffImpl::set_props (syn::VideoDiffProp::craw_ptr props) -> void
{
  props_ = props;
}


auto
DiffImpl::init () -> void
{
  auto ioptim { ::libs::iproperties::helpers::cast_prop_demons ()->get_optim_lockfree ()->impl () };

  cmp_get_const_ = ioptim->get (::libs::optim::io::qoptim (::services::doptim::impl::algs::CCmpGTConstAlg::val_key));
  abs_diff_      = ioptim->get (::libs::optim::io::qoptim (::services::doptim::impl::algs::CAbsDiffAlg::val_key));
  pthreads_      = ::libs::iproperties::helpers::get_shared_prop_os ()->get_mcalls_lockfree ();
}


auto
DiffImpl::set_transform_info (syn::TransformInfo* tranform_info) -> void
{
  transinfo_ = tranform_info;
}


auto
DiffImpl::itransform (
  const syn::NodeId&  id_node,
  ::libs::bufs::Bufs& pbufs) -> void
{
  ::libs::utility::checks::throw_if (nullptr == props_);
  auto ibuf { ::libs::iproperties::helpers::cast_prop_demons ()->get_bufs_lockfree ()->impl () };

  for (const syn::VideoDiffProp::buf2info_type& b2b : props_->diffs_)
  {
    const auto              sindx { b2b.first };
    const auto              dindx { b2b.second.bindx_diff_ };
    syn::IVideoBuf::raw_ptr psrc { pbufs[sindx] };

    if (!psrc || psrc->get_flag (::services::dbufs::BufFlags::empty))
    {
      continue;
    }

    ::libs::bufs::alloc_buf_at_indx (&pbufs, dindx, psrc);

    bool                    copy2prev { true };
    const bool              copy2temp { sindx == dindx ? true : false };
    syn::IVideoBuf::raw_ptr pdst { pbufs[dindx] };
    syn::IVideoBuf::ptr&    prevbuf { indx2prev_buf_[sindx] };

    pdst->clone (psrc, 100.0F);

    prevbuf   = prevbuf ? prevbuf : ibuf->create (0);
    temp_buf_ = temp_buf_ ? temp_buf_ : ibuf->create (0);

    if (prevbuf->get_flag (::services::dbufs::BufFlags::empty) || !services::dbufs::video::helpers::buf_dimension_equal (*prevbuf, *psrc))
    {
      prevbuf->clone (psrc, 100.0F);
      copy2prev = false;
    }

    if (copy2temp)
    {
      temp_buf_->clone (psrc, 100.0F);
    }

    make_diff_buf (id_node, *prevbuf, *pdst);

    if (copy2prev)
    {
      prevbuf->clone (copy2temp ? temp_buf_.get () : psrc, 100.0F);
    }

    if (b2b.second.op_.enable_)
    {
      bin_buf (
        id_node,
        b2b.second.op_.bound_filling_,
        b2b.second.op_.val_filling_,
        pdst);
    }
  }
}


auto
DiffImpl::make_diff_buf (
  const syn::NodeId&    id_obj,
  const syn::IVideoBuf& src1,
  syn::IVideoBuf&       src2res) -> void
{
  ::libs::optim::io::MCallInfo cinfo;

  cinfo.srcs_.emplace_back (const_cast< syn::IVideoBuf::raw_ptr > (&src1), "src1 dnodes::gens::vgen_diff::lib");
  cinfo.dsts_.emplace_back (&src2res, "src2res dnodes::gens::vgen_diff::lib");

  cinfo.params_.dest_mask_ = ::libs::optim::s16bit::consts::us_all_xffff;

  ::libs::optim::mcalls::MTFuncInfo tfunc (&abs_diff_);

  pthreads_->mthreads_call (
    id_obj,
    tfunc,
    cinfo,
    transinfo_->exptimes_);
}


auto
DiffImpl::bin_buf (
  const syn::NodeId& id_node,
  const std::int16_t bound,
  const std::int16_t val,
  syn::IVideoBuf*    pdst) -> void
{
  ::libs::optim::io::MCallInfo cinfo;

  cinfo.dsts_.emplace_back (pdst, "pdst dnodes::gens::vgen_diff::lib");

  cinfo.params_.evals_.emplace_back (::libs::optim::s16bit::consts::us_all_xffff);
  cinfo.params_.evals_.emplace_back (bound);
  cinfo.params_.evals_.emplace_back (val);

  ::libs::optim::mcalls::MTFuncInfo tfunc (&cmp_get_const_);

  pthreads_->mthreads_call (
    id_node,
    tfunc,
    cinfo,
    transinfo_->exptimes_);
}
}   // namespace dnodes::gens::vgen_diff::lib
