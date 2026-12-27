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
  using samples_storage_type = std::array< duration_type, consts::samples_count >;

  ExpandedTime ()          = default;
  virtual ~ExpandedTime () = default;

  auto operator+= (const ExpandedTime&) -> ExpandedTime&;
  auto reset () -> void;

  // EAI-REFACT to private
  duration_type        min_ { count_time_type (0) };   //< минимальное время
  duration_type        max_ { count_time_type (0) };   //< максимальное время
  duration_type        sum_ { count_time_type (0) };   //< сумма всех времен
  std::uint64_t        count_ { 0UL };                 //< общее количество элементов
  std::uint32_t        sample_count_ { 0U };           //< количество элементов в массиве
  samples_storage_type samples_;                       //<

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
