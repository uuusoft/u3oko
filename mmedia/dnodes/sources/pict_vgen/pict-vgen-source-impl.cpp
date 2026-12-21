/**
\file       pict-vgen-source-impl.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "-picter-vgen-includes-int.hpp"
#include "pict-vgen-source-impl.hpp"

namespace dnodes::sources::pict_vgen
{
auto
image2frame (const std::string& val) -> Image2Frames
{
  static const boost::unordered_flat_map< std::string, const Image2Frames, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> > vals = {
    { "one", Image2Frames::one },
    { "scroll", Image2Frames::scroll }
  };

  const auto finger { vals.find (val) };
  if (vals.end () == finger)
  {
    return Image2Frames::one;
  }
  return finger->second;
}


SourceImpl::SourceImpl ()
{
  time_last_change_file_ = boost::posix_time::microsec_clock::universal_time ();
  exts_.fill (0);
  // image2frame_style_ = Image2Frames::one;   // debug
}


SourceImpl::~SourceImpl ()
{
  stop_and_free ();
}


auto
SourceImpl::print_images2buf (services::dbufs::video::IVideoBuf::ptr& genimage) -> void
{
  const auto capwidth { U3_CAST_INT32 (source_impl_info_.capture_props_->capi_.width_) };
  const auto capheight { U3_CAST_INT32 (source_impl_info_.capture_props_->capi_.height_) };
  const auto capstride { ::libs::utility::mem::align_value (capwidth * 3, 64, true) };
  const auto size_copy { capheight * capstride };

  std::ranges::for_each (
    loaded_images_,
    [] (auto& val) -> auto {
      val.second.first += 1;
    });

  genimage->buf_alloc (
    ::services::dbufs::video::AllocParams (
      capwidth,
      capheight,
      capstride,
      ::libs::utility::uids::minor::id_val::rgb24));

  ::services::dbufs::video::helpers::replace_buf_params (*genimage, 0, size_copy);

  if (Image2Frames::one == image2frame_style_)
  {
    services::dbufs::video::helpers::fill (genimage.get (), 0);
    off_first_image_ = 0.0F;
  }

  auto         dstbuf { genimage->get_buf () };
  std::int32_t cpwidth { 0 };
  auto         offfirst { U3_CAST_INT32 (off_first_image_) };

  const auto   picter_folder { srcimpinfo_.props_->ext_vals_.at (std::string (consts::param_keys::picter_folder)) };
  const auto   folder { ::libs::utility::files::update_home_folder (picter_folder) };
  auto         loc_image_indx { indx_image_file_ };
  std::int32_t cycle_counter { 0 };

  while (++cycle_counter)
  {
    loc_image_indx = loc_image_indx % enum_files_.files_.size ();

    const auto image_file_name { ::libs::utility::files::make_path (folder, enum_files_.files_[loc_image_indx].name_) };
    if (!is_image_valid (image_file_name))
    {
      ++indx_image_file_;
      break;
    }

    auto curimage { loaded_images_.find (image_file_name) };
    if (loaded_images_.end () == curimage)
    {
      auto resload = load_image2buf (image_file_name);
      if (!resload.data_)
      {
        U3_LOG_DATA_ERROR ("failed load image:{}", image_file_name);
        ++indx_image_file_;
        break;
      }

      const auto insertres = loaded_images_.emplace (
        std::make_pair (image_file_name, std::make_pair (0, std::move (resload))));

      curimage = insertres.first;
    }

    if (loaded_images_.end () == curimage)
    {
      U3_LOG_DATA_ERROR ("failed insert image :{}", image_file_name);
      ++indx_image_file_;
      break;
    }

    curimage->second.first = 0;

    const auto& image_info { curimage->second.second };
    const auto  image_width { image_info.width_ };
    const auto  image_height { image_info.height_ };
    const auto  srcstride { image_width * image_info.bppx_ };
    const auto  srcoff { offfirst * image_info.bppx_ };
    const auto  cpstride { std::min< std::int32_t > (srcstride - srcoff, capstride - cpwidth * 3) };

    if (offfirst >= image_width)
    {
      offfirst -= image_width;
      off_first_image_ -= image_width;
      ++indx_image_file_;
      ++loc_image_indx;
      continue;
    }

    if (image_height != capheight)
    {
      U3_LOG_DATA_ERROR (
        "probably change params, skip loaded images, capwidth:{} image_height:{}",
        capwidth,
        image_height);

      ++indx_image_file_;
      ++loc_image_indx;
      break;
    }

    for (std::int32_t iy = 0; iy < image_height; ++iy)
    {
      auto* srcline { image_info.data_->get () + static_cast< ptrdiff_t > (iy * srcstride) + static_cast< ptrdiff_t > (offfirst * image_info.bppx_) };
      auto* dstline { dstbuf + cpwidth * 3 + static_cast< ptrdiff_t > (iy * capstride) };
      ::libs::utility::checks::throw_if (nullptr == srcline, U3_FORMAT ("get scan file rgb24 image {}", iy));
      ::libs::utility::mem::mem_copy_raw (srcline, dstline, cpstride);
    }

    cpwidth += image_width - offfirst;
    offfirst = 0;

    if (Image2Frames::one == image2frame_style_)
    {
      ++indx_image_file_;
      // U3_XLOG_DEV ("indx_image_file_:{}", indx_image_file_);
      break;
    }
    if (cpwidth >= capwidth)
    {
      break;
    }
    ++loc_image_indx;
  }

  boost::unordered::erase_if (
    loaded_images_,
    [] (const auto& val) -> auto {
      return val.second.first >= consts::max_count_cycle_store_image;
    });
}


auto
SourceImpl::is_image_valid (const std::string& name) -> bool
{
  int width { 0 };
  int height { 0 };
  int bbpx { 0 };

  const auto res { stbi_info (name.c_str (), &width, &height, &bbpx) };
  return 1 == res && width > 0 && height > 0 && bbpx > 0;
}


auto
SourceImpl::load_image2buf (const std::string& name) -> LoadedImage
{
  U3_XLOG_DBG ("SourceImpl::load_image2buf:{}", name);   // контроль частоты загрузки
  using stb_image_type = helpers::ResourceHolder< void, stbi_image_free >;

  const auto   capheight { U3_CAST_INT32 (source_impl_info_.capture_props_->capi_.height_) };
  std::int32_t filewidth { 0 };
  std::int32_t fileheight { 0 };
  std::int32_t bbpx { 0 };

  stb_image_type data (stbi_load (name.c_str (), &filewidth, &fileheight, &bbpx, 3));
  if (!data || fileheight <= 0 || filewidth <= 0 || bbpx != 3)
  {
    U3_LOG_DATA_ERROR ("failed load image fileheight:{} filewidth:{} bbpx:{} name:{}", fileheight, filewidth, bbpx, name);
    return {};
  }

  const auto propwidth { U3_CAST_FLOAT (capheight) / U3_CAST_FLOAT (fileheight) };
  const auto reswidth { fileheight == capheight ? capheight : U3_CAST_INT32 (filewidth * propwidth) };
  const auto resstride { reswidth * 3 };
  const auto ressize { capheight * resstride };

  syn::IBlockMem::ptr buf { srcimpinfo_.links_props_->pdriver2mem_->impl ()->alloc (0) };
  buf->resize (ressize);

  stbir_resize_uint8_srgb (
    ::libs::utility::casts::reinterpret_cast_helper< unsigned char* > (*data),
    filewidth,
    fileheight,
    filewidth * bbpx,
    buf->get (),
    reswidth,
    capheight,
    resstride,
    STBIR_RGB);

  buf->set_size (ressize);
  return { reswidth, capheight, bbpx, std::move (buf) };
}


auto
SourceImpl::refresh_files () -> void
{
  const auto raw_folder { srcimpinfo_.props_->ext_vals_.at (std::string (consts::param_keys::picter_folder)) };
  const auto picters_folder { ::libs::utility::files::update_home_folder (raw_folder) };

  if (picters_folder_ == picters_folder)
  {
    return;
  }

  const std::string loc_mask (
    "?.bmp?.cut?.dds?.exr?.g3?.gif?.hdr?.ico?.iff?.ibm?.j2k?.j2c?.jng?\
          .jp2?.jpg?.jif?.jpeg?.jpe?.koa?.mng?.pbm?.pcd?.pcx?.pgm?.png?.ppm?\
              .psd?.ras?.sgi?.tga?.targa?.tif?.tiff?.wap?.wbmp?.wbm?.xbm?\
                  .xpm?.djvu?");

  loaded_images_.clear ();
  enum_files_.clear ();

  picters_folder_  = picters_folder;
  off_first_image_ = 0.0F;

  syn::DefaultFileMask check_cond (loc_mask);

  U3_LOG_DATA_DEV ("refresh image files:{}", picters_folder);
  ::libs::utility::files::get_files (
    picters_folder,
    enum_files_,
    { .include_fiolders_ = ::libs::utility::files::IncludeSubFolders::disabled,
      .include_files_    = ::libs::utility::files::IncludeFiles::enabled,
      .recursive_        = ::libs::utility::files::Recursives::disabled,
      .sorting_          = ::libs::utility::files::Sorting::last_write_time },
    check_cond);

  if (enum_files_.files_.empty ())
  {
    indx_image_file_ = 0;
  }
  else
  {
    srand (std::chrono::duration_cast< std::chrono::milliseconds > (std::chrono::high_resolution_clock::now ().time_since_epoch ()).count ());
    indx_image_file_ = rand () % enum_files_.files_.size ();

    ::libs::utility::utils::check_bounds_inplace< std::uint64_t > (
      indx_image_file_,
      0llu,
      U3_CAST_UINT64 (enum_files_.files_.size () - 1));
  }

  U3_LOG_DATA_DEV (
    "refresh files picters_folder:{} size:{} indx_image_file:{}",
    picters_folder,
    enum_files_.files_.size (),
    indx_image_file_);
}


auto
SourceImpl::sync_internal () -> void
{
  // loaded_images_.clear ();
  // off_first_image_ = 0.0F;
  refresh_files ();
  image2frame_style_ = image2frame (srcimpinfo_.props_->ext_vals_.at (std::string (consts::param_keys::image2frame)));
}


auto
SourceImpl::stop_and_free () -> void
{
  stop ();
}
}   // namespace dnodes::sources::pict_vgen
