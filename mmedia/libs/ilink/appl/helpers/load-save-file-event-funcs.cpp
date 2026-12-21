/**
\file       load-save-file-event-funcs.cpp
\date       04.06.2022
\author     Erashov Anton erashov2026@proton.me
*/
// #define U3_DBG_LOG_LEVEL_ENABLE
#include "../../-libs-ilink-includes-int.hpp"
#include "../-libs-ilink-appl-includes-int.hpp"
#include "load-save-file-event-funcs.hpp"

namespace libs::ilink::appl::helpers
{
#if (U3_ENABLED_BOOST_SERIALIZTION)
auto
save_event_to_bin_file (
  const std::string&           path2folder,
  ::libs::events::IEvent::ptr& smsg) -> void
{
  const auto id_event { smsg->get_mid () };
  const auto event_file { ::libs::utility::files::make_path (path2folder, ::libs::utility::files::prepare_for_file_name (id_event)) };

  std::ofstream ofs (event_file, std::ios_base::binary);
  ::libs::iproperties::helpers::event2bin (smsg, ofs);
}


auto
load_event_from_bin_file (
  const std::string&           path2folder,
  ::libs::events::IEvent::ptr& dmsg) -> void
{
  const auto    id_event { dmsg->get_mid () };
  const auto    path2file { ::libs::utility::files::make_path (path2folder, ::libs::utility::files::prepare_for_file_name (id_event)) };
  std::ifstream ifs (path2file, std::ios_base::binary);

  if (ifs.is_open ())
  {
    ::libs::events::IEvent::ptr msg;
    ::libs::iproperties::helpers::bin2event (ifs, msg);
    ::libs::utility::checks::throw_if (false == (bool) msg, U3_FORMAT ("empty loaded msg {}", path2folder));
    dmsg->copy (msg.get ());
  }
}
#endif

auto
save_event_to_json_file (
  const std::string&           path2folder,
  ::libs::events::IEvent::ptr& smsg) -> void
{
  const auto id_event { smsg->get_mid () };
  const auto event_file { ::libs::utility::files::make_path (path2folder, ::libs::utility::files::prepare_for_file_name (id_event)) };

  std::ofstream ofs (event_file, std::ios_base::binary);
  ofs << smsg->save_json ();
}


auto
load_event_from_json_file (
  const std::string&           path2folder,
  ::libs::events::IEvent::ptr& dmsg) -> void
{
  const auto    id_event { dmsg->get_mid () };
  const auto    path2file { ::libs::utility::files::make_path (path2folder, ::libs::utility::files::prepare_for_file_name (id_event)) };
  std::ifstream ifs (path2file, std::ios_base::binary);

  if (ifs.is_open ())
  {
    std::string temp_json;
    ifs >> temp_json;
    dmsg->load_json (temp_json);
  }
}
}   // namespace libs::ilink::appl::helpers
