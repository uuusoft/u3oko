#pragma once
/**
\file       -events-modules-log-const-vals.hpp
\date       14.09.2018
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::events_base::props::modules::log::consts
{
inline constexpr std::string_view max_cache_events { "max-cache-events" };
inline constexpr std::string_view ms_max_period_flush_events { "ms-max-period-flush-events" };
inline constexpr std::string_view max_size_one_log_file_byte { "max-size-one-log-file-byte" };
inline constexpr std::string_view enable_store_call_place { "enable-store-call-place" };
inline constexpr std::string_view enable_log_events { "enable-log-events" };
inline constexpr std::string_view log_level { "log-level" };
inline constexpr std::string_view enable_suppress_duplicate_msg { "enable-suppress-duplicate-msg" };
inline constexpr std::string_view no_val { "\0" };
}   // namespace libs::events_base::props::modules::log::consts
