/**
\file       ilinks-property.cpp
\author     Erashov Anton erashov2026@proton.me
\date       02.03.2022
*/
// REFACTOR include
#include "../../-libs-properties-includes-int.hpp"
#include "../../../events/-libs-events-includes.hpp"
#include "../../../link/-libs-link-includes.hpp"

#include "../../ishared-property.hpp"
#include "links-application.hpp"
#include "ilinks-property.hpp"

namespace libs::properties::vers::links
{
ILinksProperty::ILinksProperty (const links_type& links)
{
  links_.copy_links (links, true);
}


auto
ILinksProperty::get_links_lockfree () const -> const ILinksProperty::links_type&
{
  return links_;
}


auto
ILinksProperty::update_links_lockfree () -> ILinksProperty::links_type&
{
  return links_;
}


auto
ILinksProperty::self_test_int () const -> bool
{
  ::libs::utility::checks::throw_if (false == links_.self_test ());
  return links_.self_test () ? true : false;
}


auto
ILinksProperty::cast2top_int () -> void*
{
  return this;
}
}   // namespace libs::properties::vers::links
