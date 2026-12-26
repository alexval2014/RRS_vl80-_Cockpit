# Конфигурация XML

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

## Как связаны файлы машины и пульта

Проверено по XML и C++ на `e771adc92e34198992a7f24a13e280c3f955776f`; это статическая сверка, не испытание установленной сборки.

| Профиль машины | IOControllerConfig |
|---|---|
| [vl80s.xml](../../cfg/vehicles/vl80s/vl80s.xml) | [vl80s-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-iocontroller.xml) |
| [vl80s-inactive.xml](../../cfg/vehicles/vl80s/vl80s-inactive.xml) | [vl80s-inactive-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml) |

Оба профиля задают модуль `vl80-iocontroller` и по 80 записей `Control` (60 CAB1 и 20 COMMON после M01-I06; 78 было на этапе M01-I04). Командные значения не являются фактическим положением оборудования. Общее управление рукавами и клавиши см. в [карте адресов](cockpit-address-map.md). Имя `inactive` само по себе не означает отсутствие профиля пульта.

Данные 3D и звука пока берутся из разных общих наборов: `AnimationsConfigDir=vl60k`, `SoundDir=vl60`; кузов и кабина — из `VL60k-1737`. Отдельные XML оборудования грузятся из каталога машины по коду устройства; [инициализация ВЛ80С](../../vl80s/src/vl80s.cpp) передаёт этот каталог подсистемам. Наличие XML в Git не подтверждает, что конкретный загрузчик прочитал каждое поле.

Возврат КМ-84 в обоих профилях: Ctrl+S → реверсор 128, позиция 1; Ctrl+D → главная рукоятка 129, позиция 1; Ctrl+E → тормозная ось 168, значение 0. Проверены поля XML; фактическое поведение клавиатуры Viewer остаётся открытым. Ранний запрет СМЕ применяется в [шаге команд](../../vl80s/src/vl80s-step-controls.cpp) до публикации состояния; проверка XML не подменяет проверку межсекционного обмена.

## Временные файлы рукавов

| XML | `RootPosition` (локальные координаты) | `MiddleLength` | `HeadLength` |
|---|---|---:|---:|
| [BP (ТМ)](../../cfg/vehicles/vl80s/pneumo-hose-BP.xml) | `-0.17 10.18 0.6` | 0.435 | 0.157 |
| [FL (ПМ)](../../cfg/vehicles/vl80s/pneumo-hose-FL.xml) | `0.3 10.18 0.66` | 0.435 | 0.157 |
| [BC (ТЦ)](../../cfg/vehicles/vl80s/pneumo-hose-BC.xml) | `0.0 10.18 0.66` | 0.285 | 0.157 |
| [IL (ИМ)](../../cfg/vehicles/vl80s/pneumo-hose-IL.xml) | `-0.3 10.18 0.66` | 0.553 | 0.157 |

BP/FL/BC используют временные значения ВЛ60К из M01-I05.2. Для каждого из шести рукавов I05.3 добавил загрузку из `custom_cfg_dir`. Задний IL также переведён на пространственный формат в I05.5. Суммарная длина 0,710 м сохранена; продольная координата и высота заимствованы из FL ВЛ60К, не измерены на ВЛ80С. Смена кузова требует повторной сверки точек подвеса и ориентации; [разбор миграции и открытые испытания](pneumo-intersection.md).

## Навигация по исходникам

