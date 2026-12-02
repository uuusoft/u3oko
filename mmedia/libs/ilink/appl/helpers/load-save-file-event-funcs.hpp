#pragma once
/**
\file       load-save-file-event-funcs.hpp
\date       04.06.2022
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::ilink::appl::helpers
{
auto save_event_to_bin_file (const std::string&, ::libs::events::IEvent::ptr&) -> void;
auto save_event_to_json_file (const std::string&, ::libs::events::IEvent::ptr&) -> void;
auto load_event_from_bin_file (const std::string&, ::libs::events::IEvent::ptr&) -> void;
auto load_event_from_json_file (const std::string&, ::libs::events::IEvent::ptr&) -> void;
}   // namespace libs::ilink::appl::helpers
