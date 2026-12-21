#pragma once
/**
\file       -lib-optim-syn.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.11.2016
*/

namespace libs::optim::syn
{
using CpuExts       = ::libs::utility::sys::cpu::CpuExts;
using GpuExts       = ::libs::utility::sys::cpu::GpuExts;
using IVideoBuf     = ::services::dbufs::video::IVideoBuf;
using ExpandedTimes = ::libs::utility::statistic::ExpandedTimes;
using AddOpTime     = ::libs::utility::statistic::helpers::functors::AddOpTime;
}   // namespace libs::optim::syn
