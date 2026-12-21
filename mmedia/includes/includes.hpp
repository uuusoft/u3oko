#pragma once
/**
\file       includes.hpp
\author     Erashov Anton erashov2026@proton.me
\date       01.01.2016
\brief      Базовый интерфейс включения для всех файлов системы
*/
// controls
#include "includes-control-defines.hpp"

// startdard libs
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cerrno>
#include <cstdlib>
#include <sys/types.h>
#include <filesystem>
#include <codecvt>
#include <ctime>
#include <print>

#include <typeinfo>
#include <typeindex>

#include <string>
#include <locale>

#include <sstream>
#include <iostream>
#include <fstream>

#include <vector>
#include <deque>
#include <array>

#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>

#include <algorithm>
#include <functional>
#include <iterator>
#include <ranges>

#include <csignal>
#include <atomic>

#include <memory>
#include <math.h>
#include <numeric>
#include <chrono>
#include <random>

#include <thread>
#include <future>
#include <barrier>
#include <mutex>
#include <condition_variable>

#include <type_traits>

#include <cmath>

// 3rd libs
#include "includes-os-specific-android.hpp"
#include "includes-intrunsic-files.hpp"
#include "includes-opencl-files.hpp"
#include "includes-vulkan-files.hpp"
#include "includes-cuda-files.hpp"
#include "includes-boost-libs.hpp"
#include <pugixml.hpp>

// configs
// #include "project_config.hpp"
#include "includes-defines.hpp"

// impls
#include "mmedia/libs/utility/-utility-lib-includes.hpp"
#include "mmedia/services/mems/-mems-includes.hpp"
#include "mmedia/libs/optims/s16bit/optim_conv/-optim-conv-const-vals.hpp"
#include "mmedia/services/dbufs/-dbufs-includes.hpp"
#include "mmedia/libs/bufs/-libs-bufs-includes.hpp"
