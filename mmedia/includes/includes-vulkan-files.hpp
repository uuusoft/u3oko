#pragma once
/**
\file       includes-vulkan-files.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)
// EAI-REFACT
// #  ifdef U3_OS_ANDROID
// #    include <vulkan/vulkan.h>
#  include <vulkan/vulkan.hpp>
#  include "kompute/Kompute.hpp"
#endif
