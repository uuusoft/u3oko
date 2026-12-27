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

  for (std::uint32_t isrc = 0U; isrc < val.sample_count_; ++isrc)
  {
    const auto idst = (isrc + sample_count_) % consts::samples_count;
    samples_[idst]  = val.samples_[isrc];
  }
  sample_count_ = (sample_count_ + val.sample_count_) % consts::samples_count;
  return *this;
}


auto
ExpandedTime::reset () -> void
{
  min_          = count_time_type (0);
  max_          = count_time_type (0);
  sum_          = count_time_type (0);
  count_        = 0UL;
  sample_count_ = 0U;

  samples_.fill (count_time_type (0));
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
  arh& BOOST_SERIALIZATION_NVP (sample_count_);
  arh& BOOST_SERIALIZATION_NVP (samples_);
}
#endif


auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jsn,
  const ExpandedTime&   src) -> void
{
  std::array< std::string, consts::samples_count > samples;

  std::ranges::transform (
    src.samples_,
    samples.begin (),
    [] (const duration_type& val) {
      return ::boost::posix_time::to_simple_string (val);
    });

  jsn = {
    { "min", ::boost::posix_time::to_simple_string (src.min_) },
    { "max", ::boost::posix_time::to_simple_string (src.max_) },
    { "sum", ::boost::posix_time::to_simple_string (src.sum_) },
    { "count", src.count_ },
    { "sample_count", src.sample_count_ },
    { "samples", ::boost::json::value_from (samples) }
  };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< ExpandedTime >,
  const ::boost::json::value& jsn) -> ExpandedTime
{
  ExpandedTime ret;

  ret.min_          = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("min")));
  ret.max_          = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("max")));
  ret.sum_          = ::boost::posix_time::duration_from_string (libs::utility::json::get_string (jsn.at ("sum")));
  ret.count_        = libs::utility::json::get_uint64 (jsn.at ("count"));
  ret.sample_count_ = libs::utility::json::get_uint32 (jsn.at ("sample_count"));

  const auto samples = ::boost::json::value_to< std::array< std::string, consts::samples_count > > (jsn.at ("samples"));
  std::ranges::transform (
    samples,
    ret.samples_.begin (),
    [] (const std::string& val) {
      return ::boost::posix_time::duration_from_string (val);
    });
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
