#pragma once
/**
\file       -all2rgb-dll-syn.hpp
\date       01.05.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::convertors::all2rgb::syn
{
using VideoConvertProp   = ::libs::events_base::props::videos::generic::convert::VideoConvertProp;
using IVideoBuf          = ::services::dbufs::video::IVideoBuf;
using IEvent             = ::libs::events::IEvent;
using AddEvent2EventsMsg = ::libs::events_msg::events::AddEvent2EventsMsg;
using TransformInfo      = ::libs::icore::impl::base::obj::dll::TransformInfo;
using CallInterfInfo     = ::libs::icore::impl::base::obj::dll::CallInterfInfo;
using FilterInfo         = ::libs::icore::impl::base::obj::FilterInfo;
using ConnectInfo        = ::libs::icore::impl::base::obj::ConnectInfo;
using id_val             = ::libs::utility::uids::minor::id_val;

namespace offs = ::services::dbufs::video::consts::offs;
}   // namespace dnodes::convertors::all2rgb::syn
