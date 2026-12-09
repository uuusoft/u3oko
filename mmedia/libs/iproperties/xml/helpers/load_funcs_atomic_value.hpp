#pragma once
/**
\file       load_funcs_atomic_value.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
\brief      Набор свободных функций для загрузки примитивных типов из узла xml
*/

// EAI-REFACT
namespace libs::iproperties::xml::helpers
{
inline auto
get_node_name (const ::pugi::xml_named_node_iterator& param) -> std::string
{
  pugi::xml_attribute name_param { param->attribute ("name") };
  if (!name_param)
  {
    return "";
  }
  return name_param.as_string ();
}


inline auto
load_generic (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  pugi::xml_attribute&                   val_param) -> bool
{
  const std::string name_node { get_node_name (param) };
  if ("" == name_node)
  {
    return false;
  }

  val_param = param->attribute ("val");

  if (!val_param)
  {
    return false;
  }

  if (id != name_node)
  {
    return false;
  }
  return true;
}


template< typename TTVal >
auto
load (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  TTVal&                                 val) -> bool
{
  ::libs::utility::checks::throw_exception ("try load bad type from xml");
}


template<>
inline auto
load< bool > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  bool&                                  val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_bool ();
  return true;
}


template<>
inline auto
load< std::string > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  std::string&                           val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_string ();
  return true;
}


template<>
inline auto
load< float > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  float&                                 val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_float ();
  return true;
}


template<>
inline auto
load< int > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  std::int32_t&                          val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_int ();
  return true;
}


template<>
inline auto
load< std::uint32_t > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  std::uint32_t&                         val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_uint ();
  return true;
}


template<>
inline auto
load< std::uint64_t > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  std::uint64_t&                         val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_uint ();
  return true;
}


template<>
inline auto
load< long long > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  long long&                             val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_int ();
  return true;
}


template<>
inline auto
load< std::uint16_t > (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  std::uint16_t&                         val) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  val = val_param.as_uint ();
  return true;
}

using loader_func_type = std::function< void (const std::string&) >;

inline auto
load (
  const ::pugi::xml_named_node_iterator& param,
  const std::string&                     id,
  const loader_func_type&                loader) -> bool
{
  pugi::xml_attribute val_param;
  if (!load_generic (param, id, val_param))
  {
    return false;
  }

  loader (val_param.as_string ());
  return true;
}
}   // namespace libs::iproperties::xml::helpers
