/**
\file       mops-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       16.07.2018
*/
#include "-vgen-mops-lib-includes-int.hpp"
#include "morph-operator.hpp"
#include "mops-impl.hpp"
#include "mmedia/services/doptim/-doptim-includes.hpp"

namespace dnodes::gens::vgen_mops::lib
{
auto
MopsImpl::init () -> void
{
  auto ioptim { ::libs::iproperties::helpers::cast_prop_demons ()->get_optim_lockfree ()->impl () };

  cmp_get_const_ = ioptim->get (::libs::optim::io::qoptim (::services::doptim::impl::algs::CCmpGTConstAlg::val_key));
  pthreads_      = ::libs::iproperties::helpers::get_shared_prop_os ()->get_mcalls_lockfree ();

  morph_helper_.init ();
}


auto
MopsImpl::set_props (syn::VideoMorphologyProp::craw_ptr props) -> void
{
  ::libs::utility::checks::throw_if (nullptr == props);
  props_ = props;
}


auto
MopsImpl::set_transform_info (syn::TransformInfo* tranform_info) -> void
{
  transinfo_ = tranform_info;
}


auto
MopsImpl::itransform (
  const syn::NodeId&  id_node,
  ::libs::bufs::Bufs& bufs) -> void
{
  morph_helper_.set_transform_info (transinfo_);

  for (const auto& b2b : props_->diffs_)
  {
    const auto&             sindx { b2b.sindx_diff_ };
    const auto&             dindx { b2b.bindx_diff_ };
    syn::IVideoBuf::raw_ptr psrc { bufs[sindx] };

    if (!psrc || psrc->get_flag (::services::dbufs::BufFlags::empty))
    {
      continue;
    }

    ::libs::bufs::alloc_buf_at_indx (&bufs, dindx, psrc);

    ::services::dbufs::video::IVideoBuf::raw_ptr pdst { bufs[dindx] };
    if (dindx != sindx)
    {
      pdst->clone (psrc, 100.0F);
    }

    for (const auto& op : b2b.morph_operations_)
    {
      if (syn::MorphOps::empty == op.morph_type_ ||
          syn::MorphOps::unknown == op.morph_type_)
      {
        continue;
      }

      //   бинаризация в 0..1 как подготовка буфера для выполнения морфологической операции
      bin_buf (id_node, b2b, op.bound_filling_, 1, pdst);
      //  собственно производим МО над подготовленным буфером
      morph_helper_.applay_operation2buf (id_node, op, &bufs, pdst);
      //  Вспомогательная бинаризация для дальнейшей обработки буфера в последующих узлах графа обработки данных
      bin_buf (id_node, b2b, 0, op.val_filling_, pdst);
    }
  }

  morph_helper_.set_transform_info (nullptr);
}


auto
MopsImpl::bin_buf (
  const syn::NodeId&                   id_node,
  const syn::MorphBuffInfo&            b2b,
  const std::int16_t                   bound,
  const std::int16_t                   val,
  ::services::dbufs::video::IVideoBuf* pdst) -> void
{
  ::libs::optim::io::MCallInfo cinfo;

  cinfo.dsts_.emplace_back (pdst, "dst dnodes::gens::vgen_mops::lib");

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
}   // namespace dnodes::gens::vgen_mops::lib
