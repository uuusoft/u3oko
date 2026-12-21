#pragma once
/**
\file       dump-buf2jpeg-file-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       29.07.2018
*/

namespace dnodes::codecs::codec_gen::helpers
{
inline auto
dump_buf2file (
  const syn::IVideoBuf::raw_ptr out_buf,
  const std::string&            name_file) -> void
{
  if (!out_buf || out_buf->get_flag (::services::dbufs::BufFlags::empty))
  {
    U3_LOG_DATA_INFO ("skip dump empty data:{}", name_file);
    return;
  }

  ::libs::utility::checks::throw_if (name_file.empty ());

  std::ofstream file (
    name_file.c_str (),
    std::ios_base::binary | std::ios_base::out | std::ios_base::trunc);

  if (!file.is_open ())
  {
    U3_LOG_DATA_ERROR ("open file for dump jpeg:{}", name_file);
    return;
  }

  const char*   write_data { ::services::dbufs::video::helpers::get_const_buf_as< const char* > (out_buf) };
  const auto*   head { ::libs::utility::casts::reinterpret_cast_helper< const ::dnodes::codecs::codec_gen::HeaderIFrame* > (write_data) };
  const char*   sdata { write_data + head->base_part_.size_ };
  const char*   cdata { sdata + head->coff_ };
  std::uint32_t src_size_res { head->csize_ };

  dump (*head);
  file.write (cdata, src_size_res);

  if (file.bad ())
  {
    U3_LOG_DATA_ERROR ("dump jpeg in file:{}", name_file);
  }
}
}   // namespace dnodes::codecs::codec_gen::helpers
