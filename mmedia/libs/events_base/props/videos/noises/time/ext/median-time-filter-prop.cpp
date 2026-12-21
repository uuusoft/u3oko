/**
\file       median-time-filter-prop.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../../../../-events-base-includes-int.hpp"
#include "median-time-filter-prop.hpp"

namespace libs::events_base::props::videos::noises::time::ext
{
auto
str2sort (const std::string& val) -> Sortings
{
  static const boost::unordered_flat_map< std::string, const Sortings, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals {
    { "default", Sortings::usual },
    { "adaptive", Sortings::adaptive },
    { "skip", Sortings::skip },
    { "standart", Sortings::standart },
    { "insert", Sortings::insert },
    { "inplace_3_element", Sortings::inplace_3_element },
    { "unknown", Sortings::unknown }
  };

  auto finger = vals.find (val);
  if (vals.end () == finger)
  {
    ::libs::utility::checks::mark (U3_FORMAT ("failed find sorting type by name {}", val));
    finger = vals.find ("default");
  }
  return finger->second;
}


MedianTimeFilterProp::MedianTimeFilterProp (const Acessor& pha)
{
}


auto
MedianTimeFilterProp::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return MedianTimeFilterProp::gen_get_mid ();
}


auto
MedianTimeFilterProp::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< MedianTimeFilterProp > (this, deep);
}


auto
MedianTimeFilterProp::self_correct_int () -> void
{
  count_bufs_ = count_bufs_ / 2 * 2 + 1;   // гарантируем нечетность.
  count_bufs_ = ::libs::utility::utils::check_bounds (count_bufs_, consts::min_count_bufs, consts::max_count_bufs);
  rang_       = ::libs::utility::utils::check_bounds (rang_, 0U, count_bufs_ - 1);
}


auto
MedianTimeFilterProp::load_json_int (const ::boost::json::object& obj) -> void
{
  super::load_json_int (obj);

  count_bufs_    = ::libs::utility::json::get_uint32 (obj.at ("count_bufs"));
  rang_          = ::libs::utility::json::get_uint32 (obj.at ("rang"));
  sort_type_     = ::boost::json::value_to< Sortings > (obj.at ("sort_type"));
  motion_detect_ = obj.at ("motion_detect").as_bool ();
  indx_diff_buf_ = obj.at ("indx_diff_buf").as_string ();
  use_diff_buf_  = obj.at ("use_diff_buf").as_bool ();
}


auto
MedianTimeFilterProp::save_json_int (::boost::json::object& obj) const -> void
{
  super::save_json_int (obj);

  obj["count_bufs"]    = count_bufs_;
  obj["rang"]          = rang_;
  obj["sort_type"]     = ::boost::json::value_from (sort_type_);
  obj["motion_detect"] = motion_detect_;
  obj["indx_diff_buf"] = indx_diff_buf_;
  obj["use_diff_buf"]  = use_diff_buf_;
}


auto
MedianTimeFilterProp::copy_int (const IEvent::craw_ptr src) -> void
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< MedianTimeFilterProp > (src);
  super::copy_int (src);

  count_bufs_    = dsrc->count_bufs_;
  motion_detect_ = dsrc->motion_detect_;
  sort_type_     = dsrc->sort_type_;
  rang_          = dsrc->rang_;
  indx_diff_buf_ = dsrc->indx_diff_buf_;
  use_diff_buf_  = dsrc->use_diff_buf_;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
void
MedianTimeFilterProp::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoEvent", super);
  arh& BOOST_SERIALIZATION_NVP (count_bufs_);
  arh& BOOST_SERIALIZATION_NVP (motion_detect_);
  arh& BOOST_SERIALIZATION_NVP (sort_type_);
  arh& BOOST_SERIALIZATION_NVP (rang_);
  arh& BOOST_SERIALIZATION_NVP (indx_diff_buf_);
  arh& BOOST_SERIALIZATION_NVP (use_diff_buf_);

  self_correct ();
}
#endif

auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const Sortings&       src) -> void
{
  jvs = std::to_underlying (src);
}


auto
tag_invoke (
  ::boost::json::value_to_tag< Sortings >,
  const ::boost::json::value& jvs) -> Sortings
{
  return ::libs::utility::casts::static_cast_helper< Sortings > (::libs::utility::json::get_uint32 (jvs));
}
}   // namespace libs::events_base::props::videos::noises::time::ext

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::noises::time::ext::MedianTimeFilterProp);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::noises::time::ext::MedianTimeFilterProp);
