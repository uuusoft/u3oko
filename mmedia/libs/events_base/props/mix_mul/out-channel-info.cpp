/**
\file       out-channel-info.cpp
\author     Erashov Anton erashov2026@proton.me
\date       17.06.2022
*/
#include "../../-events-base-includes-int.hpp"
#include "out-channel-info.hpp"

namespace libs::events_base::props::mix_mul
{
#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
OutChannelInfo::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& BOOST_SERIALIZATION_NVP (srcs2dsts_);
}
#endif

void
tag_invoke (::boost::json::value_from_tag, ::boost::json::value& jvs, const OutChannelInfo& src)
{
  jvs = { { "srcs2dsts", boost::json::value_from (src.srcs2dsts_) } };
}


auto
tag_invoke (::boost::json::value_to_tag< OutChannelInfo >, const ::boost::json::value& jvs) -> OutChannelInfo
{
  OutChannelInfo ret;

  ret.srcs2dsts_ = ::boost::json::value_to< OutChannelInfo::src2dst_bufs_type > (jvs.at ("srcs2dsts"));
  return ret;
}
}   // namespace libs::events_base::props::mix_mul

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::mix_mul::OutChannelInfo);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::mix_mul::OutChannelInfo);
