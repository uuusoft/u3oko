# u3oko

Открытая в базовой части кроссплатформенная децентрализованная масштабируемая система видеонаблюдения.

### Поддерживаемые операционные системы:
- Windows (x86/ARM)
- Android (ARM)
- Linux (x86/ARM)
- Darwin (x86/ARM)

### Зависимости:
- All platforms
  - [perl](https://strawberryperl.com)
  - [git](https://git-scm.com)
  - wget
  - [python](https://www.python.org)
  - [nasm](https://www.nasm.us)
  - [clang](https://clang.llvm.org)
  - [ninja](https://ninja-build.org)

- Linux {orangepi, android, raspberrypi}:
  - meson
  - autoconf
  - automake
  - libtool
  - pkg-config

- Windows:
  - [msys2](https://www.msys2.org)
  - [cygwin](https://www.cygwin.com/install.html)

Для примера, подготовка Ubuntu/Debian для сборки ```mmedia/.ci/cmd-prebuilds/prepare-ubuntu-26.04.sh```

### Сборка:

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

### [Предсобранные артефакты для ряда плафторм/конфигураций/архитектур/версий](https://github.com/uuusoft/u3oko-3rd-artifacts)

Пример использования
```
git clone https://github.com/uuusoft/u3oko-3rd-artifacts.git
cd u3oko-3rd-artifacts
python3 -m http.server 8011
```
Порт 8011 должен совпадать с переменной cmake ```U3_HOST_PORT``` из файла параметров конфигурации сборки. 
Имя хоста меняется через переменную cmake ```U3_HOST_NAME``` там же.
