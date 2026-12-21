#pragma once
/**
\file       defines-control-compile.hpp
\author     Erashov Anton erashov2026@proton.me
\date       28.09.2016
*/

//  Определение отключает полностью трассировку в консоль.
//  спользуется, в частности, для проверки влияния логирования на скорость выполнения и размер бинарников.
#ifndef U3_CNTRL_DISABLED_CONSOLE_LOG
// #  define U3_CNTRL_DISABLED_CONSOLE_LOG
#endif

// Для отладки перехода на NASM
#ifndef U3_CNTRL_FORCE_USE_X86_X64_ASM
// #  define U3_CNTRL_FORCE_USE_X86_X64_ASM
#endif

// Define отключает заморозку dll в памяти, используется для тестирования
#ifndef U3_CNTRL_DEBUG_DISABLE_FROZEN_DLL_IN_MEMORY
// #  define U3_CNTRL_DEBUG_DISABLE_FROZEN_DLL_IN_MEMORY
#endif

// for thread sanitizer force sync fields
#ifndef U3_FORCE_SYNC_FOR_THREAD_SANITIZER
#  define U3_FORCE_SYNC_FOR_THREAD_SANITIZER
#endif
