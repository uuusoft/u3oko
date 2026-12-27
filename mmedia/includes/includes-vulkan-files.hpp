#pragma once
/**
\file       includes-vulkan-files.hpp
\author     Erashov Anton erashov2026@proton.me
\date       10.12.2026
*/

#if (U3_ENABLED_VULKAN_SUPPORT)
#  include <vulkan/vulkan.hpp>

#  include "SPIRV/GlslangToSpv.h"
#  include "SPIRV/disassemble.h"
#  include "SPIRV/doc.h"
#  include "glslang/Include/Types.h"
#  include "glslang/Public/ResourceLimits.h"
#  include "glslang/Public/ShaderLang.h"

// #  include "Initializer.h"
// #  include "Settings.h"

#  include <shaderc/shaderc.hpp>

// #  include <slang.h>
// #  include <slang-com-ptr.h>

#  include "kompute/Kompute.hpp"
#endif
