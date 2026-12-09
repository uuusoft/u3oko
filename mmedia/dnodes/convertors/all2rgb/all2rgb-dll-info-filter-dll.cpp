/**
\file       all2rgb-dll-info-filter-dll.cpp
\author     Erashov Anton erashov2026@proton.me
\date       20.05.2017
*/
#include "-all2rgb-dll-includes-int.hpp"
#include "all2rgb-dll-info-filter-dll.hpp"
#include "all2rgb-dll-filter-dll.hpp"

namespace dnodes::convertors::all2rgb
{
InfoFilter::InfoFilter ()
{
  init ();
}


auto
InfoFilter::init () -> void
{
  rprops_ = ::libs::iproperties::helpers::create_event_in_list< syn::VideoConvertProp > (ef_props_);

  str2props_[ef_props_.front ()->get_mid ()] = rprops_;
}
}   // namespace dnodes::convertors::all2rgb
