#pragma once
/**
\file       system-darwin-property.hpp
\author     Erashov Anton erashov2026@proton.me
\date       16.10.2024
*/

#ifdef U3_OS_MACX_DESKTOP
namespace libs::iproperties::vers::system
{
class SystemDarwinProperty final : public ::libs::properties::ISharedProperty
{
  public:
  // ext types
  U3_ADD_POINTERS_TO_SELF (SystemDarwinProperty)

  SystemDarwinProperty ()          = default;
  virtual ~SystemDarwinProperty () = default;

  private:
  auto
  self_test_int () const -> bool override
  {
    return true;
  }

  auto
  cast2top_int () -> void* override
  {
    return this;
  }
};
}   // namespace libs::iproperties::vers::system
#endif
