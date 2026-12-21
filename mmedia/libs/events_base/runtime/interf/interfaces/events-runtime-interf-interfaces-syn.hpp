#pragma once
/**
\file       events-runtime-interf-interfaces-syn.hpp
\author     Erashov Anton erashov2026@proton.me
\date       17.03.2026
*/
// EAI-REFACT forward
namespace libs::icore::impl::base::obj::dll
{
struct TransformInfo;
}

namespace libs::core::graph
{
class NodeId;
}

namespace libs::events_base::runtime::interf::interfaces::syn
{
using VideoDriverCaptureProp   = ::libs::events_base::props::videos::generic::driver::VideoDriverCaptureProp;
using VideoDriverProp          = ::libs::events_base::props::videos::generic::driver::VideoDriverProp;
using SystemSpecificDriverProp = ::libs::events_base::runtime::video::SystemSpecificDriverProp;
using VideoCodecProp           = ::libs::events_base::props::videos::generic::codec::VideoCodecProp;
using VideoCorrectProp         = ::libs::events_base::props::videos::generic::correct::VideoCorrectProp;
using IBuf                     = ::services::dbufs::IBuf;
using IVideoBuf                = ::services::dbufs::video::IVideoBuf;
using TransformInfo            = ::libs::icore::impl::base::obj::dll::TransformInfo;
using NodeId                   = ::libs::core::graph::NodeId;
using off_buf_type             = ::services::dbufs::video::consts::offs::off_buf_type;
using source_name_type         = ::libs::events_base::props::base_id::source_name_type;
}   // namespace libs::events_base::runtime::interf::interfaces::syn