- [cfg/vehicles/vl80s/3SL-2M.xml](../../cfg/vehicles/vl80s/3SL-2M.xml)
- [cfg/vehicles/vl80s/BD-404A.xml](../../cfg/vehicles/vl80s/BD-404A.xml)
- [cfg/vehicles/vl80s/BURT-125.xml](../../cfg/vehicles/vl80s/BURT-125.xml)
- [cfg/vehicles/vl80s/KB-1V.xml](../../cfg/vehicles/vl80s/KB-1V.xml)
- [cfg/vehicles/vl80s/NB-418K6.xml](../../cfg/vehicles/vl80s/NB-418K6.xml)
- [cfg/vehicles/vl80s/P11M.xml](../../cfg/vehicles/vl80s/P11M.xml)
- [cfg/vehicles/vl80s/PRA-48.xml](../../cfg/vehicles/vl80s/PRA-48.xml)
- [cfg/vehicles/vl80s/PVU1.xml](../../cfg/vehicles/vl80s/PVU1.xml)
- [cfg/vehicles/vl80s/PVU7.xml](../../cfg/vehicles/vl80s/PVU7.xml)
- [cfg/vehicles/vl80s/RS-53.xml](../../cfg/vehicles/vl80s/RS-53.xml)
- [cfg/vehicles/vl80s/VUK-4000T-02.xml](../../cfg/vehicles/vl80s/VUK-4000T-02.xml)
- [cfg/vehicles/vl80s/VUV-60.xml](../../cfg/vehicles/vl80s/VUV-60.xml)
- [cfg/vehicles/vl80s/battery.xml](../../cfg/vehicles/vl80s/battery.xml)
- [cfg/vehicles/vl80s/bc-splitter.xml](../../cfg/vehicles/vl80s/bc-splitter.xml)
- [cfg/vehicles/vl80s/brake-interaction-vl80s.xml](../../cfg/vehicles/vl80s/brake-interaction-vl80s.xml)
- [cfg/vehicles/vl80s/brake-mech-bwd.xml](../../cfg/vehicles/vl80s/brake-mech-bwd.xml)
- [cfg/vehicles/vl80s/brake-mech-fwd.xml](../../cfg/vehicles/vl80s/brake-mech-fwd.xml)
- [cfg/vehicles/vl80s/brake-resistor-vl80s.xml](../../cfg/vehicles/vl80s/brake-resistor-vl80s.xml)
- [cfg/vehicles/vl80s/brake-switch-49-50.xml](../../cfg/vehicles/vl80s/brake-switch-49-50.xml)
- [cfg/vehicles/vl80s/ekg-8zh.xml](../../cfg/vehicles/vl80s/ekg-8zh.xml)
- [cfg/vehicles/vl80s/fault-model-vl80s.xml](../../cfg/vehicles/vl80s/fault-model-vl80s.xml)
- [cfg/vehicles/vl80s/joint-IL-IL.xml](../../cfg/vehicles/vl80s/joint-IL-IL.xml)
- [cfg/vehicles/vl80s/joint-VL80SME-VL80SME.xml](../../cfg/vehicles/vl80s/joint-VL80SME-VL80SME.xml)
- [cfg/vehicles/vl80s/km-84.xml](../../cfg/vehicles/vl80s/km-84.xml)
- [cfg/vehicles/vl80s/main-switch.xml](../../cfg/vehicles/vl80s/main-switch.xml)
- [cfg/vehicles/vl80s/mk-69.xml](../../cfg/vehicles/vl80s/mk-69.xml)
- [cfg/vehicles/vl80s/mode-switch.xml](../../cfg/vehicles/vl80s/mode-switch.xml)
- [cfg/vehicles/vl80s/motor-fan-vl80s.xml](../../cfg/vehicles/vl80s/motor-fan-vl80s.xml)
- [cfg/vehicles/vl80s/oil-pump-4tt-63-10.xml](../../cfg/vehicles/vl80s/oil-pump-4tt-63-10.xml)
- [cfg/vehicles/vl80s/panel-1.xml](../../cfg/vehicles/vl80s/panel-1.xml)
- [cfg/vehicles/vl80s/pantograph.xml](../../cfg/vehicles/vl80s/pantograph.xml)
- [cfg/vehicles/vl80s/phase-splitter-vl80s.xml](../../cfg/vehicles/vl80s/phase-splitter-vl80s.xml)
- [cfg/vehicles/vl80s/pneumo-anglecock-IL.xml](../../cfg/vehicles/vl80s/pneumo-anglecock-IL.xml)
- [cfg/vehicles/vl80s/pneumo-electro-valve-atm.xml](../../cfg/vehicles/vl80s/pneumo-electro-valve-atm.xml)
- [cfg/vehicles/vl80s/pneumo-electro-valve.xml](../../cfg/vehicles/vl80s/pneumo-electro-valve.xml)
- [cfg/vehicles/vl80s/pneumo-hose-IL.xml](../../cfg/vehicles/vl80s/pneumo-hose-IL.xml)
- [cfg/vehicles/vl80s/pneumo-shutoff-valve-atm.xml](../../cfg/vehicles/vl80s/pneumo-shutoff-valve-atm.xml)
- [cfg/vehicles/vl80s/pneumo-shutoff-valve.xml](../../cfg/vehicles/vl80s/pneumo-shutoff-valve.xml)
- [cfg/vehicles/vl80s/power-units.xml](../../cfg/vehicles/vl80s/power-units.xml)
- [cfg/vehicles/vl80s/shield-210.xml](../../cfg/vehicles/vl80s/shield-210.xml)
- [cfg/vehicles/vl80s/shield-215.xml](../../cfg/vehicles/vl80s/shield-215.xml)
- [cfg/vehicles/vl80s/shield-216.xml](../../cfg/vehicles/vl80s/shield-216.xml)
- [cfg/vehicles/vl80s/shield-223.xml](../../cfg/vehicles/vl80s/shield-223.xml)
- [cfg/vehicles/vl80s/shield-224.xml](../../cfg/vehicles/vl80s/shield-224.xml)
- [cfg/vehicles/vl80s/shield-225.xml](../../cfg/vehicles/vl80s/shield-225.xml)
- [cfg/vehicles/vl80s/shield-226.xml](../../cfg/vehicles/vl80s/shield-226.xml)
- [cfg/vehicles/vl80s/shield-227.xml](../../cfg/vehicles/vl80s/shield-227.xml)
- [cfg/vehicles/vl80s/shield-228.xml](../../cfg/vehicles/vl80s/shield-228.xml)
- [cfg/vehicles/vl80s/shield-229.xml](../../cfg/vehicles/vl80s/shield-229.xml)
- [cfg/vehicles/vl80s/thermal-BTR-171.xml](../../cfg/vehicles/vl80s/thermal-BTR-171.xml)
- [cfg/vehicles/vl80s/thermal-NB-418K6.xml](../../cfg/vehicles/vl80s/thermal-NB-418K6.xml)
- [cfg/vehicles/vl80s/thermal-PRA-48.xml](../../cfg/vehicles/vl80s/thermal-PRA-48.xml)
- [cfg/vehicles/vl80s/thermal-RS-53.xml](../../cfg/vehicles/vl80s/thermal-RS-53.xml)
- [cfg/vehicles/vl80s/thermal-VUK-4000T-02.xml](../../cfg/vehicles/vl80s/thermal-VUK-4000T-02.xml)
- [cfg/vehicles/vl80s/trac-transformer-vl80s.xml](../../cfg/vehicles/vl80s/trac-transformer-vl80s.xml)
- [cfg/vehicles/vl80s/traction-protection-vl80s.xml](../../cfg/vehicles/vl80s/traction-protection-vl80s.xml)
- [cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml)
- [cfg/vehicles/vl80s/vl80s-inactive.xml](../../cfg/vehicles/vl80s/vl80s-inactive.xml)
- [cfg/vehicles/vl80s/vl80s-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-iocontroller.xml)
- [cfg/vehicles/vl80s/vl80s.xml](../../cfg/vehicles/vl80s/vl80s.xml)

