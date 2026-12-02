/**
\file       events-http-register_events_in_archives.cpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/
#include "mmedia/includes/includes-control-defines.hpp"
#include "mmedia/includes/includes.hpp"
#include "../-events-http-includes-int.hpp"
#include "events-http-register_events_in_archives.hpp"

namespace libs::events_http::events
{
void
register_events_in_archives ()
{
  ::libs::iproperties::helpers::make_stub_obj< ::libs::events_http::events::BaseHttpEvent > ();
  ::libs::iproperties::helpers::make_stub_obj< ::libs::events_http::events::WrapperHttpEvent > ();
  ::libs::iproperties::helpers::make_stub_obj< ::libs::events_http::events::MemResourceHttpEvent > ();
}
}   // namespace libs::events_http::events
