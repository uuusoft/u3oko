/**
\file       expanded-time.cpp
\date       10.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-utility-lib-includes-int.hpp"
#include "expanded-time.hpp"

namespace libs::utility::statistic
{
auto
ExpandedTime::operator+= (const ExpandedTime& val) -> ExpandedTime&
{
  min_ = std::min (min_, val.min_);
  max_ = std::max (max_, val.max_);
  sum_ += val.sum_;
  count_ += val.count_;
  return *this;
}

#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
ExpandedTime::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& BOOST_SERIALIZATION_NVP (min_);
  arh& BOOST_SERIALIZATION_NVP (max_);
  arh& BOOST_SERIALIZATION_NVP (sum_);
  arh& BOOST_SERIALIZATION_NVP (count_);
}
#endif

auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jsn,
  const ExpandedTime&   src) -> void
{
  jsn = {
    { "min", ::boost::posix_time::to_simple_string (src.min_) },
    { "max", ::boost::posix_time::to_simple_string (src.max_) },
    { "sum", ::boost::posix_time::to_simple_string (src.sum_) },
    { "count", src.count_ }
  };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< ExpandedTime >,
  const ::boost::json::value& jsn) -> ExpandedTime
{
  ExpandedTime ret;
  ret.min_   = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("min")));
  ret.max_   = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("max")));
  ret.sum_   = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("sum")));
  ret.count_ = libs::utility::json::get_uint64 (jsn.at ("count"));
  return ret;
}


auto
get_current_time () -> time_type
{
  return clock_type::universal_time ();
}
}   // namespace libs::utility::statistic

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::utility::statistic::ExpandedTime);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::utility::statistic::ExpandedTime);
