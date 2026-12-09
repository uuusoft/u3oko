#pragma once
/**
\file       vgen-motion-filter-dll.hpp
\brief      Filter for corrected image
\date       01.08.2016
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::gens::vgen_motion
{
class Filter final :
  public ::libs::icore::impl::base::obj::dll::IFilter,
  protected ::libs::icore::impl::base::obj::dll::FilterImpl< InfoFilter >
{
  public:
  Filter ()          = default;
  virtual ~Filter () = default;

  private:
  //  internal typess
  using off_buf2buf_type = boost::unordered_flat_map< syn::persistent_off_buf_type, syn::IVideoBuf::ptr, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;
  U3_ADD_SUPER_CLASS (::libs::icore::impl::base::obj::dll::FilterImpl< InfoFilter >)

  // IFilter overrides
  auto load_int (::libs::icore::impl::base::obj::FilterInfo*, const ::pugi::xml_named_node_iterator&) -> void override;
  auto transform_int (::libs::icore::impl::base::obj::dll::TransformInfo&) -> void override;
  auto call_int (::libs::icore::impl::base::obj::dll::CallInterfInfo&) -> void override;

  // internal
  auto init_pts (::libs::icore::impl::base::obj::ConnectInfo*) -> void;
  auto itransform () -> void;
  auto make_motion_est_buf (syn::EventBufsMotionEst&, const syn::IVideoBuf&, const syn::IVideoBuf&, syn::IVideoBuf&) -> void;

  off_buf2buf_type           indx2prev_buf_;   //<
  ::libs::optim::io::hioptim cmp_get_const_;   //<
  ::libs::optim::io::hioptim motion_est1_;     //<
};
}   // namespace dnodes::gens::vgen_motion
