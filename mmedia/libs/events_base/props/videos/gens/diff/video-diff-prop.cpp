/**
\file       video-diff-prop.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../../../-events-base-includes-int.hpp"
#include "video-diff-prop.hpp"

namespace libs::events_base::props::videos::gens::diff
{
void
load_op (const ::pugi::xml_named_node_iterator& prop, ParamsVideoDiffProp& info)
{
  if (pugi::xml_attribute ext_name = prop->attribute ("enable"))
  {
    info.enable_ = ext_name.as_bool ();
  }

  if (pugi::xml_attribute ext_name = prop->attribute ("bound_filling"))
  {
    info.bound_filling_ = ::libs::utility::utils::ret_check_bound< std::int16_t > (ext_name.as_int (), U3_CAST_INT16 (0), U3_CAST_INT16 (255));
  }

  if (pugi::xml_attribute ext_name = prop->attribute ("val_filling"))
  {
    info.val_filling_ = ::libs::utility::utils::ret_check_bound< std::int16_t > (ext_name.as_int (), U3_CAST_INT16 (0), U3_CAST_INT16 (255));
  }
}


VideoDiffProp::VideoDiffProp (const Acessor& pha)
{
}


auto
VideoDiffProp::get_mid_int () const -> const ::libs::events::IEvent::hid_type&
{
  return VideoDiffProp::gen_get_mid ();
}


auto
VideoDiffProp::clone_int (const ::libs::events::Deeps& deep) const -> ::libs::events::IEvent::ptr
{
  return ::libs::events::deep_clone< VideoDiffProp > (this, deep);
}


void
VideoDiffProp::load_json_int (const ::boost::json::object& obj)
{
  super::load_json_int (obj);
  ::libs::utility::checks::assert_soft (0, "VideoDiffProp::load_json_int:: wtf???");
}


void
VideoDiffProp::save_json_int (::boost::json::object& obj) const
{
  super::save_json_int (obj);
  ::libs::utility::checks::assert_soft (0, "VideoDiffProp::save_json_int:: wtf???");
}


void
VideoDiffProp::copy_int (const IEvent::craw_ptr src)
{
  const auto* dsrc = ::libs::iproperties::helpers::dbg_check_copy_event< VideoDiffProp > (src);
  super::copy_int (src);
  diffs_ = dsrc->diffs_;
}

#if (U3_USE_BOOST_SERIALIZTION)
template< class Archive >
void
VideoDiffProp::serialize (Archive& arh, const std::uint32_t /* file_version */)
{
  arh& U3_BOOST_SERIALIZE_MAKE_NVP ("olibsoevents_baseoEvent", super);
  arh& BOOST_SERIALIZATION_NVP (diffs_);

  self_correct ();
}
#endif
}   // namespace libs::events_base::props::videos::gens::diff

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::events_base::props::videos::gens::diff::VideoDiffProp);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::events_base::props::videos::gens::diff::VideoDiffProp);
