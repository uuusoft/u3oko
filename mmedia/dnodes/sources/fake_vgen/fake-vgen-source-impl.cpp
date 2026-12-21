/**
\file       fake-vgen-source-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.06.2016
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "fake-vgen-includes-int.hpp"
#include "fake-vgen-source-impl.hpp"

namespace dnodes::sources::fake_vgen
{
SourceImpl::SourceImpl ()
{
  fill_rand_vals ();
  init_gen_funcs ();
}


SourceImpl::~SourceImpl ()
{
  ::libs::utility::checks::test (free_int (), "SourceImpl::~SourceImpl");
}


auto
SourceImpl::init_int () -> void
{
}


auto
SourceImpl::start_int () -> void
{
  frame_counter_ = 0;
}


auto
SourceImpl::stop_int () -> void
{
}


auto
SourceImpl::get_sources_int (std::vector< syn::DataSourceInfo >& sources) -> void
{
  sources.emplace_back (
    "synthetics",
    libs::events_media::events::DataSources::video,
    0,
    1);
}


auto
SourceImpl::get_raw_data_int (
  syn::pkeys2bufs_type& bufs,
  syn::tevents_type*    events) -> void
{
  U3_CALL_TRACE_DBG;
  auto& buf { (*bufs)[::services::dbufs::video::consts::offs::raw] };
  ::libs::utility::checks::throw_if (false == (bool) buf);

  buf->set_flag (::services::dbufs::BufFlags::empty, true);

  boost::posix_time::ptime now_time { boost::posix_time::microsec_clock::universal_time () };
  const auto&              props { srcimpinfo_.capture_props_ };
  const auto               px_format { syn::id_val::device_specific == props->capi_.px_format_ ? syn::id_val::yuy2 : props->capi_.px_format_ };
  const auto               add_conv_support { syn::id_val::y16 == px_format };

  auto alloc_info = ::services::dbufs::video::AllocParams (
    props->capi_.width_,
    props->capi_.height_,
    0,
    px_format,
    services::dbufs::video::DimChecks::enable);

  if (add_conv_support)
  {
    alloc_info.flags_[::services::dbufs::BufFlags::convolution_support] = true;
  }

  buf->buf_alloc (alloc_info);

  auto it_make_func { gen_funcs_.find (px_format) };
  ::libs::utility::checks::throw_if (it_make_func == gen_funcs_.end (), "null make buffer func fake camera");
  buf->set_format (px_format);
  auto& make_func { it_make_func->second };

  make_func (
    buf->get_dim_var (::services::dbufs::video::Dims::width),
    buf->get_dim_var (::services::dbufs::video::Dims::height),
    buf->get_dim_var (::services::dbufs::video::Dims::stride),
    services::dbufs::video::helpers::get_data (buf.get ()));

  buf->set_mem_var (
    ::services::dbufs::MemVars::size_data,
    static_cast< syn::mem_var_type > (buf->get_dim_var (syn::Dims::stride) * props->capi_.height_));

  ++indx_bcomp_;
  ++frame_counter_;
  time_last_frame_ = now_time;
}


auto
SourceImpl::set_cpu_int (::libs::utility::sys::cpu::CpuExts current_optim) -> void
{
}


auto
SourceImpl::free_int () -> bool
{
  stop ();
  return true;
}


auto
SourceImpl::update_source_info_int (const syn::SourceImplInfo& info) -> void
{
  const auto& px_format { srcimpinfo_.capture_props_->capi_.px_format_ };
  U3_CALL_TRACE_INFO ("update format:{}", ::libs::utility::uids::get_readable_name (px_format));
  ::libs::utility::checks::test (
    !gen_funcs_[px_format],
    U3_FORMAT ("try use unsupported format fake camera:{}", ::libs::utility::uids::get_readable_name (px_format)));
}


auto
SourceImpl::fill_rand_vals () -> void
{
  std::random_device seed;

  std::default_random_engine       eng { seed () };
  std::uniform_real_distribution<> dist { 0, 1 };

  rand_bcomp_.fill (0);
  for (std::uint8_t& val : rand_bcomp_)
  {
    val = U3_CAST_UINT8 (128 + dist (eng) * 127);
  }
}


auto
SourceImpl::init_gen_funcs () -> void
{
  U3_LOG_DATA_DBG ("dnodes::sources::fake_vgen::SourceImpl::init_gen_funcs");
  constexpr uint32_t col_width { 30 };

  auto col2r = [this] (std::uint32_t colpos) -> std::uint8_t { 
    const std::uint8_t bcomp = rand_bcomp_[indx_bcomp_ % rand_bcomp_.size ()];    
    return colpos <= 9 ? bcomp : 0; };

  auto col2g = [this] (std::uint32_t colpos) -> std::uint8_t { 
    const std::uint8_t bcomp = rand_bcomp_[indx_bcomp_ % rand_bcomp_.size ()];
    return colpos >= 10 && colpos <= 19 ? bcomp : 0; };

  auto col2b = [this] (std::uint32_t colpos) -> std::uint8_t { 
    const std::uint8_t bcomp = rand_bcomp_[indx_bcomp_ % rand_bcomp_.size ()];
    return colpos >= 20 && colpos <= 29 ? bcomp : 0; };

  //  yuy2
  gen_funcs_[syn::id_val::yuy2] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow = beg_buf + static_cast< size_t > (iy * stride);
      for (std::uint32_t ix = 0; ix < width; ix += 2)
      {
        const std::uint32_t colpos { ix % col_width };
        const auto          r { col2r (colpos) };
        const auto          g { col2g (colpos) };
        const auto          b { col2b (colpos) };

        prow[2 * ix + 0] = ::libs::optim::convert::gen::rgb2y (r, g, b);   // y
        prow[2 * ix + 1] = ::libs::optim::convert::gen::rgb2u (r, g, b);   // u
        prow[2 * ix + 2] = ::libs::optim::convert::gen::rgb2y (r, g, b);   // y
        prow[2 * ix + 3] = ::libs::optim::convert::gen::rgb2v (r, g, b);   // v
      }
    }
  };

  // yuyv
  gen_funcs_[syn::id_val::yuyv] = gen_funcs_[syn::id_val::yuy2];

  //  uyvy
  gen_funcs_[syn::id_val::uyvy] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow { beg_buf + static_cast< size_t > (iy * stride) };
      for (std::uint32_t ix = 0; ix < width; ix += 2)
      {
        const std::uint32_t colpos { ix % col_width };
        const auto          r { col2r (colpos) };
        const auto          g { col2g (colpos) };
        const auto          b { col2b (colpos) };

        prow[2 * ix + 0] = ::libs::optim::convert::gen::rgb2u (r, g, b);   // u
        prow[2 * ix + 1] = ::libs::optim::convert::gen::rgb2y (r, g, b);   // y
        prow[2 * ix + 2] = ::libs::optim::convert::gen::rgb2v (r, g, b);   // v
        prow[2 * ix + 3] = ::libs::optim::convert::gen::rgb2y (r, g, b);   // y
      }
    }
  };

  // rgb24
  gen_funcs_[syn::id_val::rgb24] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow { beg_buf + static_cast< size_t > (iy * stride) };
      for (std::uint32_t ix = 0; ix < width; ++ix)
      {
        const std::uint32_t colpos { ix % col_width };

        prow[3 * ix + 0] = col2r (colpos);
        prow[3 * ix + 1] = col2g (colpos);
        prow[3 * ix + 2] = col2b (colpos);
      }
    }
  };

  // y8
  gen_funcs_[syn::id_val::y8] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow { beg_buf + static_cast< size_t > (iy * stride) };
      for (std::uint32_t ix = 0; ix < width; ++ix)
      {
        const std::uint32_t colpos { ix % col_width };
        prow[ix] = (col2r (colpos) + col2g (colpos) + col2b (colpos)) / 3;
      }
    }
  };

  // y16
  gen_funcs_[syn::id_val::y16] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint16_t* prow { ::libs::utility::casts::reinterpret_cast_helper< std::uint16_t* > (beg_buf + static_cast< size_t > (iy * stride)) };
      for (std::uint32_t ix = 0; ix < width; ++ix)
      {
        const std::uint32_t colpos { ix % col_width };
        prow[ix] = (col2r (colpos) + col2g (colpos) + col2b (colpos)) / 3;
      }
    }
  };

  // rgb32
  gen_funcs_[syn::id_val::rgb32] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow { beg_buf + static_cast< size_t > (iy * stride) };
      for (std::uint32_t ix = 0; ix < width; ++ix)
      {
        const std::uint32_t colpos { ix % col_width };

        prow[4 * ix + 0] = col2r (colpos);
        prow[4 * ix + 1] = col2g (colpos);
        prow[4 * ix + 2] = col2b (colpos);
        prow[4 * ix + 3] = 0;
      }
    }
  };

  // i420
  gen_funcs_[syn::id_val::i420] =
    [col2r, col2g, col2b] (std::uint32_t width, std::uint32_t height, std::uint32_t stride, std::uint8_t* beg_buf) -> void {
    std::uint8_t* beg_ubuf { beg_buf + static_cast< size_t > (stride * height) };
    std::uint8_t* beg_vbuf { beg_buf + stride * height + static_cast< size_t > (stride * (height >> 1)) };

    for (std::uint32_t iy = 0; iy < height; ++iy)
    {
      std::uint8_t* prow { beg_buf + static_cast< std::size_t > (iy * stride) };
      std::uint8_t* purow { beg_ubuf + static_cast< std::size_t > ((iy >> 1) * stride) };
      std::uint8_t* pvrow { beg_vbuf + static_cast< std::size_t > ((iy >> 1) * stride) };
      for (std::uint32_t ix = 0; ix < width; ix += 2)
      {
        const std::uint32_t colpos { ix % col_width };
        const auto          r { col2r (colpos) };
        const auto          g { col2g (colpos) };
        const auto          b { col2b (colpos) };

        prow[ix + 0] = ::libs::optim::convert::gen::rgb2y (r, g, b);
        prow[ix + 1] = ::libs::optim::convert::gen::rgb2y (r, g, b);

        purow[ix >> 1] = ::libs::optim::convert::gen::rgb2u (r, g, b);
        pvrow[ix >> 1] = ::libs::optim::convert::gen::rgb2v (r, g, b);
      }
    }
  };
}
}   // namespace dnodes::sources::fake_vgen
