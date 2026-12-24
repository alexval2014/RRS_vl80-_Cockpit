# Восстановление R1–R4: ранние контрольные точки проекта

[Архитектура](../01-architecture.md) · [Пульт](../11-cockpit.md) · [TCP](../12-tcp.md) · [Проверки](../16-validation.md) · [История](../CHANGE_HISTORY.md)

**Исторический слой, не текущая очередь.** GitHub-коммиты ниже восстанавливают материалы прежних архивных работ; даты коммитов 19.12.2026 не являются датами первоначальных испытаний. Не применять архивные patch к рабочей ветке повторно. Нынешняя миграция 1.10.0 имеет отдельный SHA, API и тесты.

## R1: одна кабина и общий слот; БЗТС

- [Отчёт](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/8842389590d6020955fd2fbe13d652e256aff352/recovered/R5/history/R4/history/R3/history/R2/history/R1/RRS_VL80S_R1_REPORT.md) и [патч](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/8842389590d6020955fd2fbe13d652e256aff352/recovered/R5/history/R4/history/R3/history/R2/history/R1/R1_CHANGES.patch): на исходном recovery с 242 проектными файлами изменены 2, 240 сохранились; исправлена проверка размера старого `control_inputs` на 2 при CabinesNum=1. Добавлен CAB1 ID 187 в неактивный профиль, 12 положений 0..11, начальное значение 0. Наличие входа не активирует ведомую секцию. Историческая проверка `STATIC_CONTRACT_PASS`: [JSON](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/e8d95a0fbad283c89fc160d139a40f14dc568d78/recovered/R5/history/R4/history/R3/history/R2/history/R1/logs/R1_STATIC_CHECK.json), [область](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/e8d95a0fbad283c89fc160d139a40f14dc568d78/recovered/R5/history/R4/history/R3/history/R2/history/R1/logs/R1_SCOPE_CHECK.json), [проверка патча](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/e8d95a0fbad283c89fc160d139a40f14dc568d78/recovered/R5/history/R4/history/R3/history/R2/history/R1/logs/R1_PATCH_CHECK.json), 242 файла сравнения. Build/runtime NOT_RUN.
- [Источники](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/a299db5d6ce254e1d9b31c955dffb529e2a95540/recovered/R5/history/R4/history/R3/history/R2/history/R1/evidence/SOURCES.json) фиксируют upstream `maisvendoo/RRS@12bcc7490eab0010a8eb8355dcb4a839cf3b167b`. Сверены архивные `vehicle.cpp` и `vehicle.h` с [оригиналом cpp](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/simulator/vehicle/src/vehicle.cpp) и [h](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/simulator/vehicle/include/vehicle.h): каждый архивный файл содержит один дополнительный завершающий LF, остальные символы совпадают. Blob SHA-1 потому различаются; SHA-256 архивных файлов совпадают с SOURCES.json/архивным манифестом. Не считать это изменением поведения или ошибкой исходника.
- Текущий рабочий 64060ff применяет `vc_inputs` вместо старого контейнера, сохраняет 2 слота и схему 615, проверяет уникальную принадлежность CAB1/COMMON. Оба XML содержат ID 187 с тем же диапазоном. Современное число 60 CAB1 и 20 COMMON, не исторические 57; [актуальный контракт](../11-cockpit.md).

## R2: лампа ТД

[Отчёт](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/bce79396df2b610234019f3843293355c1600a21/recovered/R5/history/R4/history/R3/history/R2/RRS_VL80S_R2_REPORT.md) и [патч](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/bce79396df2b610234019f3843293355c1600a21/recovered/R5/history/R4/history/R3/history/R2/R2_CHANGES.patch): прежний предполагаемый второй writer был в блочном комментарии. R2 удалил этот текст и уточнил комментарии; рабочая формула не изменялась, из 242 файлов затронут один. Отчёт фиксирует `STATIC_SOURCE_PASS`, но отдельный лог R2 в рассматриваемом диапазоне ещё не восстановлен (доступен только пустой stderr); не приписывать самостоятельный запуск этой сверке.

