#pragma once
/**
\file       image-dll-resource-holder.hpp
\author     Erashov Anton erashov2026@proton.me
\date       11.05.2022
*/

namespace dnodes::sources::pict_vgen::helpers
{
template< typename TTRes, void (__stdcall* free_func) (TTRes*) >
class ResourceHolder final
{
  public:
  explicit ResourceHolder (TTRes* val = nullptr) :
    val_ (val)
  {
  }

  ~ResourceHolder () noexcept
  {
    release ();
  }

  explicit ResourceHolder (const ResourceHolder& lph)
  {
    *this = lph;
  }

  auto
  operator= (const ResourceHolder& lph) -> ResourceHolder&
  {
    release ();
    std::swap (val_, lph.val_);
    return *this;
  }

  auto
  release () noexcept -> void
  {
    if (nullptr == val_)
    {
      return;
    }

    try
    {
      free_func (val_);
    }
    catch (const std::exception& excpt)
    {
      U3_LOG_DATA_EXCEPT ("what:{}", excpt.what ());
    }
    catch (...)
    {
      U3_LOG_DATA_EXCEPT ("what:...");
    }
    val_ = nullptr;
  }

  auto
  update () -> TTRes*&
  {
    release ();
    return val_;
  }

  auto
  set (TTRes* val) -> void
  {
    release ();
    val_ = val;
  }

  operator bool () const
  {
    return val_ ? true : false;
  }

  auto
  operator* () -> TTRes*
  {
    ::libs::utility::checks::throw_if (nullptr == val_, "operator*");
    return val_;
  }

  private:
  TTRes* val_ { nullptr };
};
}   // namespace dnodes::sources::pict_vgen::helpers
