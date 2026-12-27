#pragma once
/**
\file       -expanded-times-syn.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::utility::statistic
{
using time_type       = boost::posix_time::ptime;
using clock_type      = boost::posix_time::microsec_clock;
using duration_type   = clock_type::time_duration_type;
using count_time_type = boost::posix_time::microseconds;
}   // namespace libs::utility::statistic
