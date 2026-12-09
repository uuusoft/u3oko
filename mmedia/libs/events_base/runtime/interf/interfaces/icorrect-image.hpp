#pragma once
/**
\file       icorrect-image.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace libs::events_base::runtime::interf::interfaces
{
class ICorrectImage : public IBaseRuntimeInterf
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (ICorrectImage)

  virtual ~ICorrectImage () = default;

  auto
  change_state (bool enable) -> void
  {
    change_state_int (enable);
  }

  auto
  update_correction_property (const syn::VideoCorrectProp::raw_ptr info) -> void
  {
    update_correction_property_int (info);
  }

  auto
  process (
    syn::TransformInfo*     info,
    const syn::NodeId&      id_node,
    syn::IVideoBuf::raw_ptr h16_buf,
    syn::IVideoBuf::raw_ptr s16_buf,
    syn::IVideoBuf::raw_ptr l16_buf) -> bool
  {
    transinfo_     = info;
    id_node_graph_ = &id_node;

    const auto res { process_int (h16_buf, s16_buf, l16_buf) };
    transinfo_     = nullptr;
    id_node_graph_ = nullptr;
    return res;
  }

  protected:
  ICorrectImage () = default;

  syn::TransformInfo* transinfo_ { nullptr };       //< Указатель на текущий параметр при вызове функции transform
  const syn::NodeId*  id_node_graph_ { nullptr };   //<

  private:
  //  ICorrectImage interface
  virtual auto change_state_int (bool enable) -> void                                                          = 0;
  virtual auto update_correction_property_int (const syn::VideoCorrectProp::raw_ptr info) -> void              = 0;
  virtual auto process_int (syn::IVideoBuf::raw_ptr, syn::IVideoBuf::raw_ptr, syn::IVideoBuf::raw_ptr) -> bool = 0;
};
}   // namespace libs::events_base::runtime::interf::interfaces
