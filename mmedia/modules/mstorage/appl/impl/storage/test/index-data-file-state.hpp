#pragma once
/**
\file       index-data-file-state.hpp
\author     Erashov Anton erashov2026@proton.me
\date       05.09.2018
*/

namespace modules::mstorage::appl::impl::storage::test
{
struct IndexDataFileState final {
  //  ext types
  using fragment_element_type  = std::pair< consts::consts_val_type, consts::consts_val_type >;   //< offset, size
  using fragments_element_type = std::vector< fragment_element_type >;

  static const consts::consts_val_type invalid_indx = 0xFFFFFFFFFFFFFFFFull;

  IndexDataFileState ()  = default;
  ~IndexDataFileState () = default;

  auto
  reset () -> void
  {
    indx_data_file_  = invalid_indx;
    count_fragments_ = 0;
    off_fragments_.clear ();
    off_fragments_.reserve (consts::max_count_fragments_session_data_file);
    ::libs::utility::checks::throw_if (is_valid ());
  }

  auto
  is_valid () const -> bool
  {
    if (invalid_indx == indx_data_file_)
    {
      return false;
    }

    ::libs::utility::checks::throw_if (
      indx_data_file_ > consts::max_count_session_data_files,
      U3_FORMAT (":{}", indx_data_file_));

    ::libs::utility::checks::throw_if (
      count_fragments_ > consts::max_count_fragments_session_data_file,
      U3_FORMAT (":{}", count_fragments_));

    ::libs::utility::checks::throw_if (
      count_fragments_ > off_fragments_.size (),
      U3_FORMAT (":{}", count_fragments_));
    return true;
  }

  consts::consts_val_type indx_data_file_ { invalid_indx };   //< [0..max_count_session_data_files)
  consts::consts_val_type count_fragments_ { 0 };             //< [0..max_count_fragments_session_data_file)
  fragments_element_type  off_fragments_;                     //<

  private:
  friend class boost::serialization::access;

#if (U3_ENABLED_BOOST_SERIALIZTION)
  template< class Archive >
  void
  serialize (Archive& arh, const std::uint32_t /* file_version */)
  {
    arh& BOOST_SERIALIZATION_NVP (indx_data_file_);
    arh& BOOST_SERIALIZATION_NVP (count_fragments_);
    arh& BOOST_SERIALIZATION_NVP (off_fragments_);
  }
#endif
};
}   // namespace modules::mstorage::appl::impl::storage::test
