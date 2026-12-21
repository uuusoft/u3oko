#pragma once
/**
\file       -space-noise-syn.hpp
\date       01.08.2017
\author     Erashov Anton erashov2026@proton.me
*/

namespace dnodes::noisez::space::syn
{
using ISystemProperty            = ::libs::iproperties::vers::system::ISystemProperty;
using VideoSpaceNoiseRemoverProp = ::libs::events_base::props::videos::noises::space::VideoSpaceNoiseRemoverProp;
using MedianSpaceFilterProp      = ::libs::events_base::props::videos::noises::space::ext::MedianSpaceFilterProp;
using Sortings                   = ::libs::events_base::props::videos::noises::space::ext::Sortings;
using ExpandedTimes              = ::libs::utility::statistic::ExpandedTimes;
using IVideoBuf                  = ::services::dbufs::video::IVideoBuf;
using TransformInfo              = ::libs::icore::impl::base::obj::dll::TransformInfo;
using CallInterfInfo             = ::libs::icore::impl::base::obj::dll::CallInterfInfo;
using FilterInfo                 = ::libs::icore::impl::base::obj::FilterInfo;
using ConnectInfo                = ::libs::icore::impl::base::obj::ConnectInfo;
using ProxyBuf                   = ::libs::optim::io::ProxyBuf;
using IEvent                     = ::libs::events::IEvent;
using AddEvent2EventsMsg         = ::libs::events_msg::events::AddEvent2EventsMsg;
using hioptim                    = ::libs::optim::io::hioptim;
using IMCaller                   = ::libs::optim::mcalls::IMCaller;
using MCallInfo                  = ::libs::optim::io::MCallInfo;

namespace space_consts = ::libs::events_base::props::videos::noises::space::ext::consts;
namespace offs         = ::services::dbufs::video::consts::offs;
}   // namespace dnodes::noisez::space::syn
