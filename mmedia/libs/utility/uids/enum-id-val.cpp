/**
\file       enum-id-val.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-utility-lib-includes-int.hpp"
#include "enum-id-val.hpp"

namespace libs::utility::uids::minor::consts
{
inline const utils::cuuid unknown           = utils::cuuid { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
inline const utils::cuuid device_specific   = utils::cuuid { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01 };
inline const utils::cuuid compressed        = utils::cuuid { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02 };
inline const utils::cuuid y8                = utils::cuuid { 0x59, 0x38, 0x20, 0x20, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid y16               = utils::cuuid { 0x59, 0x31, 0x36, 0x20, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid i420              = utils::cuuid { 0x49, 0x34, 0x32, 0x30, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid yuy2              = utils::cuuid { 0x59, 0x55, 0x59, 0x32, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid ycb               = utils::cuuid { 0x59, 0x43, 0x42, 0x00, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid uyvy              = utils::cuuid { 0x55, 0x59, 0x56, 0x59, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid rgb24             = utils::cuuid { 0x7d, 0xeb, 0x36, 0xe4, 0x4f, 0x52, 0xce, 0x11, 0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70 };
inline const utils::cuuid rgb555            = utils::cuuid { 0x7c, 0xeb, 0x36, 0xe4, 0x4f, 0x52, 0xce, 0x11, 0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70 };
inline const utils::cuuid rgb565            = utils::cuuid { 0x7b, 0xeb, 0x36, 0xe4, 0x4f, 0x52, 0xce, 0x11, 0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70 };
inline const utils::cuuid rgb8              = utils::cuuid { 0x7a, 0xeb, 0x36, 0xe4, 0x4f, 0x52, 0xce, 0x11, 0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70 };
inline const utils::cuuid rgb32             = utils::cuuid { 0x7e, 0xeb, 0x36, 0xe4, 0x4f, 0x52, 0xce, 0x11, 0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70 };
inline const utils::cuuid iyuv              = utils::cuuid { 0x49, 0x59, 0x55, 0x56, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid yv12              = utils::cuuid { 0x59, 0x56, 0x31, 0x32, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid yvu9              = utils::cuuid { 0x59, 0x56, 0x55, 0x39, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid yuyv              = utils::cuuid { 0x59, 0x55, 0x59, 0x56, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid y211              = utils::cuuid { 0x59, 0x32, 0x31, 0x31, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid if09              = utils::cuuid { 0x49, 0x46, 0x30, 0x39, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid nv21              = utils::cuuid { 0x4E, 0x56, 0x31, 0x32, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid mjpg              = utils::cuuid { 0x47, 0x50, 0x4A, 0x4D, 0x00, 0x00, 0x00, 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid rgba_fp16         = utils::cuuid { 'r', 'g', 'b', 'a', 'f', '1', '6', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid raw16             = utils::cuuid { 'r', 'a', 'w', '1', '6', ' ', ' ', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid raw_private       = utils::cuuid { 'r', 'a', 'w', 'p', 'r', 'i', 'v', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid raw10             = utils::cuuid { 'r', 'a', 'w', '1', '0', ' ', ' ', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid raw12             = utils::cuuid { 'r', 'a', 'w', '1', '2', ' ', ' ', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid depth16           = utils::cuuid { 'd', 'e', 'p', 't', 'h', '1', '6', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid depth_point_cloud = utils::cuuid { 'd', 'e', 'p', 't', 'h', 'p', 't', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid depth_jpeg        = utils::cuuid { 'd', 'e', 'p', 't', 'h', 'j', 'p', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid heic              = utils::cuuid { 'h', 'e', 'i', 'c', ' ', ' ', ' ', 0x10, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid any_codec         = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'a', 'n', 'y', ' ', ' ', '0', '0' };
inline const utils::cuuid mjpeg             = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'm', 'j', 'p', 'e', 'g', '0', '0' };
inline const utils::cuuid mjpg1             = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'm', 'j', 'p', 'g', '1', '0', '0' };
inline const utils::cuuid mjpg2             = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'm', 'j', 'p', 'g', '2', '0', '0' };
inline const utils::cuuid mjpg4             = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'm', 'j', 'p', 'g', '4', '0', '0' };
inline const utils::cuuid x264              = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', '2', '6', '4', '0', '0', '0', '0' };
inline const utils::cuuid x265              = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', '2', '6', '5', '0', '0', '0', '0' };
inline const utils::cuuid test              = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 't', 'e', 's', 't', '0', '0', '0' };
inline const utils::cuuid vp7               = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'v', 'p', '7', ' ', '0', '0', '0' };
inline const utils::cuuid vp9               = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'v', 'p', '9', ' ', '0', '0', '0' };
inline const utils::cuuid av1               = utils::cuuid { 'u', 'u', 'u', 'v', 'c', 'o', 'd', 'e', 'c', 'a', 'v', '1', ' ', '0', '0', '0' };
inline const utils::cuuid mp3               = utils::cuuid { 'u', 'u', 'u', 'a', 'c', 'o', 'd', 'e', 'c', 'm', 'p', '3', ' ', '0', '0', '0' };
inline const utils::cuuid aac               = utils::cuuid { 'u', 'u', 'u', 'a', 'c', 'o', 'd', 'e', 'c', 'a', 'a', 'c', ' ', '0', '0', '0' };
inline const utils::cuuid ogg               = utils::cuuid { 'u', 'u', 'u', 'a', 'c', 'o', 'd', 'e', 'c', 'o', 'g', 'g', ' ', '0', '0', '0' };
inline const utils::cuuid ilbc              = utils::cuuid { 'u', 'u', 'u', 'a', 'c', 'o', 'd', 'e', 'c', 'i', 'l', 'b', 'c', '0', '0', '0' };
inline const utils::cuuid g723_1            = utils::cuuid { 'u', 'u', 'u', 'a', 'c', 'o', 'd', 'e', 'c', 'g', '7', '2', '3', '-', '1', '0' };
inline const utils::cuuid cat_video_device  = utils::cuuid { 0x10, 0xB3, 0x0B, 0x86, 0x01, 0x5D, 0xd0, 0x11, 0xBD, 0x3B, 0x00, 0xA0, 0xC9, 0x11, 0xCE, 0x86 };
inline const utils::cuuid audio_devices     = utils::cuuid { 0x62, 0xa7, 0xd9, 0x33, 0xc8, 0x90, 0xd0, 0x11, 0xbd, 0x43, 0x0, 0xa0, 0xc9, 0x11, 0xce, 0x86 };
inline const utils::cuuid audio_compressors = utils::cuuid { 0x61, 0xa7, 0xd9, 0x33, 0xc8, 0x90, 0xd0, 0x11, 0xbd, 0x43, 0x0, 0xa0, 0xc9, 0x11, 0xce, 0x86 };
inline const utils::cuuid audio_renderers   = utils::cuuid { 0xe1, 0x58, 0xf1, 0xe0, 0x04, 0xcb, 0xd0, 0x11, 0xbd, 0x4e, 0x0, 0xa0, 0xc9, 0x11, 0xce, 0x86 };
inline const utils::cuuid legacy_am_filters = utils::cuuid { 0xF1, 0x63, 0x38, 0x08, 0xDE, 0x70, 0xd0, 0x11, 0xBD, 0x40, 0x00, 0xA0, 0xC9, 0x11, 0xCE, 0x86 };
inline const utils::cuuid midi_renders      = utils::cuuid { 0x52, 0x24, 0xfE, 0x4E, 0x8A, 0x16, 0xd1, 0x11, 0xBC, 0x76, 0x0, 0xc0, 0x4F, 0xB9, 0x45, 0x3B };
inline const utils::cuuid video_compressors = utils::cuuid { 0x60, 0xa7, 0xd9, 0x33, 0xc8, 0x90, 0xd0, 0x11, 0xbd, 0x43, 0x0, 0xa0, 0xc9, 0x11, 0xce, 0x86 };
inline const utils::cuuid video             = utils::cuuid { 0x76, 0x69, 0x64, 0x73, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid audio             = utils::cuuid { 0x61, 0x75, 0x64, 0x73, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 };
inline const utils::cuuid ctrl_driver_dshow = utils::cuuid { 0x85, 0x75, 0x3f, 0x6f, 0x81, 0x69, 0x49, 0xcb, 0x9f, 0x53, 0x49, 0xfb, 0x0a, 0xe7, 0x8e, 0x35 };
inline const utils::cuuid idata_source      = utils::cuuid { 0xb3, 0x94, 0xa4, 0x8c, 0x2a, 0x81, 0x42, 0xc0, 0x89, 0xf0, 0x5e, 0xba, 0x7c, 0xb5, 0xa7, 0xf1 };
}   // namespace libs::utility::uids::minor::consts


namespace libs::utility::uids::minor
{
auto
get (const id_val& par) -> const utils::cuuid&
{
  static const boost::unordered_flat_map< id_val, const utils::cuuid > vals {
    { id_val::unknown, consts::unknown },
    { id_val::device_specific, consts::device_specific },
    { id_val::compressed, consts::compressed },
    { id_val::y8, consts::y8 },
    { id_val::y16, consts::y16 },
    { id_val::i420, consts::i420 },
    { id_val::yuy2, consts::yuy2 },
    { id_val::ycb, consts::ycb },
    { id_val::uyvy, consts::uyvy },
    { id_val::rgb24, consts::rgb24 },
    { id_val::rgb555, consts::rgb555 },
    { id_val::rgb565, consts::rgb565 },
    { id_val::rgb8, consts::rgb8 },
    { id_val::rgb32, consts::rgb32 },
    { id_val::iyuv, consts::iyuv },
    { id_val::yv12, consts::yv12 },
    { id_val::yvu9, consts::yvu9 },
    { id_val::yuyv, consts::yuyv },
    { id_val::y211, consts::y211 },
    { id_val::if09, consts::if09 },
    { id_val::nv21, consts::nv21 },
    { id_val::mjpg, consts::mjpg },
    { id_val::rgba_fp16, consts::rgba_fp16 },
    { id_val::raw16, consts::raw16 },
    { id_val::raw_private, consts::raw_private },
    { id_val::raw10, consts::raw10 },
    { id_val::raw12, consts::raw12 },
    { id_val::depth16, consts::depth16 },
    { id_val::depth_point_cloud, consts::depth_point_cloud },
    { id_val::depth_jpeg, consts::depth_jpeg },
    { id_val::heic, consts::heic },
    { id_val::any_codec, consts::any_codec },
    { id_val::mjpeg, consts::mjpeg },
    { id_val::mjpg1, consts::mjpg1 },
    { id_val::mjpg2, consts::mjpg2 },
    { id_val::mjpg4, consts::mjpg4 },
    { id_val::x264, consts::x264 },
    { id_val::x265, consts::x265 },
    { id_val::test, consts::test },
    { id_val::vp7, consts::vp7 },
    { id_val::vp9, consts::vp9 },
    { id_val::av1, consts::av1 },
    { id_val::mp3, consts::mp3 },
    { id_val::aac, consts::aac },
    { id_val::ogg, consts::ogg },
    { id_val::ilbc, consts::ilbc },
    { id_val::g723_1, consts::g723_1 },
    { id_val::cat_video_device, consts::cat_video_device },
    { id_val::audio_devices, consts::audio_devices },
    { id_val::audio_compressors, consts::audio_compressors },
    { id_val::audio_renderers, consts::audio_renderers },
    { id_val::legacy_am_filters, consts::legacy_am_filters },
    { id_val::midi_renders, consts::midi_renders },
    { id_val::video_compressors, consts::video_compressors },
    { id_val::video, consts::video },
    { id_val::audio, consts::audio },
    { id_val::ctrl_driver_dshow, consts::ctrl_driver_dshow },
    { id_val::idata_source, consts::idata_source }
  };

  auto finger = vals.find (par);
  if (vals.end () == finger)
  {
    static const utils::cuuid invalid;
    return invalid;
  }
  return finger->second;
}


auto
get (const utils::cuuid& par) -> minor::id_val
{
  static const boost::unordered_flat_map< utils::cuuid, const minor::id_val > vals {
    { consts::unknown, id_val::unknown },
    { consts::device_specific, id_val::device_specific },
    { consts::compressed, id_val::compressed },
    { consts::y8, id_val::y8 },
    { consts::y16, id_val::y16 },
    { consts::i420, id_val::i420 },
    { consts::yuy2, id_val::yuy2 },
    { consts::ycb, id_val::ycb },
    { consts::uyvy, id_val::uyvy },
    { consts::rgb24, id_val::rgb24 },
    { consts::rgb555, id_val::rgb555 },
    { consts::rgb565, id_val::rgb565 },
    { consts::rgb8, id_val::rgb8 },
    { consts::rgb32, id_val::rgb32 },
    { consts::iyuv, id_val::iyuv },
    { consts::yv12, id_val::yv12 },
    { consts::yvu9, id_val::yvu9 },
    { consts::yuyv, id_val::yuyv },
    { consts::y211, id_val::y211 },
    { consts::if09, id_val::if09 },
    { consts::nv21, id_val::nv21 },
    { consts::mjpg, id_val::mjpg },
    { consts::rgba_fp16, id_val::rgba_fp16 },
    { consts::raw16, id_val::raw16 },
    { consts::raw_private, id_val::raw_private },
    { consts::raw10, id_val::raw10 },
    { consts::raw12, id_val::raw12 },
    { consts::depth16, id_val::depth16 },
    { consts::depth_point_cloud, id_val::depth_point_cloud },
    { consts::depth_jpeg, id_val::depth_jpeg },
    { consts::heic, id_val::heic },
    { consts::any_codec, id_val::any_codec },
    { consts::mjpeg, id_val::mjpeg },
    { consts::mjpg1, id_val::mjpg1 },
    { consts::mjpg2, id_val::mjpg2 },
    { consts::mjpg4, id_val::mjpg4 },
    { consts::x264, id_val::x264 },
    { consts::x265, id_val::x265 },
    { consts::test, id_val::test },
    { consts::vp7, id_val::vp7 },
    { consts::vp9, id_val::vp9 },
    { consts::av1, id_val::av1 },
    { consts::mp3, id_val::mp3 },
    { consts::aac, id_val::aac },
    { consts::ogg, id_val::ogg },
    { consts::ilbc, id_val::ilbc },
    { consts::g723_1, id_val::g723_1 },
    { consts::cat_video_device, id_val::cat_video_device },
    { consts::audio_devices, id_val::audio_devices },
    { consts::audio_compressors, id_val::audio_compressors },
    { consts::audio_renderers, id_val::audio_renderers },
    { consts::legacy_am_filters, id_val::legacy_am_filters },
    { consts::midi_renders, id_val::midi_renders },
    { consts::video_compressors, id_val::video_compressors },
    { consts::video, id_val::video },
    { consts::audio, id_val::audio },
    { consts::ctrl_driver_dshow, id_val::ctrl_driver_dshow },
    { consts::idata_source, id_val::idata_source }
  };

  auto finger = vals.find (par);
  if (vals.end () == finger)
  {
    return id_val::unknown;
  }
  return finger->second;
}


auto
to_string (const id_val& val) -> const std::string&
{
  static const boost::unordered_flat_map< id_val, const std::string > vals {
    { id_val::device_specific, "device_specific" },
    { id_val::compressed, "compressed" },
    { id_val::y8, "y8" },
    { id_val::y16, "y16" },
    { id_val::i420, "i420" },
    { id_val::yuy2, "yuy2" },
    { id_val::ycb, "ycb" },
    { id_val::uyvy, "uyvy" },
    { id_val::rgb24, "rgb24" },
    { id_val::rgb555, "rgb555" },
    { id_val::rgb565, "rgb565" },
    { id_val::rgb8, "rgb8" },
    { id_val::rgb32, "rgb32" },
    { id_val::iyuv, "iyuv" },
    { id_val::yv12, "yv12" },
    { id_val::yvu9, "yvu9" },
    { id_val::yuyv, "yuyv" },
    { id_val::y211, "y211" },
    { id_val::if09, "if09" },
    { id_val::nv21, "nv21" },
    { id_val::mjpg, "mjpg" },
    { id_val::rgba_fp16, "rgba_fp16" },
    { id_val::raw16, "raw16" },
    { id_val::raw_private, "raw_private" },
    { id_val::raw10, "raw10" },
    { id_val::raw12, "raw12" },
    { id_val::depth16, "depth16" },
    { id_val::depth_point_cloud, "depth_point_cloud" },
    { id_val::depth_jpeg, "depth_jpeg" },
    { id_val::heic, "heic" },
    { id_val::video, "video" },
    { id_val::any_codec, "any_codec" },
    { id_val::mjpeg, "mjpeg" },
    { id_val::mjpg1, "mjpg1" },
    { id_val::mjpg2, "mjpg2" },
    { id_val::mjpg4, "mjpg4" },
    { id_val::x264, "x264" },
    { id_val::x265, "x265" },
    { id_val::test, "test" },
    { id_val::vp7, "vp7" },
    { id_val::av1, "av1" },
    { id_val::vp9, "vp9" },
    { id_val::audio, "audio" },
    { id_val::mp3, "mp3" },
    { id_val::aac, "aac" },
    { id_val::ogg, "ogg" },
    { id_val::ilbc, "ilbc" },
    { id_val::g723_1, "g723_1" },
    { id_val::ctrl_driver_dshow, "ctrl_driver_dshow" },
    { id_val::idata_source, "idata_source" },
    { id_val::cat_video_device, "cat_video_device" },
    { id_val::audio_devices, "audio_devices" },
    { id_val::audio_compressors, "audio_compressors" },
    { id_val::audio_renderers, "audio_renderers" },
    { id_val::legacy_am_filters, "legacy_am_filters" },
    { id_val::midi_renders, "midi_renders" },
    { id_val::video_compressors, "video_compressors" },
    { id_val::unknown, "unknown" }
  };

  auto finger = vals.find (val);
  if (finger == vals.end ())
  {
    U3_XLOG_WARN ("unknown id_val:{}", std::to_underlying (val));
    finger = vals.find (id_val::unknown);
  }
  return finger->second;
}


auto
from_raw_value (std::uint32_t val) -> id_val
{
  return casts::static_cast_helper< id_val > (val);
}
}   // namespace libs::utility::uids::minor
