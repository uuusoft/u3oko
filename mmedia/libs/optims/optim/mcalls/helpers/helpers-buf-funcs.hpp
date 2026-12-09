#pragma once
/**
\file       helpers-buf-funcs.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::optim::mcalls::helpers
{
/// Вспомогательная функция проверки значения выравнивания данных на корректность
/// \param[in]  align  проверямое значение выравнивания данных
/// \return     true, если значение корректно
inline auto
check_align_mcall (const std::uint32_t align) -> bool
{
  if (1 != align && 2 != align && 8 != align && 16 != align && 32 != align && 64 != align)
  {
    U3_XLOG_ERROR ("align value:{}", align);
    return false;
  }
  return true;
}


inline auto
fill (io::ProxyBuf* buf, const std::int16_t val) -> void
{
  ::libs::utility::checks::throw_if (nullptr == buf);
  for (std::uint32_t indxy = 0; indxy < buf->height_; ++indxy)
  {
    std::int16_t* rbuf = buf->get_line (indxy);
    std::fill (&rbuf[0], &rbuf[buf->width_], val);
  }
}


inline auto
split_height (
  const std::uint32_t max_block,
  const std::uint32_t align_block,
  std::uint32_t       height,
  std::uint32_t&      ret) -> void
{
  ::libs::utility::checks::throw_if (max_block <= 0);
  ::libs::utility::checks::throw_if (((height % align_block) != 0));

  const std::uint32_t aligned_height { ::libs::utility::mem::align_value (height, align_block, true) };
  const std::uint32_t aligned_blocks { aligned_height / align_block };

  ret = max_block;
  while (ret > 1 && (aligned_blocks % ret))
  {
    --ret;
  }
}
}   // namespace libs::optim::mcalls::helpers
