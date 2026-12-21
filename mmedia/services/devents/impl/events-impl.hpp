#pragma once
/**
\file       events-impl.hpp
\author     Erashov Anton erashov2026@proton.me
\date       21.07.2017
*/

namespace services::devents::impl
{
/// Реализация управлением событиями в системе
class EventsImpl final : public ::libs::events::io::IEvents
{
  public:
  //  ext types
  using event_id_type = std::string;

  template< typename TTVal >
  using strings_unordered_map = boost::unordered_flat_map< event_id_type, TTVal, ::libs::utility::utils::UnifiedStringHash, std::equal_to<> >;

  using create_event_func_type    = std::function< syn::IEvent::ptr () >;
  using cast_event_func_type      = std::function< const void*(syn::IEvent::craw_ptr) >;
  using event_id2create_func_type = strings_unordered_map< create_event_func_type >;
  using event_id2cast_func_type   = strings_unordered_map< cast_event_func_type >;
  using event_id2counters_type    = strings_unordered_map< std::pair< std::uint64_t, std::uint64_t > >;
  using sync_type                 = std::mutex;
  using lock_type                 = std::scoped_lock< sync_type >;

  EventsImpl ();
  ~EventsImpl () override;

  //  IEvents overrides
  auto get (const hid_type&) -> syn::IEvent::ptr override;
  auto clone (const syn::IEvent::craw_ptr, const ::libs::events::Deeps&) -> syn::IEvent::ptr override;
  auto dcast (syn::IEvent::craw_ptr, const hid_type&) -> const void* override;

#if (U3_ENABLED_BOOST_SERIALIZTION)
  auto event2xml (syn::IEvent::ptr&, std::string&) -> bool override;
  auto xml2event (const std::string&, syn::IEvent::ptr&) -> bool override;
  auto event2bin (syn::IEvent::ptr&, std::ostream&) -> bool override;
  auto bin2event (std::istream&, syn::IEvent::ptr&) -> bool override;
#endif

  private:
  auto make_event_funcs () -> void;
  auto dbg_state_dump () -> void;

  template< typename TTEvent >
  auto
  add_event_generator () -> void
  {
    gen_func_events_[TTEvent::gen_get_mid ()] = [] () {
      return std::make_shared< TTEvent > ();
    };
  }

  template< typename TTEvent >
  auto
  add_event_cast () -> void
  {
    cast_func_events_[event_id_type { TTEvent::gen_get_mid () }] =
      [] (syn::IEvent::craw_ptr src) -> const void* {
      return dynamic_cast< typename TTEvent::craw_ptr > (src);
    };
  }

  template< typename TTEvent >
  auto
  add_event () -> void
  {
    add_event_generator< TTEvent > ();
    add_event_cast< TTEvent > ();
  }

  sync_type                 mtx_;                             //<
  event_id2create_func_type gen_func_events_;                 //< функции для создания событий по их идентификаторам
  event_id2cast_func_type   cast_func_events_;                //< функции кастования событий
  event_id2counters_type    counters_gen_events_;             //< debug create/clone events
  bool                      enabled_event_trace_ { false };   //< debug
};
}   // namespace services::devents::impl
