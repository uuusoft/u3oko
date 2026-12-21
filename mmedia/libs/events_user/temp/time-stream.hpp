#if 0
#  pragma once
/**
\file       time-stream.hpp
\author     Erashov Anton erashov2026@proton.me
\date       24.07.2018
*/

#  if (U3_ENABLED_BOOST_SERIALIZTION)
namespace boost::archive
{
template< class Archive, typename clock >
void
load (Archive& arh, std::chrono::time_point< clock >& tpc, unsigned)
{
  std::chrono::milliseconds::rep millis;

  arh& BOOST_SERIALIZATION_NVP (millis);
  tpc = std::chrono::time_point< clock > (std::chrono::milliseconds (millis));
}


template< class Archive, typename clock >
void
save (Archive& arh, std::chrono::time_point< clock > const& tpc, unsigned)
{
  std::chrono::milliseconds::rep millis = std::chrono::duration_cast< std::chrono::milliseconds > (tpc.time_since_epoch ()).count ();

  arh& BOOST_SERIALIZATION_NVP (millis);
}


template< class Archive, typename clock >
inline void
serialize (Archive& arh, std::chrono::time_point< clock >& tpc, unsigned version)
{
  boost::serialization::split_free (arh, tpc, version);
}
}   // namespace boost::archive
#  endif

namespace libs::events_user
{
class TimeStream final
{
  public:
  //  ext types
  using time_point_type = std::chrono::system_clock::time_point;

  TimeStream ();
  virtual ~TimeStream () = default;

  auto get_time () const -> const time_point_type&;
  auto                   set_time (const time_point_type& ) -> void;
  auto     get_type () const -> const StreamTimes&;
  auto                   set_type (const StreamTimes& type) -> void;

  private:
  time_point_type time_;   //<
  StreamTimes     type_;   //<

  friend class boost::serialization::access;

  template< class Archive >
auto to_serialize (Archive& arh, const std::uint32_t /* file_version */) -> void;
};   // namespace events_user

bool operator< (const TimeStream& left, const TimeStream& right);

auto to_string (const TimeStream& )-> std::string;
auto        tag_invoke (::boost::json::value_from_tag, ::boost::json::value& , const TimeStream& )-> void;
TimeStream  tag_invoke (::boost::json::value_to_tag< TimeStream >, const ::boost::json::value& );
}   // namespace libs::events_user

U3_BOOST_CLASS_EXPORT_KEY (::libs::events_user::TimeStream);
#endif
