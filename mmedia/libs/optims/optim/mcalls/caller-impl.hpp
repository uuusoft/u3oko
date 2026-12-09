#pragma once
/**
\file       caller-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
*/

namespace libs::optim::mcalls
{
/// Класс реализует вызов параллельный вызов кода в нескольких потоках
class CallerImpl final : public IMCaller
{
  public:
  //  ext types
  U3_ADD_DELETE_MOVE_COPY (CallerImpl);

  using statistic_work_func_type = std::function< bool (syn::ExpandedTimes& obj) >;

  CallerImpl ();
  virtual ~CallerImpl ();

  // IMCaller
  auto set_count_threads (std::uint16_t) -> void override;
  auto get_count_threads () const -> std::uint16_t override;
  auto mthreads_call (const ::libs::core::graph::NodeId&, const MTFuncInfo&, ::libs::optim::io::MCallInfo&, syn::ExpandedTimes&, const std::uint16_t) -> void override;

  // EAI-REFACT to private
  auto thread_func_impl (const std::uint32_t) -> void;
  auto thread_postfunc_impl (std::uint32_t) -> void;

  private:
  //  internal typess
  using sync_type        = std::mutex;
  using lock_type        = std::scoped_lock< sync_type >;
  using funcs_mcall_type = std::vector< io::mtcall_func >;

  auto stop_and_wait_threads () -> void;
  auto create_threads () -> void;
  auto mthreads_call_int (const MTFuncInfo&, ::libs::optim::io::MCallInfo&, std::uint16_t) -> void;

  static std::atomic< std::uint32_t > impl_counter_;   //<
  mutable sync_type                   mtx_;            //< Синронизирующий примитив для упорядочивания доступа к объекту
  MTFuncSharedInfo                    sinfo_;          //< Разделяемая информция между всеми потоками
  std::uint16_t                       max_threads_;    //< Максимальное количество потоков, которое можно будет использовать
  std::vector< std::thread >          threads_;        //< Рабочие потоки
  std::vector< io::MCallInfo >        calls_;          //< Не разделяемая информация вызова для каждого потока
  std::vector< std::uint32_t >        src_heights_;    //< Высоты всех источников всех потоков, т.к. для каждого потока возможно уникальное деление по высоте
  funcs_mcall_type                    thread_funcs_;   //< Рабочие функции потоков, т.е. фактически алгоритмы обработоки данных
};

// U3-REFACT
/// Функция эвристика, возвращает количество рабочих потоков на основе количества ядер процессора
auto get_count_work_threads_by_count_cpu (unsigned long) -> unsigned long;
}   // namespace libs::optim::mcalls
