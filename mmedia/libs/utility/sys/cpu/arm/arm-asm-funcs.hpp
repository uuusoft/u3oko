#pragma once
/**
\file       arm-asm-funcs.hpp
\brief      Class for checking CPU
\author     Erashov Anton erashov2026@proton.me
\date       20.10.2016
*/

#ifdef U3_CPU_ARM

namespace libs::utility::sys::cpu::arm
{
/// получаем расширенную строчку идентификатора процессора, если процессор поддерживает эту функцию
auto get_text_about_cpu () -> std::string;
/// Метод для возврата информации о возможностях процессора по поддержке MMX,SSE,SSE2,SSE3,SSE4,EM64
auto get_exts_cpu (SupportExtensionCPU&) -> bool;
/// 29.05.2016 - возращает описание типа процессора через инструкцию cpuid
auto get_all_info_cpu (SupportExtensionCPU&) -> bool;
}   // namespace libs::utility::sys::cpu::arm

#endif
