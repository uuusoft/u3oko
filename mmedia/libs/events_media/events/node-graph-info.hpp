#pragma once
/**
\file       node-graph-info.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_media::events
{
/// Структура для группировки информации о узле графа обработки данных
struct NodeGraphInfo {
  explicit NodeGraphInfo (std::string id = "", std::string name_dll = "");
  virtual ~NodeGraphInfo () = default;

  auto check () const -> bool;
  auto get_id () const -> const std::string&;
  auto update_id () -> std::string&;
  auto get_name_dll () const -> const std::string&;
  auto update_name_dll () -> std::string&;

  private:
  std::string id_;         //< Уникальный идентификатор узла в графе
  std::string name_dll_;   //< Имя динамической библиотеки, которая хранит в себе код узла

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const NodeGraphInfo&) -> void;
auto tag_invoke (::boost::json::value_to_tag< NodeGraphInfo >, const ::boost::json::value&) -> NodeGraphInfo;
}   // namespace libs::events_media::events

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_media::events::NodeGraphInfo);
