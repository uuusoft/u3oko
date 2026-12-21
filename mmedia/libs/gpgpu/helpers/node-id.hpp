#pragma once
/**
\file       node-id.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::core::graph
{
/// Индентификатор объекта графа обработки данных
class NodeId final
{
  public:
  //  ext types
  using id_name_type  = std::string;
  using dll_name_type = std::string;

  /// Конструктор
  /// \param[in]  name   идентификатор узла
  /// \param[in]  name_dll имя библиотеки, использованной для создания узла
  explicit NodeId (id_name_type = "", dll_name_type = "");
  virtual ~NodeId () = default;

  auto get_name () const -> const id_name_type&;
  auto update_name () -> id_name_type&;

  auto get_name_dll () const -> const dll_name_type&;
  auto update_name_dll () -> dll_name_type&;

  bool operator< (const NodeId& obj) const;
  bool operator== (const NodeId& obj) const;

  /// Функция проверки корректности построения экземпляра класса
  auto check () const -> bool;

  private:
  id_name_type  id_node_name_;       //< Идентификатор объекта. Гарантирутся уникальность в графе и совпадение с идентификатором из xml узла, на основе которого создан данный объект
  dll_name_type id_node_name_dll_;   //< Имя библиотеки, которая использовалась для создания экземляра узла

  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const NodeId&) -> void;
auto tag_invoke (::boost::json::value_to_tag< NodeId >, const ::boost::json::value&) -> NodeId;
auto get_ext_node_id (const NodeId&) -> std::string;
}   // namespace libs::core::graph

U3_BOOST_CLASS_EXPORT_KEY (::libs::core::graph::NodeId);

namespace boost
{
template<>
struct hash< ::libs::core::graph::NodeId > {
  auto
  operator() (const ::libs::core::graph::NodeId& val) const -> std::size_t
  {
    return std::hash< ::libs::core::graph::NodeId::id_name_type > () (val.get_name ());
  }
};
}   // namespace boost
