#pragma once
/**
\file       morph-operation-params.hpp
\date       10.09.2018
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::videos::generic::morph::syn
{
using off_buf_type            = ::utils::dbufs::video::consts::offs::off_buf_type;
using persistent_off_buf_type = ::utils::dbufs::video::consts::offs::persistent_off_buf_type;
}   // namespace libs::events_base::props::videos::generic::morph::syn


namespace libs::events_base::props::videos::generic::morph
{
struct MorphOperationParams final {
  explicit MorphOperationParams (
    const MorphOps&    type          = MorphOps::empty,
    const std::int32_t size_spot     = 3,
    const std::int32_t bound_filling = 1,
    const std::int32_t val_filling   = 255);

  virtual ~MorphOperationParams () = default;

  bool self_test () const;

  MorphOps     morph_type_ { MorphOps::empty };   //<
  std::int32_t size_spot_ { 3 };                  //<
  std::int32_t bound_filling_ { 1 };              //<
  std::int32_t val_filling_ { 255 };              //<

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto                 tag_invoke (::boost::json::value_from_tag, ::boost::json::value& jvs, const MorphOperationParams& src) -> void;
MorphOperationParams tag_invoke (::boost::json::value_to_tag< MorphOperationParams >, const ::boost::json::value& jvs);
}   // namespace libs::events_base::props::videos::generic::morph

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::generic::morph::MorphOperationParams);
