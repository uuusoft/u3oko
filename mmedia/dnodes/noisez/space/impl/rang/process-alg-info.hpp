#pragma once
/**
\file       process-alg-info.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::noisez::space::impl::rang
{
/// Тип для группировки параметров вызова функции фильтрации
struct ProcessAlgInfo final {
  ProcessAlgInfo ()  = default;
  ~ProcessAlgInfo () = default;

  auto
  reset () -> void
  {
    buf_       = nullptr;
    sbuf_      = nullptr;
    dbuf_      = nullptr;
    pfinfo_    = nullptr;
    impl_info_ = nullptr;
  }

  auto
  check () const -> bool
  {
    if (!buf_ || !sbuf_ || !pfinfo_ || !impl_info_)
    {
      ::libs::utility::checks::mark ("failed");
      return false;
    }
    if (impl_info_->use_cond_buf_)
    {
      return dbuf_ ? true : false;
    }
    return true;
  }

  syn::ProxyBuf*                       buf_ { nullptr };         //< Буфер для результата фильтрации
  const syn::ProxyBuf*                 sbuf_ { nullptr };        //< Буфер входных данных
  const syn::ProxyBuf*                 dbuf_ { nullptr };        //< Опциональный буфер условий фильтрации
  InfoFilter*                          pfinfo_ { nullptr };      //< Указатель на узел графа потока фильтрации
  syn::MedianSpaceFilterProp::craw_ptr impl_info_ { nullptr };   //< Параметры фильтрации
};
}   // namespace dnodes::noisez::space::impl::rang
