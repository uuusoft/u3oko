/**
\file       vcodec-gen-proxy.cpp
\date       17.04.2022
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "vcodec-gen-proxy.hpp"

#if (U3_LIBS_ENABLE_VCODEC_MJPG_VVD == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_codec_vvd_vcodec_mjpg (::dnodes::codecs::codec_gen::CodecGeneric**) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto delete_codec_vvd_vcodec_mjpg (::dnodes::codecs::codec_gen::CodecGeneric*) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto get_codec_info_vvd_vcodec_mjpg (libs::utility::uids::minor::id_val[4]) -> void;
#endif

#if (U3_LIBS_ENABLE_VCODEC_TEST_VVD == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_codec_vvd_vcodec_test (::dnodes::codecs::codec_gen::CodecGeneric**) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto delete_codec_vvd_vcodec_test (::dnodes::codecs::codec_gen::CodecGeneric*) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto get_codec_info_vvd_vcodec_test (libs::utility::uids::minor::id_val[4]) -> void;
#endif

#if (U3_LIBS_ENABLE_VCODEC_X264_VVD == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_codec_vvd_vcodec_x264 (::dnodes::codecs::codec_gen::CodecGeneric**) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto delete_codec_vvd_vcodec_x264 (::dnodes::codecs::codec_gen::CodecGeneric*) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto get_codec_info_vvd_vcodec_x264 (libs::utility::uids::minor::id_val[4]) -> void;
#endif

#if (U3_LIBS_ENABLE_VCODEC_VA_VVD1 == 1)
extern "C" BOOST_SYMBOL_EXPORT auto create_codec_vvd_vcodec_va (::dnodes::codecs::codec_gen::CodecGeneric**) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto delete_codec_vvd_vcodec_va (::dnodes::codecs::codec_gen::CodecGeneric*) -> void;
extern "C" BOOST_SYMBOL_EXPORT auto get_codec_info_vvd_vcodec_va (libs::utility::uids::minor::id_val[4]) -> void;
#endif

namespace libs::proxy
{
auto
get_create_codec_func (const std::string& plib_id) -> syn::funcs::func_get_codec_type
{
  const auto lib_id = libs::utility::dlls::undecorate_dll_name (plib_id);

#if (U3_LIBS_ENABLE_VCODEC_MJPG_VVD == 1)
  if (lib_id == "vvd_vcodec_mjpg")
  {
    return create_codec_vvd_vcodec_mjpg;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_TEST_VVD == 1)
  if (lib_id == "vvd_vcodec_test")
  {
    return create_codec_vvd_vcodec_test;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_X264_VVD == 1)
  if (lib_id == "vvd_vcodec_x264")
  {
    return create_codec_vvd_vcodec_x264;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_VA_VVD == 1)
  if (lib_id == "vvd_vcodec_va")
  {
    return create_codec_vvd_vcodec_va;
  }
#endif
  ::libs::utility::checks::throw_exception (U3_FORMAT ("create-codec func {} not found", lib_id));
}


auto
get_free_codec_func (const std::string& plib_id) -> syn::funcs::func_free_codec_type
{
  const auto lib_id = libs::utility::dlls::undecorate_dll_name (plib_id);

#if (U3_LIBS_ENABLE_VCODEC_MJPG_VVD == 1)
  if (lib_id == "vvd_vcodec_mjpg")
  {
    return delete_codec_vvd_vcodec_mjpg;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_TEST_VVD == 1)
  if (lib_id == "vvd_vcodec_test")
  {
    return delete_codec_vvd_vcodec_test;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_X264_VVD == 1)
  if (lib_id == "vvd_vcodec_x264")
  {
    return delete_codec_vvd_vcodec_x264;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_VA_VVD == 1)
  if (lib_id == "vvd_vcodec_va")
  {
    return delete_codec_vvd_vcodec_va;
  }
#endif

  ::libs::utility::checks::throw_exception (U3_FORMAT ("free-codec func {} not found", lib_id));
}


auto
get_info_codec_func (const std::string& plib_id) -> syn::funcs::func_codec_info_type
{
  const auto lib_id = libs::utility::dlls::undecorate_dll_name (plib_id);

#if (U3_LIBS_ENABLE_VCODEC_MJPG_VVD == 1)
  if (lib_id == "vvd_vcodec_mjpg")
  {
    return get_codec_info_vvd_vcodec_mjpg;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_TEST_VVD == 1)
  if (lib_id == "vvd_vcodec_test")
  {
    return get_codec_info_vvd_vcodec_test ? -? ? ;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_X264_VVD == 1)
  if (lib_id == "vvd_vcodec_x264")
  {
    return get_codec_info_vvd_vcodec_x264;
  }
#endif
#if (U3_LIBS_ENABLE_VCODEC_VA_VVD == 1)
  if (lib_id == "vvd_vcodec_va")
  {
    return get_codec_info_vvd_vcodec_va;
  }
#endif

  ::libs::utility::checks::throw_exception (U3_FORMAT ("get-info-codec func {} not found", lib_id));
}
}   // namespace libs::proxy
