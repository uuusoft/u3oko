/**
\file       convert-json-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       10.06.2022
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../-utility-lib-includes-int.hpp"
#include "convert-json-helper-funcs.hpp"

namespace libs::utility::json::consts
{
inline constexpr char special_symbol = '~';
}

namespace libs::utility::json::details
{
auto
check_source (const std::string& val) -> bool
{
  return std::string::npos == val.find (libs::utility::json::consts::special_symbol) ? true : false;
}


auto
to_json_string (const std::string& val) -> std::string
{
  ::libs::utility::checks::throw_if (false == check_source (val));
  std::string temp { val };

  std::ranges::transform (
    temp,
    temp.begin (),
    [] (char ch) -> char {
      return ch == ' ' ? libs::utility::json::consts::special_symbol : ch;
    });
  return temp;
}


auto
from_json_string (const std::string& val) -> std::string
{
  std::string temp { val };

  std::ranges::transform (
    temp,

    temp.begin (),
    [] (char ch) -> char {
      return ch == libs::utility::json::consts::special_symbol ? ' ' : ch;
    });
  return temp;
}


struct null_handler {
  inline constexpr static std::size_t max_object_size { -1UZ };
  inline constexpr static std::size_t max_array_size { -1UZ };
  inline constexpr static std::size_t max_key_size { -1UZ };
  inline constexpr static std::size_t max_string_size { -1UZ };

  bool
  on_document_begin (boost::system::error_code&)
  {
    return true;
  }

  bool
  on_document_end (boost::system::error_code&)
  {
    return true;
  }

  bool
  on_object_begin (boost::system::error_code&)
  {
    return true;
  }

  bool
  on_object_end (std::size_t, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_array_begin (boost::system::error_code&)
  {
    return true;
  }

  bool
  on_array_end (std::size_t, boost::system::error_code&)
  {
    return true;
  }
  bool
  on_key_part (boost::string_view, std::size_t, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_key (boost::string_view, std::size_t, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_string_part (boost::string_view, std::size_t, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_string (boost::string_view, std::size_t, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_number_part (boost::string_view, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_int64 (std::int64_t, boost::string_view, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_uint64 (std::uint64_t, boost::string_view, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_double (double, boost::string_view, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_bool (bool, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_null (boost::system::error_code&)
  {
    return true;
  }

  bool
  on_comment_part (boost::string_view, boost::system::error_code&)
  {
    return true;
  }

  bool
  on_comment (boost::string_view, boost::system::error_code&)
  {
    return true;
  }
};
}   // namespace libs::utility::json::details


namespace libs::utility::json
{

auto
is_valid_json (std::string_view val) -> bool
{
#if 1
  boost::json::basic_parser< details::null_handler > nullchecker (boost::json::parse_options {});

  boost::system::error_code ercc;
  nullchecker.write_some (false, val.data (), val.size (), ercc);
  return !ercc && nullchecker.done ();
#else
  boost::json::stream_parser p;
  boost::system::error_code  errc;
  p.write (val, errc);
  if (!errc)
  {
    p.finish (errc);
  }
  return !errc;
#endif
}


auto
get_bool (const ::boost::json::value& val) -> bool
{
  if (val.is_string ())
  {
    return std::stoi (val.as_string ().c_str ());
  }
  if (val.is_bool ())
  {
    return val.as_bool ();
  }
  if (val.is_int64 ())
  {
    return val.as_int64 ();
  }
  return val.as_uint64 ();
}


auto
get_int32 (const ::boost::json::value& val) -> std::int32_t
{
  if (auto temp = val.try_as_int64 ())
  {
    return U3_CAST_INT32 (*temp);
  }
  if (auto temp = val.try_as_uint64 ())
  {
    return U3_CAST_INT32 (*temp);
  }
  if (auto temp = val.try_as_string ())
  {
    return U3_CAST_INT32 (std::stoi (temp->c_str ()));
  }
  U3_XLOG_WARN ("load int32 from json {}", std::to_underlying (val.kind ()));
  return 0;
}


auto
get_uint32 (const ::boost::json::value& val) -> std::uint32_t
{
  if (auto temp = val.try_as_uint64 ())
  {
    return U3_CAST_UINT32 (*temp);
  }
  if (auto temp = val.try_as_int64 ())
  {
    return U3_CAST_UINT32 (*temp);
  }
  if (auto temp = val.try_as_string ())
  {
    return U3_CAST_UINT32 (std::stoi (temp->c_str ()));
  }
  U3_XLOG_WARN ("load uint32 from json {}", std::to_underlying (val.kind ()));
  return 0;
}


auto
get_int64 (const ::boost::json::value& val) -> std::int64_t
{
  if (auto temp = val.try_as_int64 ())
  {
    return U3_CAST_INT64 (*temp);
  }
  if (auto temp = val.try_as_uint64 ())
  {
    return U3_CAST_INT64 (*temp);
  }
  if (auto temp = val.try_as_string ())
  {
    return U3_CAST_INT64 (std::stoi (temp->c_str ()));
  }
  U3_XLOG_WARN ("load int64 from json {}", std::to_underlying (val.kind ()));
  return 0;
}


auto
get_uint64 (const ::boost::json::value& val) -> std::uint64_t
{
  if (auto temp = val.try_as_uint64 ())
  {
    return U3_CAST_UINT64 (*temp);
  }
  if (auto temp = val.try_as_int64 ())
  {
    return U3_CAST_UINT64 (*temp);
  }
  if (auto temp = val.try_as_string ())
  {
    return U3_CAST_UINT64 (std::stoi (temp->c_str ()));
  }
  U3_XLOG_WARN ("load uint64 from json {}", std::to_underlying (val.kind ()));
  return 0;
}


auto
get_float (const ::boost::json::value& val) -> float
{
  return U3_CAST_FLOAT (val.is_double () ? val.as_double () : (val.is_int64 () ? val.as_int64 () : (val.is_uint64 () ? val.as_uint64 () : ::boost::lexical_cast< float > (val.as_string ()))));
}


auto
get_double (const ::boost::json::value& val) -> double
{
  return U3_CAST_DOUBLE (val.is_double () ? val.as_double () : (val.is_int64 () ? val.as_int64 () : (val.is_uint64 () ? val.as_uint64 () : ::boost::lexical_cast< double > (val.as_string ()))));
}


auto
get_string (const ::boost::json::value& val) -> std::string
{
  auto temp = std::string (val.as_string ());
  return details::from_json_string (temp);
}


auto
to_string (const std::string& val) -> std::string
{
  return details::to_json_string (val);
}
}   // namespace libs::utility::json
