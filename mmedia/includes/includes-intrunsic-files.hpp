#pragma once
/**
\file       includes-intrunsic-files.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

/// Microsoft C/C++-compatible compiler
#ifdef U3_COMPILER_MSC
#  include <intrin.h>
#  include <mmintrin.h>

#elif defined(U3_COMPILER_GNUC) || defined(U3_COMPILER_CLANG)

/// GCC-compatible compiler, targeting x86/x86-64
#  ifdef U3_CPU_X86
#    include <x86intrin.h>
#    include <immintrin.h>
#    include <mmintrin.h>
#    include <cpuid.h>

/// GCC-compatible compiler, targeting ARM with WMMX
#  elif defined(U3_CPU_ARM) && defined(__IWMMXT__)
#    include <mmintrin.h>

/// GCC-compatible compiler, targeting ARM with NEON
#  elifdef U3_CPU_ARM

#    ifndef __ARM_NEON__
#      define __ARM_NEON__
#    endif

#    ifndef __ARM_NEON
#      define __ARM_NEON
#    endif

#    include <arm_neon.h>

/// XLC or GCC-compatible compiler, targeting PowerPC with VMX/VSX
#  elif defined(__xlC__) && defined(U3_CPU_POWERPC) && (defined(__VEC__) || defined(__ALTIVEC__))
#    include <altivec.h>

/// GCC-compatible compiler, targeting PowerPC with SPE
#  elif defined(U3_CPU_POWERPC) && defined(__SPE__)
#    include <spe.h>
#  endif

#endif
