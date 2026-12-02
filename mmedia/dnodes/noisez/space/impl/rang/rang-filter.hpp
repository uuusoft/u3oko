#pragma once
/**
\file       rang-filter.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::noisez::space::impl::rang
{
/// Ранговая фильтрация в пространственной области
/// Стандартное решение
class RangFilter final : public IFilterImpl
{
  public:
  //  ext types
  U3_ADD_POINTERS_TO_SELF (RangFilter)

  using algs_storage_type = boost::unordered_flat_map< syn::Sortings, std::vector< IAlgImpl::ptr > >;

  RangFilter ();
  virtual ~RangFilter () = default;

  private:
  // IFilterImpl overrides
  virtual auto transform_int (const ::libs::core::graph::NodeID&, space::syn::TransformInfo&, InfoFilter&, ::libs::bufs::Bufs*) -> void override;
  virtual auto load_int () -> void override;

  /// Функция выбора наиболее подходящего алгоритма сортировки Учитывается длина сортируемой последовательности и ранг числа
  /// \return реализация
  auto make_rang_impl (InfoFilter&, syn::MedianSpaceFilterProp::raw_ptr) -> IAlgImpl::ptr;

  syn::IMCaller::ptr      pthreads_;                    //< Пул рабочих потоков
  syn::hioptim::func_type store_call_;                  //< Поле для многопоточного вызова
  syn::hioptim            ext_call_ { &store_call_ };   //< Поле для многопоточного вызова
  syn::IVideoBuf::ptr     temp_src_buf_;                //< Временный буфер, для хранения буфера-источника
  algs_storage_type       algs_;                        //< Массив реализации для каждого рабочего потока
};
}   // namespace dnodes::noisez::space::impl::rang
