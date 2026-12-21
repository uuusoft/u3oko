#pragma once
/**
\file       ivideo-buf.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.05.2018
*/

namespace services::dbufs::video
{
/// Уточненние интерфейса для управления буфером с видео данными
class IVideoBuf : public IMemBuf
{
  public:
  //  ext types
  using dim_type = AllocParams::dim_type;

  U3_ADD_POINTERS_TO_SELF (IVideoBuf)

  /// Тип функции проверки буфера
  /// Сама функция задается пользователем и в общем случае не определена
  /// \param[in]  x    позиция пикселя по горизонтали
  /// \param[in]  y    позиция пикселя по вертикали
  /// \param[in]  val  значение пикселя
  using check_func_type = std::function< bool (dim_type, dim_type, std::int16_t) >;

  /// Открытый деструктор базового класса, т.е пользователь может удалять такие объекты полиморфно
  virtual ~IVideoBuf () = default;

  /// Функция установки формата пикселя в буфере
  /// \param[in]  idv формат пикселей
  auto
  set_format (const libs::utility::uids::minor::id_val& idv) -> void
  {
    std::scoped_lock lock (threadsan_mtx_);
    set_format_int (idv);
  }

  /// Функция получения  формата пикселя в буфере
  /// \return   формат пикселей
  auto
  get_format () const -> libs::utility::uids::minor::id_val
  {
    std::scoped_lock lock (threadsan_mtx_);
    return get_format_int ();
  }

  /// Функция установки значения переменной геометрии кадра
  /// \param[in]  type тип переменной
  /// \param[in]  val  значение переменной
  auto
  set_dim_var (const Dims& type, dim_type val) -> void
  {
    std::scoped_lock lock (threadsan_mtx_);
    set_dim_var_int (type, val);
  }

  /// Функция получения значения переменной геометрии кадра
  /// \param[in]  type тип переменной
  /// \return     значение переменной
  auto
  get_dim_var (const Dims& type) const -> dim_type
  {
    std::scoped_lock lock (threadsan_mtx_);
    return get_dim_var_int (type);
  }

  /// Функция получения значений всех переменных геометрии кадра
  /// \return     значение переменной
  auto
  get_dim_vars () const -> const ::services::dbufs::video::DimVars&
  {
    std::scoped_lock lock (threadsan_mtx_);
    return get_dim_vars_int ();
  }

  /// Функция установки значения признака к кадру в целом
  /// \param[in]  type тип признака
  /// \param[in]  val  значение признака
  auto
  set_flag (const BufFlags& type, bool val) -> void
  {
    std::scoped_lock lock (threadsan_mtx_);
    set_flag_int (type, val);
  }

  /// Функция получения значения признака к кадру в целом
  /// \param[in]  type тип признака
  /// \return     значение признака
  auto
  get_flag (const BufFlags& type) const -> bool
  {
    std::scoped_lock lock (threadsan_mtx_);
    return get_flag_int (type);
  }

  /// Функция выделения памяти под буфер
  /// \param[in]  info параметры выделения памяти
  auto
  buf_alloc (const AllocParams& info) -> void
  {
    std::scoped_lock lock (threadsan_mtx_);
    buf_alloc_int (info);
  }

  /// Функция сброса буфера в значение по умолчанию
  auto
  flush () -> void
  {
    std::scoped_lock lock (threadsan_mtx_);
    flush_int ();
  }

  /// Функция тестирования буфера с помощью специализированной функции
  /// \param[in]  _obj  функция тестирования
  /// \return     true, при успехе, иначе false
  auto
  check (const check_func_type& _obj) const -> bool
  {
    std::scoped_lock lock (threadsan_mtx_);
    return check_int (_obj);
  }

  protected:
  /// Защищенный конструктор базового класса, т.е. объекты этого типа не могут существовать и тип предназначен для наследования
  IVideoBuf () = default;

  private:
  // int types
#ifdef U3_FORCE_SYNC_FOR_THREAD_SANITIZER
  using sync_type = std::mutex;
#else
  using sync_type = ::libs::utility::thread::EmptyMutex;
#endif

  //  IVideoBuf interface
  virtual auto set_format_int (const ::libs::utility::uids::minor::id_val&) -> void = 0;
  virtual auto get_format_int () const -> libs::utility::uids::minor::id_val        = 0;
  virtual auto set_dim_var_int (const Dims&, dim_type) -> void                      = 0;
  virtual auto get_dim_var_int (const Dims&) const -> dim_type                      = 0;
  virtual auto get_dim_vars_int () const -> const DimVars&                          = 0;
  virtual auto set_flag_int (const BufFlags&, bool) -> void                         = 0;
  virtual auto get_flag_int (const BufFlags&) const -> bool                         = 0;
  virtual auto buf_alloc_int (const AllocParams&) -> void                           = 0;
  virtual auto flush_int () -> void                                                 = 0;
  virtual auto check_int (const check_func_type&) const -> bool                     = 0;

  mutable sync_type threadsan_mtx_;   //< чтобы успокоить thread sanitizer, т.к. объекты этого типа могут использоваться повторно то и в разных потоках но с разделением по времени Оно этого не понимает
};
}   // namespace services::dbufs::video
