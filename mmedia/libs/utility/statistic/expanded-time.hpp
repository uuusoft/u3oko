#pragma once
/**
\file       expanded-time.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace libs::utility::statistic
{
/// Структура одного элемента статистики
class ExpandedTime final
{
  public:
  ExpandedTime ()          = default;
  virtual ~ExpandedTime () = default;

  duration_type min_ { count_time_type (0) };   //< минимальное время
  duration_type max_ { count_time_type (0) };   //< максимальное время
  duration_type sum_ { count_time_type (0) };   //< сумма всех времен
  std::uint64_t count_ { 0 };                   //< количество элементов

  auto operator+= (const ExpandedTime&) -> ExpandedTime&;

  private:
  friend class boost::serialization::access;

  template< class Archive >
  auto serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};

auto tag_invoke (::boost::json::value_from_tag, ::boost::json::value&, const ExpandedTime&) -> void;
auto tag_invoke (::boost::json::value_to_tag< ExpandedTime >, const ::boost::json::value&) -> ExpandedTime;

auto get_current_time () -> time_type;
}   // namespace libs::utility::statistic

U3_BOOST_CLASS_EXPORT_KEY (::libs::utility::statistic::ExpandedTime);
