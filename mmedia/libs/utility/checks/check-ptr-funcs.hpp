#pragma once
/**
\file       check-ptr-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       08.10.2024
*/

namespace libs::utility::checks
{
template< typename T >
  requires (std::is_pointer_v< T >)
auto
ptr (
  T                           val,
  const std::source_location& place = std::source_location::current ()) -> T
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
  return val;
}


template< typename T >
auto
ptr (
  const std::unique_ptr< T >& val,
  const std::source_location& place = std::source_location::current ()) -> const std::unique_ptr< T >&
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
  return val;
}


template< typename T >
auto
ptr (
  const std::shared_ptr< T >& val,
  const std::source_location& place = std::source_location::current ()) -> const std::shared_ptr< T >&
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
  return val;
}


template< typename T >
auto
ptr (
  const std::weak_ptr< T >&   val,
  const std::source_location& place = std::source_location::current ()) -> const std::weak_ptr< T >&
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
  return val;
}


template< typename T >
  requires (std::is_pointer_v< T >)
auto
must_valid_ptr (
  T                           val,
  const std::source_location& place = std::source_location::current ()) -> void
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
}


template< typename T >
auto
must_valid_ptr (
  const std::unique_ptr< T >&& val,
  const std::source_location&  place = std::source_location::current ()) -> void
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
}


template< typename T >
auto
must_valid_ptr (
  const std::shared_ptr< T >&& val,
  const std::source_location&  place = std::source_location::current ()) -> void
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
}


template< typename T >
auto
must_valid_ptr (
  const std::weak_ptr< T >&&  val,
  const std::source_location& place = std::source_location::current ()) -> void
{
  ::libs::utility::checks::throw_if (false == (bool) val, "", place);
}
}   // namespace libs::utility::checks
