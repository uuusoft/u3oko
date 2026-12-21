/**
\file       node-id.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-libs-cores-core-includes-int.hpp"
#include "node-id.hpp"

namespace libs::core::graph
{
NodeId::NodeId (
  id_name_type  name,
  dll_name_type name_dll) :

  id_node_name_ (std::move (name)),
  id_node_name_dll_ (std::move (name_dll))
{
}


auto
NodeId::get_name () const -> const NodeId::id_name_type&
{
  return id_node_name_;
}


auto
NodeId::update_name () -> NodeId::id_name_type&
{
  return id_node_name_;
}


auto
NodeId::get_name_dll () const -> const NodeId::dll_name_type&
{
  return id_node_name_dll_;
}


auto
NodeId::update_name_dll () -> NodeId::dll_name_type&
{
  return id_node_name_dll_;
}


auto
NodeId::operator< (const NodeId& obj) const -> bool
{
  ::libs::utility::checks::throw_if (false == check ());
  ::libs::utility::checks::throw_if (false == obj.check ());
  return id_node_name_ < obj.id_node_name_;
}


auto
NodeId::operator== (const NodeId& obj) const -> bool
{
  ::libs::utility::checks::throw_if (false == check ());
  ::libs::utility::checks::throw_if (false == obj.check ());
  return id_node_name_ == obj.id_node_name_;
}


auto
NodeId::check () const -> bool
{
  return id_node_name_.empty () ? false : true;
}


#if (U3_ENABLED_BOOST_SERIALIZTION)
template< class Archive >
auto
NodeId::serialize (Archive& arh, const std::uint32_t /* file_version */) -> void
{
  arh& BOOST_SERIALIZATION_NVP (id_node_name_);
  arh& BOOST_SERIALIZATION_NVP (id_node_name_dll_);
}
#endif

auto
get_ext_node_id (const NodeId& id) -> std::string
{
  return id.get_name () + "##" + id.get_name_dll ();
}


auto
tag_invoke (
  ::boost::json::value_from_tag,
  ::boost::json::value& jvs,
  const NodeId&         src) -> void
{
  jvs = {
    { "id_node_name", ::boost::json::value_from (src.get_name ()) },
    { "id_node_name_dll", ::boost::json::value_from (src.get_name_dll ()) }
  };
}


auto
tag_invoke (
  ::boost::json::value_to_tag< NodeId >,
  const ::boost::json::value& jvs) -> NodeId
{
  NodeId      ret;
  const auto& obj { jvs.as_object () };

  ::libs::utility::json::extract (obj, ret.update_name (), "id_node_name");
  ::libs::utility::json::extract (obj, ret.update_name_dll (), "id_node_name_dll");
  return ret;
}
}   // namespace libs::core::graph

U3_BOOST_CLASS_EXPORT_IMPLEMENT (::libs::core::graph::NodeId);
U3_BOOST_ADD_SERIALIZE_ARCH (::libs::core::graph::NodeId);