На рабочем [vl80s-signals.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s-signals.cpp#L180-L195) найден один writer SIG_LIGHT_TD. Лампа 1 при любом разомкнутом ЛК ИЛИ любом сохранённом РП; 0 только при всех замкнутых ЛК и отсутствии всех четырёх флагов РП. Это цифровой сигнал модели; не заводской контакт и не доказательство поведения реального локомотива.

## R3: исторический эталон TCP

[Отчёт](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/9974c6332560a4f738d95696061d3be24efbb226/recovered/R5/history/R4/history/R3/RRS_VL80S_R3_REPORT.md) и [патч](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/9974c6332560a4f738d95696061d3be24efbb226/recovered/R5/history/R4/history/R3/R3_CHANGES.patch): 242 файла R2 → 244 файла R3 (2 изменены, 2 добавлены). В закреплённой старой ревизии изучены структуры wire, QDataStream и восемь литеральных пакетов. 37 Python-проверок отмечены PASS в отчёте, независимо подтверждаются позднейшим журналом R4. Qt-производитель, реальный сервер, WT32 и C++ сборка NOT_RUN. Зафиксированное в R3 условие compression_allowed требует внимания, но это не текущий контракт всех версий. Для 1.10.0 использовать [актуальную спецификацию](../12-tcp.md), где другие Type 30 и Type 39; не переносить эталоны R3 механически.

## R4: тесты проекта, PARTIAL_PASS

[Отчёт](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/fe9dd49e3dcd2a0742523ca9dd142a39aa90adcf/recovered/R5/history/R4/RRS_VL80S_R4_REPORT.md), [патч](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/fe9dd49e3dcd2a0742523ca9dd142a39aa90adcf/recovered/R5/history/R4/R4_CHANGES.patch), [исторический README тестов](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/467d265c8256c6b5d8e86844f88365ace0d1730e/tests/README.md). 244 файла → 252; добавлены восемь файлов tests, а уточнение комментария слотов не меняло производственную логику.

| Область | Сохранённое свидетельство |
|---|---|
| 15 Python тестов контрактов | [итоговый журнал](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0d860ce1fdd6db9762639febf59d62e8533c9eaa/recovered/R5/logs/project_contracts_final.txt); первоначальная ошибка распознавания строки была в анализаторе теста, не в физике |
| 37 Python тестов кодека | [журнал](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0d860ce1fdd6db9762639febf59d62e8533c9eaa/recovered/R5/logs/python_wire_codec.txt) |
| 665 C++ assertions, в том числе 256 состояний ТД | [журнал](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0d860ce1fdd6db9762639febf59d62e8533c9eaa/recovered/R5/logs/native_behavior.txt); извлечённые фрагменты и тестовые двойники, не полный Vehicle |
| Отдельная компиляция | 1 попытка согласно [сводке](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0d860ce1fdd6db9762639febf59d62e8533c9eaa/recovered/R5/logs/R4_FINAL_RESULTS.json); компиляция самой модели не выполнялась. Пустой лог stdout не является самостоятельным свидетельством |
| Qt, CMake configure, CTest, MSVC, RRS runtime, WT32 | NOT_RUN по сводке |

Сверены дубли R4: 15 пар (9 журналов и 6 исторических документов) совпадают по blob SHA, второй путь не является вторым испытанием. Состояние генератора после исправления анализатора и идентичность скомпилированных фрагментов отражены в сводке, не повторный запуск. Прочитаны первоначальные результаты и финальная сводка.

## Проверка восстановления в Git

[Диапазон](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/07291da77ab6b101d04a00f33e878655913733eb...3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350): 15 коммитов (16 SHA с базой), 81 файловое изменение. Все рассмотрены по отдельным diff: 65 patch (55 добавлений, 10 редакционных удалений завершающего LF в shield-210/215/216/223–229), 16 пустых файлов (11 .gitkeep, 5 пустых журналов) с пустым Git blob. [bfc931c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/bfc931c49212a5579d05bce3f8b5ef987bdc5f54) — пустой коммит, подтверждено прямой страницей и одношаговым compare (0 файлов). Данные восстановленного архива не приравниваются к повторному выполнению его алгоритмов.

| Манифест | Строки, из них project/ |
|---|---:|
| R1 | 255 / 242 |
| R2 | 268 / 242 |
| R3 | 288 / 244 |
| R4 (две идентичные копии) | 316 / 252 |

Для пяти манифестов проверены формат и уникальность путей; 102 пересечения «строка манифеста × прочитанный файл этого пакета» совпали по пересчитанному SHA-256. Это частичная проверка, не CRC/проверка всего ZIP; в частности исторические project/ из свёрнутых архивов не пересобирались. Обзор состава и положения архива не заменяет текущий [реестр](../01-architecture.md#исторический-файловый-реестр-до-клуб).

Следующая ещё не рассмотренная контрольная точка: [07291da](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/07291da77ab6b101d04a00f33e878655913733eb) включительно. Исходный архив R5, исходники, XML и рабочий ref не тронуты. PRE-01/02 и формальная приёмка не меняются.

## Восстановление исходных интерфейсов и инструментов (перед R1–R4)

[Диапазон](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa...07291da77ab6b101d04a00f33e878655913733eb) — 8 коммитов. Это история появления файлов в рабочем репозитории, не новое исследование алгоритмов R3/R4.

| SHA | Содержательное изменение |
|---|---|
| [0b24088](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/0b2408885789d30dcfeb94e2c28c87c7d228a181) | Восстановлены пять заголовков: DCMotor (6.10A, двухтоковая модель), VL80ControlID (6.15M), ЭКГ-8Ж, нормализованный OUT, ОДЦЭ-5000/25Б. По сравнению с историческим снимком текущие DCMotor и transformer headers совпадают по blob; в ЭКГ добавлен isDriveMoving (дискретное состояние, не RPM), в controls изменены диапазоны 164/165 и добавлены 188–193, в OUT изменён только предел 1400→2400 (ID прежних сигналов сохранены). Это сравнение заголовков, не доказательство неизменности всех реализаций. |
| [7dd3be9](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/7dd3be9738232ee35fde8308840af29a7223a095) | stepControls: исходный и изменённый файлы совпали после удаления пробельных символов; только форматирование проверенных diff, механические блокировки и выбор без ФР не менялись. Старый QMap-путь позднее заменён на vc_inputs. |
| [22f6eef](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/22f6eefc400f6bc38546314b1a21c12ce5fb82de) | C++ Qt TCP probe: однократная отправка команды при подключении; при штатном завершении отправка FULL без ACK, после обрыва команды не повторяются, диагностируется stale после 500 мс и lost после 2000 мс, один ожидающий запрос с таймаутом 2000 мс. Версия Type 30 до params_count, не использовать без актуализации под 1.10.0. |
| [126237b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/126237bb9bc4ccb3ee9120c117e98af7738b9ef7), [4c8178b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/4c8178b58ad4a4feace3679ccbc8fcf12b393f70) | Файл-заглушка tools/rrs-wire-reference содержал одну строку README.md; удалён и заменён каталогом с пустым .gitkeep. |
| [330c0ed](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/330c0ed8b71cf4ae1f94f2f468607377ae39b945), [ddf491c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ddf491c74f13420d08dc3c80c6ba78cacf5f5207), [07291da](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/07291da77ab6b101d04a00f33e878655913733eb) | Python ограниченного несжатого профиля, 8 литеральных векторов, пустой .gitkeep тестов и 37 test_* методов. Исторический PASS подтверждается приведённым выше журналом R4, но в этой сверке тесты не запускались. |

На рабочем 64060ff повторно прочитаны [probe](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/tools/rrs-vl80-tcp-probe/main.cpp), [кодек](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/tools/rrs-wire-reference/rrs_uncompressed_codec.py), [векторы](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/tools/rrs-wire-reference/golden_vectors.json), [тесты](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/tools/rrs-wire-reference/tests/test_codec.py) и README: все пять blob совпадают с 07291da. Пересчитаны 8 векторов и 37 test_* методов. 29-байтная команда, бинарные float64, граница 65536 сигналов/524306 байт, запрет сжатых сообщений и отказ по повреждённой оболочке относятся к ограниченному эталону старого upstream. Современный Type 30 и Type 39 см. [12-tcp](../12-tcp.md). Не считать наличие эталона рабочим сетевым клиентом или доказательством QT/Viewer/LIVE.


## Канонические пути R5: проверка восстановления 118 файлов

[0b95a6b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa) — массовое восстановление проектных файлов в канонические места из существующих R5 blob, не самостоятельный новый этап изменения оборудования. [Одношаговый diff](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/eb1d7b2640907f5fc581a9517a78f9c50f1259d4...0b95a6b90cb94826afc4a2aa78415a3bf621b1fa): +1/−0, 118 путей (78 добавлено, 40 изменено), +8772/−241 строк. Для всех 118 отдельно извлечены patch, сверены имена и количества строк с compare, прочитана версия по SHA. Для каждого пути `P` также прочитан независимый архивный путь `recovered/R5/project/P` на [3fd9946](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350) и текущий рабочий `P` на [64060ff](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/64060ffc3f1180cd02525522b329ea6f6d5f441a).

| Группа | Восстановлено | Совпало с архивом по blob SHA и тексту | Совпадает с рабочим 64060ff по blob SHA |
|---|---:|---:|---:|
| `CMakeLists.txt` | 1 | 1 | 0 |
| `cfg` | 37 | 37 | 26 |
| `compat` | 1 | 1 | 1 |
| `joint-vl80-sme` | 1 | 1 | 1 |
| `tests` | 7 | 7 | 2 |
| `tools` | 3 | 3 | 3 |
| `vl80-equipment` | 63 | 63 | 55 |
| `vl80-iocontroller` | 3 | 3 | 3 |
| `vl80s` | 2 | 2 | 0 |
| Всего | 118 | 118 | 91 |

Все 118 архивных blob также совпали с [историческим реестром FILE_REGISTER.tsv](../../KNOWLEDGE_CORE/FILE_REGISTER.tsv) (снимок 3fd9946). Это независимая проверка происхождения именно 118 восстановленных файлов, не проверка полного архива или эквивалентности всех текущих алгоритмов. Из 27 отличающихся рабочих blob 10 XML щитков 210/215/216/223–229 отличаются только удалением последнего LF (проверены обе строки содержимого). Остальные 17 изменённых путей: `CMakeLists.txt`, `cfg/vehicles/vl80s/vl80s.xml`, `tests/CMakeLists.txt`, `tests/native_behavior.cpp`, `tests/prepare_native_fragments.py`, `tests/source_contract.py`, `tests/test_project_contracts.py`, `vl80-equipment/include/km-84.h`, `vl80-equipment/include/shield-225.h`, `vl80-equipment/include/shield-226.h`, `vl80-equipment/include/shield-227.h`, `vl80-equipment/include/vl80-sme-signals.h`, `vl80-equipment/src/km-84.cpp`, `vl80-equipment/src/shield-225.cpp`, `vl80-equipment/src/vl80-brake-interaction.cpp`, `vl80s/CMakeLists.txt`, `vl80s/src/vl80s-step-controls.cpp`. Различие blob само по себе не доказывает изменение поведения (в перечне есть более поздние изменения формата, тестов и API). Ни один из 118 путей из пакета не отсутствует в текущем рабочем дереве.

### Что восстановлено и где изучать актуальную модель

- [Корневой CMake](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa/CMakeLists.txt) содержит C++17, Qt6 Core/Xml/Network, два варианта поиска RRS (исходники и установленные пакеты 1.9.4), compat Qt <6.5, сборку equipment/Vehicle/Joint/IOController/TCP probe, CTest и установку cfg. [CMake локомотива](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa/vl80s/CMakeLists.txt) выделяет MODULE с линковкой vl80-equipment/vehicle/core и путём modules/vl80. Это происхождение схемы сборки, не разрешение использовать 1.9.4 вместо целевого 1.10.0. Актуальный API — [архитектура](../01-architecture.md).
- [Активный XML](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa/cfg/vehicles/vl80s/vl80s.xml) получил CustomModulesDir=vl80, IOControllerModule=vl80-iocontroller, IOControllerConfig=vl80s-iocontroller, NativeControlSchema=615; VL60/VL60K уже используются как временные ресурсы. 36 других cfg охватывают силовой тракт, щитки, нагрев и защиты; состояние модели на текущем HEAD см. [конфигурация](../14-config.md), [пульт](../11-cockpit.md), [силовая схема](../02-electrical.md).
- [Тестовый CMake](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa/tests/CMakeLists.txt) восстанавливает четыре конкретных цели: vl80_project_contracts, vl80_python_wire_codec, vl80_native_behavior, vl80_qt_wire_behavior. Нет Python >=3.9 либо Qt6::Core — соответствующая цель Disabled/NOT_RUN; отсутствующая зависимость не считается PASS. C++ harness извлекает native_guard.inc, td_lamp.inc, profile_inputs.inc, не запускает полноценный Vehicle. Исторический контракт 57 ID/слот 0, не современные 60 CAB1 + 20 COMMON. См. [R4](#r4-тесты-проекта-partial_pass) и [испытания](../16-validation.md).
- 63 файла equipment: 30 заголовков и 32 реализации плюс CMake (по путям commit), включая тяговые аппараты, ВУП/замещение, КМ-84, защиту, маслонасос, охлаждение, тепловые модели, СМЕ. Например [модель взаимодействия тормозов](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa/vl80-equipment/src/vl80-brake-interaction.cpp) хранит гистерезис ВУП1/2, защёлку замещения и сброс после нулевой команды и восстановления обоих разрешений. Действующая версия этого cpp отличается, для текущего проекта использовать [замещение](../brake-interaction.md) и [РТ](../07-rheostatic.md), а не переносить архивный код или уставки.
- Три файла probe (CMake/README/feedback.h) и три IOController (CMake/header/cpp) совпадают по blob с рабочим 64060ff, однако остальная цепь управления и сетевой формат менялись: [история интерфейсов](#восстановление-исходных-интерфейсов-и-инструментов-перед-r1r4), [актуальный TCP](../12-tcp.md).

Проверка содержимого Git не повторяет сборку или испытания. PRE-01 Linux/KLUB OFF, Windows/KLUB ON/PRE-02 и 9/63 приёмки имеют прежние статусы. Следующий исторический остаток: [eb1d7b2](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/eb1d7b2640907f5fc581a9517a78f9c50f1259d4) включительно (отдельный предшествующий архивный коммит и более ранние).


[Предшествующая история R5: 30 коммитов и полное покрытие боковой ветки](recovery-r5-import.md). Это ранний слой, не текущая очередь.
