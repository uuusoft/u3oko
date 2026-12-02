## u3oko<br>
Открытая в базовой части кроссплатформенная децентрализованная масштабируемая система видеонаблюдения.<br>
Поддерживаемые OS: Linux, Android, Windows, Darwin.

### Подготовка к сборке
Общие требования к машине сборке указаны ниже в зависимостях.<br>
Готовые скрипты подготовки сборочной машины находятся в каталоге ```mmedia/.ci/cmd-prebuilds```<br>
Для примера, Ubuntu/Debian скрипт ```mmedia/.ci/cmd-prebuilds/prepare-ubuntu-26.04.sh``` далее по аналогии<br>
Текущие ограничение: кросскомпиляция (android, linux arm etc) поддерживаются только из под Ununtu.

#### Зависимости
- Общие для всех платформ
  - [perl](https://strawberryperl.com)
  - [git](https://git-scm.com)
  - wget
  - [python](https://www.python.org)
  - [nasm](https://www.nasm.us)
  - [clang](https://clang.llvm.org)
  - [ninja](https://ninja-build.org)
- Linux {orangepi, android, raspberrypi}
  - meson
  - autoconf
  - automake
  - libtool
  - pkg-config
- Windows
  - [msys2](https://www.msys2.org)
  - [cygwin](https://www.cygwin.com/install.html)

### Сборка<br>
Параметры конфигурации сборки в файле ```mmedia/.ci/cmake/vals/env-command-line-vals.cmake```
```
git clone https://github.com/uuusoft/u3oko.git
cd u3oko/mmedia/.ci/cmds
./u3oko-linux-rel-lib-none-clang-ninja.sh
./u3oko-linux-dbg-lib-none-clang-ninja.sh
./u3oko-orangepi-rel-lib-none-clang.sh

./u3oko-linux-dbg-lib-address-clang-ninja.sh
./u3oko-linux-dbg-dll-address-clang-ninja.sh
./u3oko-linux-dbg-dll-ub-clang-ninja.sh
```

### Предсобранные артефакты для ряда плафторм/конфигураций/архитектур/версий<br>
https://github.com/uuusoft/u3oko-3rd-artifacts<br>

Пример использования
```
git clone https://github.com/uuusoft/u3oko-3rd-artifacts.git
cd u3oko-3rd-artifacts
python3 -m http.server 8011
```
Порт 8011 должен совпадать с переменной cmake ```U3_HOST_PORT``` из файла параметров конфигурации сборки.<br>
Имя хоста меняется через переменную cmake ```U3_HOST_NAME``` там же.
