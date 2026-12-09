/**
\file       desk-vgen-main.cpp
\author     Erashov Anton erashov2026@proton.me
\date       26.06.2016
*/
#include "-desk-vgen-includes-int.hpp"
#include "desk-vgen-source-impl.hpp"

extern "C" BOOST_SYMBOL_EXPORT auto
get_source_vss_desk_vgen (::dnodes::sources::gen_lib::ISourceImpl** ret) -> bool
{
  ::libs::utility::checks::throw_if (nullptr == ret);
  ::libs::utility::checks::throw_if (*ret);
  *ret = new ::dnodes::sources::desk_vgen::SourceImpl ();
  return true;
}


extern "C" BOOST_SYMBOL_EXPORT auto
free_source_vss_desk_vgen (::dnodes::sources::gen_lib::ISourceImpl** ret) -> bool
{
  ::libs::utility::checks::throw_if (nullptr == ret);
  ::libs::utility::checks::throw_if (nullptr == *ret);
  delete *ret;
  *ret = nullptr;
  return true;
}
