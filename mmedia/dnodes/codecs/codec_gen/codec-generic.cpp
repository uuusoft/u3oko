/**
\file       codec-generic.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-codec-gen-includes-int.hpp"
#include "codec-generic.hpp"

namespace dnodes::codecs::codec_gen
{
auto
CodecGeneric::init (const InfoGenCodec& info) -> void
{
  init_int (info);
  pthreads_ = ::libs::iproperties::helpers::get_shared_prop_os ()->get_mcalls_lockfree ();
}


auto
CodecGeneric::code (
  const ::libs::bufs::Bufs*         src,
  ::libs::bufs::Bufs*               dst,
  syn::TransformInfo::tevents_type* events) -> void
{
  if (code_int (src, dst, events))
  {
    ++frame_counter_;
  }
}


auto
CodecGeneric::decode (
  const ::libs::bufs::Bufs*         src,
  ::libs::bufs::Bufs*               dst,
  syn::TransformInfo::tevents_type* events) -> void
{
  if (decode_int (src, dst, events))
  {
    ++frame_counter_;
  }
}


auto
CodecGeneric::set_codec_info (const syn::VideoCodecProp* info) -> void
{
  if (!info)
  {
    return;
  }
  set_codec_info_int (info);
}


auto
CodecGeneric::get_codec_info (syn::VideoCodecProp* info) -> void
{
  if (!info)
  {
    return;
  }
  get_codec_info_int (info);
}


auto
CodecGeneric::set_transform_info (
  const syn::NodeId*  id_node,
  syn::TransformInfo* tranform_info) -> void
{
  transinfo_     = tranform_info;
  id_node_graph_ = id_node;
}


auto
CodecGeneric::set_cpu (syn::CpuExts optim) -> void
{
  set_cpu_int (optim);
}


auto
CodecGeneric::get_statistic_info () const -> const StatisticInfo&
{
  return get_statistic_info_int ();
}


auto
CodecGeneric::reset_statistic_info () -> void
{
  reset_statistic_info_int ();
}
}   // namespace dnodes::codecs::codec_gen
