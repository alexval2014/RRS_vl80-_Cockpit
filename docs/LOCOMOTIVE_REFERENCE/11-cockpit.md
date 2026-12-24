# Пульт и индикация

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Адресный реестр

[Полный реестр ControlID и SignalID](cockpit-address-map.md) · [CSV входов](tables/cockpit-controls.csv) · [CSV выходов](tables/cockpit-signals.csv) · [Интерактивный поиск (скачать HTML)](interactive/cockpit-register.html).

## Нативный тракт входов RRS 1.10.0 — SOURCE_REVIEWED

[Vehicle audit](../RRS110_VEHICLE_API_AUDIT.md) · [IOController audit](../RRS110_IOCONTROLLER_API_AUDIT.md) · [stepControls](../../vl80s/src/vl80s-step-controls.cpp) · [XML](14-config.md).

- У секции одна кабина; Vehicle формирует два слота, CAB1=0 (XML value1) и COMMON=1 (XML value). Не представлять COMMON как вторую кабину.
- [e5001fe](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e5001fefcd73a13642f27f7df786249aa6e176ae) заменил старый QMap-путь на vc_inputs: contains отдельно от getValue, отсутствующий ID не равен зарегистрированному нулю. `controlValue` возвращает fallback при неготовом native, отсутствующем ID или NaN/Inf; `controlBool` использует >0.5, не upstream getBool (!=0).
- [a4d3c3b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a4d3c3ba0282ed2953c83909252f67fe204c1084) / [4e22561](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/4e225619ccae5bfd2d2b51c503d39e17012f47a5) добавили и исправили проверку preflight на реальном контейнере; Qt macro slots в тесте переименован, не меняя production. Schema 615 и ровно два слота, отсутствие или дублирование обязательных ID — явный отказ. Значения COMMON должны быть конечными. Init публикует начальные команды после создания оборудования.
- [1ca0f4e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88) добавил 133/134/135 (песок, свисток, тифон) в оба профиля как моментные Button с value1=0, Delete/Space/B. [5d00eba](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5d00eba521db153761692eaf2118e6a0bdd1bdf5) синхронизировал тесты 57→60; [319206c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/319206c8da8bb572bee37b81c47a232694eb4733) дополнил пути запуска CI. Сегодня оба профиля 60 CAB1 + 20 COMMON; это не прежний список 57. [Щитки и потребители](control-shields-225-229.md).

Проверки фрагментов [50627939495](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50627939495), [50628365244](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50628365244), [50638913565](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50638913565) SUCCESS на разных SHA. Они не подтверждают полный цикл Viewer/мыши/TCP и свежесть команд. TCP-клиенты должны соблюдать [контракт 1.10.0](12-tcp.md), а не кодек R3.

## Два слоя выходов пульта — SOURCE_REVIEWED (статически)

![Публикация legacy-сигналов и нормализованных OUT](diagrams/control/cockpit-output.svg)

По [stepSignalsOutput](../../vl80s/src/vl80s-signals.cpp) и [stepNormalizedOutput](../../vl80s/src/vl80s-output.cpp) на базе `3ccd149cb9d40cf1631cf29d4771b9eedc3ae82c`. В конце legacy-метода вызывается нормализованный слой. Оба пишут в analogSignal; слово «нормализованный» здесь означает единый интерфейс, не обязательное ограничение от 0 до 1.

| Прибор / сигнал legacy | Источник и преобразование | Соответствующие OUT (где явно проверено) |
|---|---|---|
| STRELKA_M_HM | ГР: p/1,6 | OUT_VL80_PRESSURE_FL_MPA |
| STRELKA_M_TM | ТМ: p/1,0 | OUT_VL80_PRESSURE_BP_MPA |
| STRELKA_M_UR | УР крана 395: p/1,0 | OUT_VL80_PRESSURE_ER_MPA |
| STRELKA_M_TC | только передняя тележка: p/1,0 | OUT_VL80_PRESSURE_BC_FWD_MPA; отдельно BC_BWD_MPA и BC_LINE_MPA |
| STRELKA_KV2 | выход ГВ / 30000 | — |
| STRELKA_KV1 | среднее напряжение ВУ1/ВУ2 / 3000 | — |
| STRELKA_AMP1 / AMP2 | ток якоря ТЭД1 / ТЭД4, делённый на 1500 | — |
| STRELKA_SPEED | speed_meter->getArrowPos() | OUT_VL80_SPEED_KMH = abs(velocity) × Physics::kmh; SPEED_MPS_SIGNED = velocity |
| PANT1_POS / PANT2_POS | относительная высота / константа 0 | OUT_VL80_PANT_RELATIVE_HEIGHT; отдельно HEIGHT_M, CONTACT, LINE_VOLTAGE_V |
| KONTROLLER / REVERS | положения рукояток КМ | OUT_VL80_KM_MAIN_POSITION / REVERS_POSITION — индексы, не положения анимации |

