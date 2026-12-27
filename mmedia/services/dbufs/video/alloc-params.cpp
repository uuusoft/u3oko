/**
\file       alloc-params.cpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "../-dbufs-includes-int.hpp"
#include "alloc-params.hpp"

namespace services::dbufs::video
{
AllocParams::AllocParams (
  const dim_type&    width,
  const dim_type&    height,
  const dim_type&    stride,
  const syn::id_val& minor,
  const DimChecks&   check_dims,
  const Subs&        subsample) :
  minor_ (minor),
  check_dims_ (check_dims),
  subsample_ (subsample)
{
  geom_dims_[Dims::width]  = width;
  geom_dims_[Dims::height] = height;
  geom_dims_[Dims::stride] = stride;
}


AllocParams::AllocParams (
  const DimVars&     geom_dims,
  const syn::id_val& minor,
  const DimChecks&   check_dims,
  const Subs&        subsample) :

  geom_dims_ (geom_dims),
  minor_ (minor),
  check_dims_ (check_dims),
  subsample_ (subsample)
{
}


AllocParams::AllocParams (
  const dim_type&    width,
  const dim_type&    height,
  const syn::id_val& minor,
  const dim_type&    size) :
  minor_ (minor),
  force_size_ (size),
  check_dims_ (DimChecks::disable)
{
  ::libs::utility::checks::throw_if (size <= 0);
  geom_dims_[Dims::width]  = width;
  geom_dims_[Dims::height] = height;
  geom_dims_[Dims::stride] = width;   // Это верное присваивание, т.к. коструктор используется для конструрования буфера для сжатых данных, stride не имеет смысла
}


AllocParams::AllocParams (const dim_type& size) :
  force_size_ (size),
  minor_ (::libs::utility::uids::minor::id_val::unknown),
  check_dims_ (DimChecks::disable)
{
  ::libs::utility::checks::throw_if (size <= 0);
}


auto
AllocParams::check_alloc_info () const -> bool
{
  if (syn::id_val::unknown == minor_)
  {
    U3_XLOG_WARN ("empty minor format");
    return false;
  }

  const auto count_bytes { force_size_ ? 0 : ::libs::utility::uids::get_count_bytes_format (minor_) };
  const auto stride { force_size_ ? geom_dims_[Dims::stride] : geom_dims_[Dims::width] * count_bytes };

  return geom_dims_[Dims::width] > 0 &&
         geom_dims_[Dims::height] > 0 &&
         geom_dims_[Dims::stride] >= stride;
}


auto
AllocParams::reset () -> void
{
  minor_ = syn::id_val::unknown;
  geom_dims_.reset ();
  flags_.fill (false);

  check_dims_ = services::dbufs::video::DimChecks::enable;
  force_size_ = 0;
  subsample_  = Subs::sub_444;
}


auto
AllocParams::swap (AllocParams& src) -> void
{
  if (this == &src)
  {
    U3_XLOG_WARN ("selfswap AllocParams");
    return;
  }

  std::swap (geom_dims_, src.geom_dims_);
  std::swap (minor_, src.minor_);
  std::swap (force_size_, src.force_size_);
  std::swap (check_dims_, src.check_dims_);
  std::swap (flags_, src.flags_);
  std::swap (subsample_, src.subsample_);
}
}   // namespace services::dbufs::video
