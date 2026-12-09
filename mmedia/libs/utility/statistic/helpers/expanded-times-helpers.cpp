/**
\file       expanded-times-helpers.cpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/
#include "../../-utility-lib-includes-int.hpp"
#include "mmedia/libs/ilink/-libs-ilink-const-vals.hpp"
#include "mmedia/libs/events/-libs-events-includes.hpp"
#include "mmedia/libs/link/-libs-link-includes.hpp"
#include "expanded-times-helpers.hpp"

namespace libs::utility::statistic::helpers::functors
{
AddOpTime::AddOpTime (
  ExpandedTimes&                  parent,
  ExpandedTimes::key_storage_type set_id,
  ExpandedTimes::key_storage_type element_id) :

  parent_ (parent),
  skip_ (false),
  set_id_ (std::move (set_id)),
  element_id_ (std::move (element_id))
{
  parent_.begin (set_id_, element_id_);
}


AddOpTime::~AddOpTime ()
{
  if (skip_)
  {
    parent_.end_skip ();
  }
  else
  {
    parent_.end ();
  }
}


auto
AddOpTime::mark_as_skip () -> void
{
  skip_ = true;
}


auto
dump (ExpandedTimes& parent, ::libs::link::ILink::ptr& logger) -> void
{
#ifdef U3_DISABLE_AS_0_FOR_CLANG_TIDY
  ExpandedTimes::infos_type infos;
  parent.get (infos);
  for (const std::string& info : infos)
  {
    U ~3_MSG2LOGGER(logger, info, "statxx", ::libs::events_base::props::modules::log::LogLevels::info);
  }
#endif
}
}   // namespace libs::utility::statistic::helpers::functors
