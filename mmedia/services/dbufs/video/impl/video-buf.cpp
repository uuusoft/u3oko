/**
\file         video-buf.cpp
\date         26.07.2016
\author       Erashov Anton erashov2026@proton.me
\brief        Реализация буфера под видео
*/
#include "../../-dbufs-includes-int.hpp"
#include "video-buf.hpp"

namespace services::dbufs::video::impl
{
VideoBuf::VideoBuf ()
{
  flush ();
}
}   // namespace services::dbufs::video::impl
