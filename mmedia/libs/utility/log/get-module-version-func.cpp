/**
\file       get-module-version-func.cpp
\author     Erashov Anton erashov2026@proton.me
\date       03.12.2026
*/
#include "../-utility-lib-includes-int.hpp"
#include "log-source-place-func.hpp"
/// включаем project_config.hpp только здесь, чтобы не инициировать полную пересборку проекта при мультисборке с одного места
#include "mmedia/includes/project_config.hpp"

namespace libs::utility::log
{
auto
get_module_version () -> std::string
{
  return std::format (
    "{}.{}.{} build time:{} compilers-ids:{}",
    ::configure::project_ver_major,
    ::configure::project_ver_minor,
    ::configure::git_hash,
    ::configure::start_build_time,
    ::configure::build_ids);
}
}   // namespace libs::utility::log
