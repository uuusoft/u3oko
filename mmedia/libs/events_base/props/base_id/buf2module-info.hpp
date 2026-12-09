#pragma once
/**
\file       buf2module-info.hpp
\author     Erashov Anton erashov2026@proton.me
\date       14.09.2018
*/

namespace libs::events_base::props::base_id::syn
{
using off_buf_type            = ::utils::dbufs::video::consts::offs::off_buf_type;
using persistent_off_buf_type = ::utils::dbufs::video::consts::offs::persistent_off_buf_type;
}   // namespace libs::events_base::props::base_id::syn

namespace libs::events_base::props::base_id
{
using persisent_id_link_type = ::libs::ilink::consts::persisent_id_link_type;
using source_name_type       = std::string;

struct Buff2ModuleInfo final {
  // ext types
  U3_ADD_POINTERS_TO_SELF (Buff2ModuleInfo)

  explicit Buff2ModuleInfo (
    float                  = 0.0F,
    syn::off_buf_type      = ::utils::dbufs::video::consts::offs::invalid,
    persisent_id_link_type = "");

  virtual ~Buff2ModuleInfo () = default;

  float                        fps_ { 0.0F };     //<
  syn::persistent_off_buf_type indx_buf_;         //<
  persisent_id_link_type       dest_module_id_;   //<

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto            tag_invoke (::boost::json::value_from_tag, ::boost::json::value& jvs, const Buff2ModuleInfo& src) -> void;
Buff2ModuleInfo tag_invoke (::boost::json::value_to_tag< Buff2ModuleInfo >, const ::boost::json::value& jvs);
}   // namespace libs::events_base::props::base_id

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_base::props::base_id::Buff2ModuleInfo);
