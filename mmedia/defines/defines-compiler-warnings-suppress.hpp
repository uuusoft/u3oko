#pragma once
/**
\file       defines-compiler-warnings-suppress.hpp
\author     Erashov Anton erashov2026@proton.me
\date       04.04.2026
*/

#ifdef U3_COMPILER_MSC
// #pragma warning(disable : 4996)
#elifdef U3_COMPILER_GNUC
//
#elifdef U3_COMPILER_CLANG

#  if __clang_major__ >= 21
// boost serilization polymorph virtual destructor vs finall word
// #    pragma GCC diagnostic ignored "-Wunnecessary-virtual-specifier"
#  endif

#endif