Делители — фактические выражения кода, а не подтверждённые диапазоны реальных приборов. «—» означает, что сопоставление OUT здесь не исследовано, а не отсутствие сигнала.

| Контрольная лампа | Условие значения 1 |
|---|---|
| SIG_LIGHT_FR | ФР ready |
| SIG_LIGHT_TR | нет разрешения охлаждения трансформатора |
| SIG_LIGHT_RP | любое РП1–4 сработало |
| SIG_LIGHT_RZ_RKZ | защита от замыкания на землю сработала |
| SIG_LIGHT_VU1 / VU2 | BRD соответствующего ВУ сработала |
| SIG_LIGHT_TD | любой ЛК51–54 разомкнут **или** любое РП1–4 сработало |
| SIG_LIGHT_PSS_PROPUSK | никогда в данном методе (константа 0) |

Лампы ЛС W/YK/R/Y/G берутся из safety_device; физическое отображение и полярность ресурсов кабины OPEN. [VL80IOController](../../vl80-iocontroller/src/vl80-iocontroller.cpp) вызывает базовый IOController::step; keepKM84UiConsistent не корректирует органы программно, блокировки остаются в модели. Привязки XML, номера сигналов, обновление TCP, динамика стрелок и фактическая кабина требуют отдельной сверки. Таблицы не являются полным адресным справочником.

## Навигация по исходникам

- [cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml)
- [cfg/vehicles/vl80s/vl80s-iocontroller.xml](../../cfg/vehicles/vl80s/vl80s-iocontroller.xml)
- [docs/KNOWLEDGE_CORE/EP1M_IOCONTROLLER_REFERENCE.md](../../docs/KNOWLEDGE_CORE/EP1M_IOCONTROLLER_REFERENCE.md)
- [vl80-equipment/include/vl80-controls.h](../../vl80-equipment/include/vl80-controls.h)
- [vl80-equipment/include/vl80-out-signals.h](../../vl80-equipment/include/vl80-out-signals.h)
- [vl80-iocontroller/CMakeLists.txt](../../vl80-iocontroller/CMakeLists.txt)
- [vl80-iocontroller/include/vl80-iocontroller.h](../../vl80-iocontroller/include/vl80-iocontroller.h)
- [vl80-iocontroller/src/vl80-iocontroller.cpp](../../vl80-iocontroller/src/vl80-iocontroller.cpp)
- [vl80s/include/vl80s-signals.h](../../vl80s/include/vl80s-signals.h)
- [vl80s/src/vl80s-output.cpp](../../vl80s/src/vl80s-output.cpp)
- [vl80s/src/vl80s-signals.cpp](../../vl80s/src/vl80s-signals.cpp)

## Карточки оборудования и алгоритмов

[Историческое появление заголовков и сравнение с текущими](history/recovery-r1-r4.md#восстановление-исходных-интерфейсов-и-инструментов-перед-r1r4): прежние 164/165 имели диапазон −1..1, сейчас 0..2; 188–193 появились позднее. OUT-предел 1400→2400, остальные строки исходного enum совпали. Это сверка интерфейса, не проверка всех writers. Текущие адреса см. [карта пульта](cockpit-address-map.md).

[← Содержание](README.md)

## История технических решений

- [Нативные органы управления и I02 — этапы, результаты и прежние задачи](history/inputs.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Исторический R1 — восстановление двух слотов и ID 187](history/recovery-r1-r4.md). Историческая проверка не расширяет текущую приёмку.


[Раннее восстановление R5 и инженерной памяти](history/recovery-r5-import.md): на a42b97f оба профиля имеют 57 уникальных ID (39 Toggle, 11 Button, 5 Switcher, 2 Axis), ID187 в обоих; это историческая карта, не текущие 60 CAB1 + 20 COMMON. Архивная сводка IO ошибочно называет активный профиль для R1: сам патч менял неактивный.

[406 уникальных OUT из 10 исторических output cpp](history/recovery-r5-signals.md#выходы-независимая-статическая-сверка-406-каналов): развернуты циклы по четырём ТЭД и 56 отказам, все ID существуют в актуальном enum. Не полная инвентаризация всех writer и не runtime.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): R5 QMap 57 vs vc_inputs 60 CAB1+20 COMMON. Не переносить старые команды на сейчас.