Индивидуальные параметры остальных устройств проверять по тематическим карточкам; этот перечень не является подтверждением всех параметров и загрузчиков.

[← Содержание](README.md)

## История технических решений

- [Межсекционные рукава и краны I03–I05 — этапы, результаты и прежние задачи](history/hoses.md)
- [Инвентаризация адресов, XML и ресурсов STD — этапы, результаты и прежние задачи](history/addresses.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## KLUB-02 — границы импорта ресурсов

[Импорт 61/61](10-klub.md#исходный-импорт-klub-021025-проверенное-происхождение) сверён с upstream. Файлы `CLUB-U/main.xml`, две шкалы и два animation XML лежат в оригинальном каталоге [third_party/ep1m-klub](../../third_party/ep1m-klub/IMPORT.md). Animation XML у ЭП1м указывают ModuleConfigDir=vehicles, ModuleConfigSubDir=ep1m, SignalID=144/145.

На рабочем 64060ff [CMake](../../vl80-klub/CMakeLists.txt) при KLUB ON собирает `club-u-display` с AUTORCC и устанавливает модуль в modules/vl80; корневой CMake устанавливает локальный cfg, не копирует автоматически donor cfg/data. Два текущих профиля [активный](../../cfg/vehicles/vl80s/vl80s.xml) и [неактивный](../../cfg/vehicles/vl80s/vl80s-inactive.xml) имеют `SafetyEquipment=CLASSIC`, SoundDir=vl60, AnimationsConfigDir=vl60k. По проверенным путям `cfg/vehicles/vl80s/CLUB-U/main.xml` и `data/animations/vl80s/CAB{1,2}_KLUB_U.xml` GitHub вернул 404. Это отсутствие именно этих целевых файлов на SHA, не утверждение об установленном комплекте у владельца. Полный адаптированный дисплей, resource install и живой запуск OPEN; наличие исходного qrc/картинок и компиляция библиотеки недостаточны.


[Каноническое восстановление R5: 118/118 подтверждённых архивных blob](history/recovery-r1-r4.md#канонические-пути-r5-проверка-восстановления-118-файлов): 37 cfg пути совпали с архивом, 26 с рабочим HEAD; 10 щитков отличаются только финальным LF, vl80s.xml менялся позднее. Историческая схема 615 не заменяет актуальные профили.

[Сверка ранних XML R5](history/recovery-r5-config.md): четыре тепловых XML и fault-model совпадают с текущим, 10 щитков только финальный LF по сравнению с архивом; IL geometry временная, 2 профиля CLASSIC; объёмы XML противоположны header defaults.

[Конфигурации состава, аппаратуры и сборки R5](history/recovery-r5-build-equipment-config.md): 24/24 файлов project совпали с каноническими, 23/24 с текущими, единственная дельта CMake КЛУБ.

[15 исходных XML устройств R5](history/recovery-r5-pantograph-origin.md#остальные-конфиги-r5-model) точно совпали с рабочим деревом; параметры П11М требуют отдельной проверки загрузчика.

[Происхождение временной геометрии](history/pre-r5-pantograph-sme.md#последовательность): оба XML рабочей ветки по-прежнему Length21.0, ModelShift/CabineShift y0, DriverPos y8.4; 16.42 и y−2.29/y6.1 закомментированы ради визуальной модели ВЛ60К. Не паспортный размер и не предложение менять конфиг.

[Прежние параметры П11М/КБ и холодный старт](history/pre-r5-aux-compressor.md): Inom=.6→1.67 (номинальный ток возбуждения по старому коду); K_flow=.0003→.0006→.003, последний вариант совпадает с текущим. NoAir1/GR0 сохранены в текущем train XML; не тест запуска.

[Происхождение XML 215/216/223–225 и BD-404A](history/pre-r5-supply-km84.md): 29 historical paths,11 exact. Штатные 215/216/224/225 и BD404A unchanged,223 изменился; [CTRL-216-01](control-breakers.md#ctrl-216-01--выход-за-границы-output_wire) относится к C++ конструктору, не конфигурации.

[Начальная история и аудит покрытия 940 коммитов](history/pre-r5-root-and-coverage.md): исходный vehicle Length17, PayloadMass0, WheelInertia2; последующие изменения и нынешняя временная геометрия ВЛ60К указаны в журнале. Это MODEL, не паспорт.
