### u3oko<br>
Открытая в базовой части кроссплатформенная децентрализованная масштабируемая система видеонаблюдения.<br>
Поддерживаемые OS: Linux, Android, Windows, Darwin.

#### Подготовка к сборке
Общие требования к машине сборке указаны ниже в зависимостях.<br>
Готовые скрипты подготовки сборочной машины находятся в каталоге ```mmedia/.ci/cmd-prebuilds```<br>
Для примера, Ubuntu/Debian скрипт ```mmedia/.ci/cmd-prebuilds/prepare-ubuntu-26.04.sh``` далее по аналогии<br>
Текущии ограничения:
- кросс-компиляция (android, linux arm etc) поддерживаются только из под Ununtu

##### Зависимости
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

#### Сборка<br>
Параметры конфигурации сборки можно посмотреть в файле ```mmedia/.ci/cmake/vals/env-command-line-vals.cmake```  
Пример сборки  
```
git clone https://github.com/uuusoft/u3oko.git
cd u3oko/mmedia/.ci/cmd-builds
./u3oko/linux/test-dbg-dll-address-clang-ninja.sh
```

#### Предсобранные артефакты для ряда плафторм/конфигураций/архитектур/версий<br>
Система использует собственный компонентный менеджер для задач: повторное использования результатов сборки, изоляции сборки и пр.  
Если по какой либо причине была произведена сборка любой из 3rdlib, будет сформирован пакет для повторного использования с фиксацией параметров сборки
тип компилятора, версия, выходная платформа, санитазер, архитектура, тип сборки и пр. и пр. и пр.

Некоторое количество таких пакетов (в целях тестирования и примера) представлены [здесь](https://github.com/uuusoft/u3oko-3rd-artifacts)<br>
Пример использования
```
git clone https://github.com/uuusoft/u3oko-3rd-artifacts.git
cd u3oko-3rd-artifacts
python3 -m http.server 8011
```
Порт 8011 должен совпадать с переменной cmake ```U3_HOST_PORT``` из файла параметров конфигурации сборки.<br>
Имя хоста меняется через переменную cmake ```U3_HOST_NAME``` там же.
