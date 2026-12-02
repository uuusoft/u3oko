/**
\file       nv21_y16_avx2.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "mmedia/libs/optims/optim_convert/-libs-optims-convert-optim-gen-convert-includes-int.hpp"
#include "nv21_y16.hpp"
#include "nv21_y16_int.hpp"

#ifdef U3_CPU_X86

namespace libs::optim::convert::nv21_y16
{
U3_SET_TARGET_CPU (avx2)
void
avx2 (::libs::optim::io::MCallInfo& info)
{
  ::libs::utility::checks::mark_todo ("");
  alu (info);
}
}   // namespace libs::optim::convert::nv21_y16

#endif
