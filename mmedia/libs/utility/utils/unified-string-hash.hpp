#pragma once
/**
\file       unified-string-hash.hpp
\date       20.11.2026
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::utility::utils
{
struct UnifiedStringHash {
  using is_transparent = void;   //< Enables heterogeneous lookup capability

  std::size_t
  operator() (std::string_view sv) const noexcept
  {
    return std::hash< std::string_view > {}(sv);
  }

  std::size_t
  operator() (const char* ptr) const noexcept
  {
    return std::hash< std::string_view > {}(ptr);
  }
#if 0  
  std::size_t
  operator() (const std::string& str) const noexcept
  {
    return std::hash< std::string > {}(str);
  }
#endif
};
}   // namespace libs::utility::utils
