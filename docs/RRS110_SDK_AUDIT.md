# RRS110-00.2 — SDK и ABI

Статус SOURCE_REVIEWED / BLOCKED (фактический SDK не предоставлен).
База aa2109ab5b97930714be8d59542a3323c846d9be. RRS 894087875ce9277236f5fa391154b148a6758da1; EP1m 471ff31e087970f61b6f76b828763c627ea53248.

## Исходный контракт
- RRS root CMake: 3.29, C++17, extensions OFF, project 1.9.4. RRSConfigVersion AnyNewerVersion; SDK sdk/include, sdk/lib, sdk/lib/cmake. Компоненты core/filesystem/Journal/physics/solver/CfgReader/device/display/io-controller/vehicle.
- EP1m root: CMake 3.29, RRS_VERSION 1.9.0, find_package(RRS ${RRS_VERSION} REQUIRED). Модель Qt Xml + CfgReader/physics/Journal/filesystem/device/vehicle/core. IOController Qt Xml/core/CfgReader/io-controller. КЛУБ дисплей Qt Xml/Gui/Widgets/OpenGL + CfgReader/device/display/core.
- RRS README: GCC на Unix, MinGW >=13.1.0 на Windows, Qt6. Точные версии Qt/compiler релиза неизвестны. MSVC не считать ABI-совместимым с MinGW; VS2022 допустима как редактор с соответствующим toolchain.
- network/CMakeLists.txt: shared network, Qt6 Network/CfgReader/Journal; нет install/export пакета network в этом файле, network отсутствует в корневом списке SDK. Наш installed mode требует find_package(network 1.9.4): потенциальный блокер; отдельно проверить установленный SDK и отделить probe при необходимости в 05/07.
- BuildConfiguration.cmake: Unix PIC, Release O3 по умолчанию, -ffinite-math-only и -fno-signed-zeros при O3/Ofast. Не переносить эти флаги автоматически на проверки finite.
- Номер 1.9.4 не менять механически. Qt 6.5 compatibility shim и минимальный CMake 3.23 нашего проекта требуют проверки на этапе 05.
- Источники: RRS CMakeLists.txt, README.md, cmake/BuildConfiguration.cmake, network/CMakeLists.txt, simulator/vehicle/CMakeLists.txt; EP1m CMakeLists.txt, ep1m/CMakeLists.txt, ep1m-iocontroller/CMakeLists.txt, club-u-display/CMakeLists.txt (все по указанным SHA).

## Что требуется для закрытия
Путь/архив фактической установки RRS 1.10.0, SDK include/lib/cmake, идентификатор релиза/сборки, ОС/архитектура, версии gcc/g++ или MinGW, Qt и CMake. Сохранить вывод cmake --version, g++ --version, g++ -dumpmachine, qtpaths6 --qt-version (или qmake6 -query), список sdk/lib/cmake и SHA256 ключевых DLL/SO и заголовков. Не смешивать ABI. Проверить фактический RRSConfigVersion и vehicle-control-signals-container.h.
Сборка и runtime NOT_RUN. G0 OPEN. Независимый 00.3 разрешён планом; 00.2 остаётся BLOCKED до получения SDK. Код не менялся.

## Уточнение цели по решению разработчика (2026-12-20)

**Единственная целевая версия для миграции — актуальная ветка [maisvendoo/RRS/v1.10.0-devel](https://github.com/maisvendoo/RRS/tree/v1.10.0-devel).** Проверенный HEAD ветки на момент записи: `894087875ce9277236f5fa391154b148a6758da1`. При каждом новом техническом этапе сверять фактический HEAD upstream, сохранять SHA-основание проверок, а при изменении API повторять сопоставление. Релизные/исторические RRS 1.9.x не являются альтернативной целью.

Строки `project(RRS VERSION 1.9.4)`, `RRS_VERSION 1.9.0` у ЭП1М и `find_package(... 1.9.4)` в нашем CMake — **метаданные текущих CMake-конфигураций**, а не указание мигрировать на ядро 1.9.4. Не менять их вслепую; сохранять только при доказанной пригодности с настоящим `v1.10.0-devel`. Приоритет: соответствие API, wire format и runtime целевой ветки. Отсутствие установленного релизного бинарника 1.10.0 не блокирует статическую работу/сборку непосредственно с исходниками целевой ветки; бинарные испытания отмечаются NOT_RUN до появления нужной среды.
