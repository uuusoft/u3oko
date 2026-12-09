#pragma once
/**
\file       expanded-times.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2017
*/

namespace libs::utility::statistic::helpers::functors
{
//  forward
class AddOpTime;
}   // namespace libs::utility::statistic::helpers::functors

namespace libs::utility::statistic
{
/// Тип для сбора статистики затраченного времени
class ExpandedTimes final
{
  private:
  friend class libs::utility::statistic::helpers::functors::AddOpTime;

  public:
  //  ext types
  using key_storage_type = std::string;
  using storage_type     = boost::unordered_flat_map< key_storage_type, ExpandedTime, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;
  using storages_type    = boost::unordered_flat_map< key_storage_type, storage_type, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;

  U3_ADD_DELETE_MOVE_COPY (ExpandedTimes)

  ExpandedTimes () = default;
  ~ExpandedTimes ();

  /// Основная рабочая функция со статистикой
  auto visit_with (const std::function< auto(const storages_type& vals)->void >&) -> void;

  /// Функция сброса накопленой информации
  /// Например, для нового цикла измерений
  auto clear () -> bool;

  private:
  //  internal typess
  using ops_storage_type      = std::list< std::pair< std::string, std::string > >;
  using time_ops_storage_type = std::list< ::libs::utility::statistic::time_type >;

  /// Функция начала подсчета времени работы
  auto begin (const key_storage_type&, const key_storage_type&) -> void;
  /// Функция завершения подсчета времени работы
  auto end () -> bool;
  /// Функция завершения с отменой текущего результата измерения времени работы
  auto end_skip () -> void;
  ///
  auto find_time (const key_storage_type&) -> ExpandedTimes::storages_type::iterator;

  storages_type         vals_;    //< cеансы по текстовым ключам
  ops_storage_type      ops_;     //< cписок выполняемых операций, т.к операции могут быть вложенными
  time_ops_storage_type times_;   //< cписок времен выполняемых операций
};

auto merge (const ExpandedTimes::storage_type&, ExpandedTimes::storage_type&) -> void;
auto merges (const ExpandedTimes::storages_type&, ExpandedTimes::storages_type&) -> void;
}   // namespace libs::utility::statistic
