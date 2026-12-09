#pragma once
/**
\file       info-buf-video-diff-prop.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::videos::gens::diff
{
/// Структура для группировки параметров алгоритма вычисления разности между кадрами
struct InfoBuffVideoDiffProp final {
  InfoBuffVideoDiffProp ()          = default;
  virtual ~InfoBuffVideoDiffProp () = default;

  syn::persistent_off_buf_type bindx_diff_ { ::utils::dbufs::video::consts::offs::invalid };   //< Буфера источника и назначения для разности
  ParamsVideoDiffProp          op_;                                                            //< Операция постобработки разности

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value& jvs, const InfoBuffVideoDiffProp& src) -> void;
auto tag_invoke (::boost::json::value_to_tag< InfoBuffVideoDiffProp >, const ::boost::json::value& jvs) -> InfoBuffVideoDiffProp;
}   // namespace libs::events_base::props::videos::gens::diff

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::videos::gens::diff::InfoBuffVideoDiffProp);
