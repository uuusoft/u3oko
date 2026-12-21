#pragma once
/**
\file       includes-opencl-files.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.12.2026
*/

// EAI-REFACT
#ifndef U3_OS_ANDROID

#  if (U3_ENABLED_OPENCL_SUPPORT)

#    ifndef CL_HPP_ENABLE_EXCEPTIONS
#      define CL_HPP_ENABLE_EXCEPTIONS
#      define CL_HPP_TARGET_OPENCL_VERSION 200
#    endif

#    include <CL/opencl.hpp>

#  endif

#endif
