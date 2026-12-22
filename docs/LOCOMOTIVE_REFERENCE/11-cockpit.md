# Пульт и индикация

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Адресный реестр

[Полный реестр ControlID и SignalID](cockpit-address-map.md) · [CSV входов](tables/cockpit-controls.csv) · [CSV выходов](tables/cockpit-signals.csv) · [Интерактивный поиск (скачать HTML)](interactive/cockpit-register.html).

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

OPEN — заполнить по исходникам и первичным техническим материалам. Не считать наличие файла доказательством реализации или приемки.

[← Содержание](README.md)

## История технических решений

- [Нативные органы управления и I02 — этапы, результаты и прежние задачи](history/inputs.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.
