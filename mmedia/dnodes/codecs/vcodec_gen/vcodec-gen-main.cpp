/**
\file       vcodec-gen-main.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/
#include "-vcodec-gen-includes-int.hpp"
#include "vcodec-gen-info-filter-dll.hpp"
#include "vcodec-gen-filter-dll.hpp"

extern "C" BOOST_SYMBOL_EXPORT auto
create_impl_vdd_vcodec_gen () -> ::libs::icore::impl::base::obj::dll::IFilter::raw_ptr
{
  ::libs::icore::impl::base::obj::dll::IFilter::raw_ptr ret = new ::dnodes::codecs::vcodec_gen::Filter;
  return ret;
}
