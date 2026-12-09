#pragma once
/**
\file       header-iframe.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::codecs::codec_gen
{
/// Cтруктура, которая предворяет каждый сжатый I кадр для кодеков
struct HeaderIFrame final {
  HeaderIFrame ()
  {
    reset ();
  }

  ~HeaderIFrame () = default;

  auto
  reset () -> void
  {
    base_part_.reset ();
    props_.reset ();

    base_part_.size_  = sizeof (HeaderIFrame);
    base_part_.style_ = Frames::iframe;
    coff_             = 0;
    csize_            = 0;
  }

  auto
  check () const -> bool
  {
    if (!base_part_.check ())
    {
      U3_XLOG_WARN ("check base part compress frame");
      return false;
    }

    if (base_part_.size_ < sizeof (HeaderIFrame))
    {
      U3_XLOG_WARN ("size too small for i compress frame");
      return false;
    }
    return true;
  }

  BaseHeaderFrame         base_part_;     //< Базовая (плоская) часть
  std::uint32_t           coff_ { 0 };    //< Cмещение независимо сжатого потока
  std::uint32_t           csize_ { 0 };   //< Размер независимо сжатого потока
  syn::VideoCodecFlatProp props_;         //< Установки кодека, используемые для данного кадра (и дальнешей последовательности кадров, зависящих от данного)
};

/// Функция сброса поля в текстовый вид
/// \param[in]  val указатель на поле
/// \return текстовое описание поля
inline auto
dump (const HeaderIFrame& val) -> void
{
  dump (val.base_part_);
}
}   // namespace dnodes::codecs::codec_gen
