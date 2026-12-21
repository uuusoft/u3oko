#pragma once
/**
\file       boost-serialization-json-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.06.2022
*/

#if (U3_ENABLED_BOOST_SERIALIZTION)
namespace boost::serialization
{
template< class Archive >
auto
save (
  Archive&                    ar,
  const ::boost::json::value& jv,
  unsigned int                version) -> void
{
  std::string s = ::boost::json::serialize (jv);
  ar << BOOST_SERIALIZATION_NVP (s);
}


template< class Archive >
auto
load (
  Archive&              ar,
  ::boost::json::value& jv,
  unsigned int          version) -> void
{
  std::string s;
  ar >> BOOST_SERIALIZATION_NVP (s);
  jv = ::boost::json::parse (s);
}


template< class Archive >
auto
serialize (
  Archive&              ar,
  ::boost::json::value& jv,
  unsigned int          version) -> void
{
  split_free (ar, jv, version);
}
}   // namespace boost::serialization
#endif
