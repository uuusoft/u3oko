#pragma once
/**
\file       dump-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.07.2018
*/

#ifdef U3_OS_WIN32_DESKTOP

namespace libs::utility::dshow
{
std::string to_str_dword (const unsigned long val);
std::string to_str_rect (const RECT* rect);
std::string to_str_bi_compression (const unsigned long val);
auto        dump (const BITMAPINFOHEADER* info) -> void;
auto        dump (const VIDEOINFOHEADER* info) -> void;
auto        dump (const VIDEOINFOHEADER2* info) -> void;
auto        dump (const AM_MEDIA_TYPE* minfo) -> void;
}   // namespace libs::utility::dshow

#endif
