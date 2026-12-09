#pragma once
/**
\file       enum-frames.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace dnodes::codecs::codec_gen
{
/// Стиль сжатого кадра
enum class Frames : std::uint32_t
{
  unknown  = 0x0,   //< Неизвестно/не установлено, для общности
  iframe   = 0x1,   //< I кадр
  idrframe = 0x2,   //< IDR кадр
  pframe   = 0x3,   //< P кадр
  bframe   = 0x4    //< B кадр
};

// EAI-REFACT
/// Функция сброса поля в текстовый вид
/// \param[in]  val указатель на поле
/// \return     текстовое описание поля
inline auto
to_string (const Frames& val) -> std::string
{
  switch (val)
  {
  case Frames::unknown:
    return "unknown";
  case Frames::iframe:
    return "iframe";
  case Frames::idrframe:
    return "idrframe";
  case Frames::pframe:
    return "pframe";
  case Frames::bframe:
    return "bframe";
  default:
    return U3_FORMAT ("unknown Frames {}", U3_CAST_INT32_FORCE (val));
  }
}
}   // namespace dnodes::codecs::codec_gen
