/**
\file       expanded-times.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/
#include "../-utility-lib-includes-int.hpp"
#include "expanded-times.hpp"

namespace libs::utility::statistic
{
ExpandedTimes::~ExpandedTimes ()
{
  clear ();
}


auto
ExpandedTimes::find_time (const key_storage_type& id_set) -> ExpandedTimes::storages_type::iterator
{
  auto fng = vals_.find (id_set);
  if (vals_.end () == fng)
  {
    auto res { vals_.insert (storages_type::value_type (id_set, storage_type ())) };
    fng = res.first;
  }
  return fng;
}


auto
ExpandedTimes::begin (
  const key_storage_type& id_set,
  const key_storage_type& id_element) -> void
{
  time_type ticks { get_current_time () };
  auto      fng { find_time (id_set) };
  auto&     elements { fng->second };
  auto      find_element { elements.find (id_element) };

  if (elements.end () == find_element)
  {
    auto res { elements.insert (storage_type::value_type (id_element, ExpandedTime ())) };
    find_element = res.first;
  }

  ops_.emplace_back (id_set, id_element);
  times_.push_back (ticks);
}


auto
ExpandedTimes::end () -> bool
{
  time_type ticks { get_current_time () };
  if (ops_.empty () || times_.empty () || ops_.size () != times_.size ())
  {
    ::libs::utility::checks::mark ("failed");
    return false;
  }

  const auto      name { ops_.back () };
  const time_type time { times_.back () };

  ops_.pop_back ();
  times_.pop_back ();

  auto fng { find_time (name.first) };
  if (vals_.end () == fng)
  {
    ::libs::utility::checks::mark ("failed");
    return false;
  }

  auto& elements { fng->second };
  auto  find_element { elements.find (name.second) };
  if (elements.end () == find_element)
  {
    ::libs::utility::checks::mark ("failed");
    return false;
  }

  const duration_type diff { ticks - time };

  find_element->second.max_ = std::max< duration_type > (diff, find_element->second.max_);
  find_element->second.min_ = ::libs::utility::statistic::count_time_type (0) == find_element->second.min_ ? diff : std::min< duration_type > (diff, find_element->second.min_);
  find_element->second.sum_ += diff;

  ++find_element->second.count_;
  return true;
}


auto
ExpandedTimes::end_skip () -> void
{
  if (ops_.empty () || times_.empty () || ops_.size () != times_.size ())
  {
    ::libs::utility::checks::throw_exception ("failed");
  }

  ops_.pop_back ();
  times_.pop_back ();
}


auto
ExpandedTimes::visit_with (const std::function< auto(const storages_type& vals)->void >& funct) -> void
{
  funct (vals_);
}


auto
ExpandedTimes::clear () -> bool
{
  bool res { true };
  if (!ops_.empty ())
  {
    ::libs::utility::checks::mark ("failed");
    res = false;
  }
  if (!times_.empty ())
  {
    ::libs::utility::checks::mark ("failed");
    res = false;
  }
  vals_.clear ();
  return res;
}


auto
merge (
  const ExpandedTimes::storage_type& source,
  ExpandedTimes::storage_type&       dest) -> void
{
  for (const auto& val : source)
  {
    dest[val.first] += val.second;
  }
}


auto
merges (
  const ExpandedTimes::storages_type& source,
  ExpandedTimes::storages_type&       dest) -> void
{
  for (const auto& val : source)
  {
    merge (val.second, dest[val.first]);
  }
}
}   // namespace libs::utility::statistic
