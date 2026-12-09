#pragma once
/**
\file       convert-format-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.07.2018
*/

#ifdef U3_OS_WIN32_DESKTOP

namespace libs::utility::dshow
{
auto convert2format (const ::libs::utility::uids::minor::id_val&, const std::int32_t, const std::int32_t, const std::int32_t, VIDEOINFOHEADER*) -> void;
auto convert2format (const ::libs::utility::uids::minor::id_val&, const std::int32_t, const std::int32_t, const std::int32_t, VIDEOINFOHEADER2*) -> void;

#  ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
unsigned long guid2dword_compression (const utils::cuuid& guid);
utils::cuuid  dword_compression2guid (const unsigned long val, const BITMAPINFOHEADER* bmp);
#  endif
}   // namespace libs::utility::dshow

#endif
