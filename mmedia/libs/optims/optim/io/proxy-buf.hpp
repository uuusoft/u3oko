#pragma once
/**
\file       proxy-buf.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
*/

namespace libs::optim::io
{
/// Легкий класс-обертка для работы с буфером данных
/// Используется для упрощения интерфейса для ряда операций над оригинальным буфером
struct ProxyBuf final {
  ProxyBuf () = default;

  ProxyBuf (
    std::int16_t* buf,
    std::uint32_t stride,
    std::uint32_t width,
    std::uint32_t height,
    const char*   debinfo) :

    buf_ (buf),
    stride_ (stride),
    width_ (width),
    height_ (height),
    const_data_ (false)
  {
    check (debinfo);
  }

  ProxyBuf (
    const std::int16_t* buf,
    std::uint32_t       stride,
    std::uint32_t       width,
    std::uint32_t       height,
    const char*         debinfo) :

    buf_ (const_cast< std::int16_t* > (buf)),
    stride_ (stride),
    width_ (width),
    height_ (height),
    const_data_ (true)
  {
    check (debinfo);
  }

  ProxyBuf (
    std::uint8_t* buf,
    std::uint32_t stride,
    std::uint32_t width,
    std::uint32_t height,
    const char*   debinfo) :

    buf_ (::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (buf)),
    stride_ (stride),
    width_ (width),
    height_ (height),
    const_data_ (false)
  {
    check (debinfo);
  }

  ProxyBuf (
    const std::uint8_t* buf,
    std::uint32_t       stride,
    std::uint32_t       width,
    std::uint32_t       height,
    const char*         debinfo) :

    buf_ (::libs::utility::casts::const_cast_helper (::libs::utility::casts::reinterpret_cast_helper< const std::int16_t* > (buf))),
    stride_ (stride),
    width_ (width),
    height_ (height),
    const_data_ (true)
  {
    check (debinfo);
  }

  explicit ProxyBuf (
    syn::IVideoBuf::raw_ptr buf,
    const std::string_view& debinfo)
  {
    if (nullptr == buf || 0 == (*buf)[::services::dbufs::MemVars::size_buf])
    {
      reset ();
      return;
    }

    reinit (buf, debinfo);
  }

  explicit ProxyBuf (
    syn::IVideoBuf::craw_ptr buf,
    const std::string_view&  debinfo)
  {
    if (nullptr == buf || 0 == (*buf)[::services::dbufs::MemVars::size_buf])
    {
      reset ();
      const_data_ = true;
      return;
    }

    reinit (const_cast< syn::IVideoBuf::raw_ptr > (buf), debinfo);
    const_data_ = true;
  }

  ~ProxyBuf () = default;

  auto
  reinit (
    syn::IVideoBuf::raw_ptr src,
    const std::string_view& debinfo) -> void
  {
    ::libs::utility::checks::throw_if (nullptr == src);
    std::int16_t* buf { src->get_flag (services::dbufs::BufFlags::null) ? nullptr : services::dbufs::video::helpers::get_data_as< std::int16_t* > (src) };

    set_buf (buf);

    stride_ = src->get_dim_var (::services::dbufs::video::Dims::stride);
    width_  = src->get_dim_var (::services::dbufs::video::Dims::width);
    height_ = src->get_dim_var (::services::dbufs::video::Dims::height);

    const_data_ = false;
    check (debinfo);
  }

  auto
  reset () -> void
  {
    buf_        = nullptr;
    stride_     = 0;
    width_      = 0;
    height_     = 0;
    const_data_ = false;
  }

  /// Функция отключения флага константности
  /// Введена т.к. иногда требуется изменить параметры константного буфера
  /// EAI-REFACT
  auto
  reset_const () -> void
  {
    const_data_ = false;
  }

  auto
  check (const std::string_view& info) const -> void
  {
    if (!buf_)
    {
      return;
    }
    ::libs::utility::checks::throw_if (width_ > stride_, U3_FORMAT ("stride:{} less width:{} {}", stride_, width_, info));
    // Эти проверки не должны выбрасывать исключения, т.к. это допустимая ситуация во внешней логике
    // ::libs::utility::checks::test (stride_, "zero stride: " << info);
    // ::libs::utility::checks::test (width_, "zero width: " << info);
    // ::libs::utility::checks::test (height_, "zero height: " << info);
  }

  auto
  self_test () const -> bool
  {
    return buf_ && stride_ && width_ && height_ && width_ <= stride_;
  }

  auto
  buf () -> std::int16_t*
  {
    ::libs::utility::checks::throw_if (const_data_);
    return buf_;
  }

  auto
  buf () const -> const std::int16_t*
  {
    return buf_;
  }

  auto
  ubuf () -> std::uint8_t*
  {
    ::libs::utility::checks::throw_if (const_data_);
    return ::libs::utility::casts::reinterpret_cast_helper< std::uint8_t* > (buf_);
  }

  auto
  ubuf () const -> const std::uint8_t*
  {
    return ::libs::utility::casts::reinterpret_cast_helper< const std::uint8_t* > (buf_);
  }

  auto
  set_buf (int16_t* buf) -> void
  {
    buf_        = buf;
    const_data_ = false;
  }

  auto
  set_ubuf (uint8_t* buf) -> void
  {
    ::libs::utility::checks::throw_if (false == (bool) buf);
    buf_        = ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (buf);
    const_data_ = false;
  }

  auto
  get_line (std::uint32_t indx, bool unsafe = false) -> std::int16_t*
  {
    ::libs::utility::checks::throw_if (const_data_);
    ::libs::utility::checks::throw_if (nullptr == buf_);
    ::libs::utility::checks::throw_if (indx >= height_, U3_FORMAT ("indx < height_ {} {}", indx, height_));
    return ::libs::utility::casts::reinterpret_cast_helper< std::int16_t* > (ubuf () + stride_ * indx);
  }

  auto
  get_cline (std::uint32_t indx, bool unsafe = false) const -> const std::int16_t*
  {
    ::libs::utility::checks::throw_if (nullptr == buf_);
    ::libs::utility::checks::throw_if (indx >= height_, U3_FORMAT ("indx < height_ {} {}", indx, height_));
    return ::libs::utility::casts::reinterpret_cast_helper< const std::int16_t* > (ubuf () + stride_ * indx);
  }

  // EAI-REFACT to private
  std::uint32_t width_ { 0 };    //< Ширина данных в пикселях
  std::uint32_t height_ { 0 };   //< Высота данных в пикселях
  std::uint32_t stride_ { 0 };   //< Ширина строки в байтах

  private:
  std::int16_t* buf_ { nullptr };        //< Указатель на буфер с данными
  bool          const_data_ { false };   //< Флаг константности данных EAI-REFACT remove
};
}   // namespace libs::optim::io
