#pragma once
/**
\file       -all2hsl-dll-syn.hpp
\author     Erashov Anton erashov2026@proton.me
\date       26.07.2016
*/

namespace dnodes::convertors::all2hsl::syn
{
using VideoConvertProp   = ::libs::events_base::props::videos::generic::convert::VideoConvertProp;
using IVideoBuf          = ::services::dbufs::video::IVideoBuf;
using IEvent             = ::libs::events::IEvent;
using AddEvent2EventsMsg = ::libs::events_msg::events::AddEvent2EventsMsg;
using TransformInfo      = ::libs::icore::impl::base::obj::dll::TransformInfo;
using CallInterfInfo     = ::libs::icore::impl::base::obj::dll::CallInterfInfo;
using FilterInfo         = ::libs::icore::impl::base::obj::FilterInfo;
using ConnectInfo        = ::libs::icore::impl::base::obj::ConnectInfo;
using mem_var_type       = ::services::dbufs::IBuf::mem_var_type;
using Dims               = ::services::dbufs::video::Dims;
using MemVars            = ::services::dbufs::MemVars;
using Accuracys          = ::libs::events_base::props::videos::generic::convert::Accuracys;
using qoptim             = ::libs::optim::io::qoptim;
using id_val             = ::libs::utility::uids::minor::id_val;

namespace offs = ::services::dbufs::video::consts::offs;
}   // namespace dnodes::convertors::all2hsl::syn
