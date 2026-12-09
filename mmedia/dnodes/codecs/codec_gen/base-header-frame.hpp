#pragma once
/**
\file       base-header-frame.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.10.2016
*/

namespace dnodes::codecs::codec_gen
{
/// Cтруктура, которая предворяет каждый сжатый кадр
/// Ее можно детектировать без создания кодека
struct BaseHeaderFrame final {
  BaseHeaderFrame ()
  {
    reset ();
  }

  ~BaseHeaderFrame () = default;

  auto
  reset () -> void
  {
    sinfo_.reset ();

    id_            = consts::id_frame;
    size_          = sizeof (BaseHeaderFrame);
    size_compress_ = 0;
    style_         = Frames::unknown;
    guid_          = libs::utility::uids::minor::id_val::unknown;
  }

  auto
  check () const -> bool
  {
    if (consts::id_frame != id_)
    {
      U3_XLOG_WARN ("invalid id compress frame:{} :{}", id_, consts::id_frame);
      return false;
    }
    if (size_ < sizeof (BaseHeaderFrame))
    {
      U3_XLOG_WARN ("invalid size (too small) compress frame:{} :{}", size_, sizeof (BaseHeaderFrame));
      return false;
    }
    if (!sinfo_.check ())
    {
      U3_XLOG_WARN ("check compress frame");
      return false;
    }
    return true;
  }

  std::uint64_t                      id_ { consts::id_frame };                                //< Идентификатор структуры, в принципе избыточен, константа. Добавлен для восстановления битых архивов
  Frames                             style_ { Frames::unknown };                              //< Тип сжатого кадра (I/P/B/etc), лежит в узком диапазоне значений
  std::uint32_t                      size_ { 0 };                                             //< Общий размер заголовка сжатого кадра, лежит в узком диапазоне значений
  std::uint32_t                      size_compress_ { 0 };                                    //< Размер сжатых данных, которые идут после данного заголовка
  libs::utility::uids::minor::id_val guid_ { libs::utility::uids::minor::id_val::unknown };   //< Идентификатор кодека, переменный. Идет последним, чтобы точнее разбирать битые архивы
  FrameDims                          sinfo_;                                                  //< Геометрические размеры кадра, лежит в узком диапазоне значений
};

inline auto
dump (const BaseHeaderFrame& val) -> void
{
}
}   // namespace dnodes::codecs::codec_gen
