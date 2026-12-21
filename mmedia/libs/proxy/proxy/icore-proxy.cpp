/**
\file       icore-proxy.cpp
\date       15.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "mmedia/libs/events/-libs-events-includes.hpp"
#include "mmedia/libs/link/-libs-link-includes.hpp"
#include "mmedia/libs/core/-libs-cores-core-includes.hpp"
#include "mmedia/libs/icore/-libs-icore-includes.hpp"
#include "icore-proxy.hpp"

namespace loc_syn
{
using IFilter               = ::libs::icore::impl::base::obj::dll::IFilter;
using create_impl_func_type = ::libs::icore::impl::base::obj::dll::create_impl_func_type;
}   // namespace loc_syn


extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vcodec_gen () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vcd_all2hsl () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vcd_all2rgb () -> ::loc_syn::IFilter*;

#if (U3_LIBS_ENABLE_DETECT_FACE_VDD == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_detect_face () -> ::loc_syn::IFilter*;
#endif

#if (U3_LIBS_ENABLE_VDETECT1_VDD == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_detect_move () -> ::loc_syn::IFilter*;
#endif

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vfn_freq_domain () -> ::loc_syn::IFilter*;

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vfn_space () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vfn_time () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_base_id () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vgd_vgen_conv3_11 () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vgd_vgen_diff () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vgd_vgen_mops () -> ::loc_syn::IFilter*;

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vsa_fixed () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vsa_flow () -> ::loc_syn::IFilter*;

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vsd_gen_vgen () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vcorrect () -> ::loc_syn::IFilter*;

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vgradient () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vhistogram () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vmatrix () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vsharper () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdd_vtexter () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vut_vec2image () -> ::loc_syn::IFilter*;

extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vts_video_sender () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vdm_mix_multiplier () -> ::loc_syn::IFilter*;
extern "C" BOOST_SYMBOL_EXPORT auto create_impl_vgd_vgen_motion () -> ::loc_syn::IFilter*;

namespace libs::proxy
{
auto
get_create_data_path_module_func (const std::string& plib_id) -> std::function< ::loc_syn::create_impl_func_type >
{
  const auto lib_id = libs::utility::dlls::undecorate_dll_name (plib_id);

  if (lib_id == "vts_video_sender")
  {
    return create_impl_vts_video_sender;
  }
#if (U3_LIBS_ENABLE_MIX_MULTIPLIER_VDM == 1)
  if (lib_id == "vdm_mix_multiplier")
  {
    return create_impl_vdm_mix_multiplier;
  }
#endif
  if (lib_id == "vdd_vcodec_gen")
  {
    return create_impl_vdd_vcodec_gen;
  }

  if (lib_id == "vcd_all2hsl")
  {
    return create_impl_vcd_all2hsl;
  }

  if (lib_id == "vcd_all2rgb")
  {
    return create_impl_vcd_all2rgb;
  }
#if (U3_LIBS_ENABLE_DETECT_FACE_VDD == 1)
  if (lib_id == "vdd_detect_face")
  {
    return create_impl_vdd_detect_face;
  }
#endif
#if (U3_LIBS_ENABLE_VDETECT1_VDD == 1)
  if (lib_id == "vdd_detect_move")
  {
    return create_impl_vdd_detect_move;
  }
#endif
#if (U3_LIBS_ENABLE_VCLEANER_FREQ_VDD == 1)
  if (lib_id == "vfn_freq_domain")
  {
    return create_impl_vfn_freq_domain;
  }
#endif
  if (lib_id == "vfn_space")
  {
    return create_impl_vfn_space;
  }

  if (lib_id == "vfn_time")
  {
    return create_impl_vfn_time;
  }

  if (lib_id == "vdd_base_id")
  {
    return create_impl_vdd_base_id;
  }

  if (lib_id == "vgd_vgen_conv3_11")
  {
    return create_impl_vgd_vgen_conv3_11;
  }

  if (lib_id == "vgd_vgen_diff")
  {
    return create_impl_vgd_vgen_diff;
  }

  if (lib_id == "vgd_vgen_mops")
  {
    return create_impl_vgd_vgen_mops;
  }
#if (U3_LIBS_ENABLE_FIXED_VSA == 1)
  if (lib_id == "vsa_fixed")
  {
    return create_impl_vsa_fixed;
  }
#endif
#if (U3_LIBS_ENABLE_FLOW_VSA == 1)
  if (lib_id == "vsa_flow")
  {
    return create_impl_vsa_flow;
  }
#endif
  if (lib_id == "vsd_gen_vgen")
  {
    return create_impl_vsd_gen_vgen;
  }

  if (lib_id == "vdd_vcorrect")
  {
    return create_impl_vdd_vcorrect;
  }
#if (U3_LIBS_ENABLE_VGRADIENT_VDD == 1)
  if (lib_id == "vdd_vgradient")
  {
    return create_impl_vdd_vgradient;
  }
#endif
  if (lib_id == "vdd_vhistogram")
  {
    return create_impl_vdd_vhistogram;
  }
#if (U3_LIBS_ENABLE_VEC2IMAGE_VUT == 1)
  if (lib_id == "vut_vec2image")
  {
    return create_impl_vut_vec2image;
  }
#endif
  if (lib_id == "vgd_vgen_motion")
  {
    return create_impl_vgd_vgen_motion;
  }

#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  if (lib_id == "vdd_vmatrix")
  {
    return create_impl_vdd_vmatrix;
  }

  if (lib_id == "vdd_vsharper")
  {
    return create_impl_vdd_vsharper;
  }

  if (lib_id == "vdd_vtexter")
  {
    return create_impl_vdd_vtexter;
  }
#endif

  ::libs::utility::checks::throw_exception (U3_FORMAT ("create-module-func {} {} not found", lib_id, plib_id));
}
}   // namespace libs::proxy
