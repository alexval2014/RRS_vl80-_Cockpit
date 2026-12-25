# Пневматическое оборудование

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для перечисленных карточек на указанных в них снимках; полный runtime и заводская сверка не подтверждены.

## Наглядная схема пневмоснабжения

![Источники и распределение сжатого воздуха](diagrams/pneumatics/supply-overview.svg)

Функциональная схема программной модели, не заводской чертёж. [Гистерезис компрессора](charts/pneumatics/compressor-hysteresis.svg) · [Расчётный стенд](interactive/pneumatics.html).

## Навигация по исходникам

- [cfg/vehicles/vl80s/PVU1.xml](../../cfg/vehicles/vl80s/PVU1.xml)
- [cfg/vehicles/vl80s/PVU7.xml](../../cfg/vehicles/vl80s/PVU7.xml)
- [cfg/vehicles/vl80s/mk-69.xml](../../cfg/vehicles/vl80s/mk-69.xml)
- [cfg/vehicles/vl80s/pneumo-anglecock-IL.xml](../../cfg/vehicles/vl80s/pneumo-anglecock-IL.xml)
- [cfg/vehicles/vl80s/pneumo-electro-valve-atm.xml](../../cfg/vehicles/vl80s/pneumo-electro-valve-atm.xml)
- [cfg/vehicles/vl80s/pneumo-electro-valve.xml](../../cfg/vehicles/vl80s/pneumo-electro-valve.xml)
- [cfg/vehicles/vl80s/pneumo-hose-IL.xml](../../cfg/vehicles/vl80s/pneumo-hose-IL.xml)
- [cfg/vehicles/vl80s/pneumo-shutoff-valve-atm.xml](../../cfg/vehicles/vl80s/pneumo-shutoff-valve-atm.xml)
- [cfg/vehicles/vl80s/pneumo-shutoff-valve.xml](../../cfg/vehicles/vl80s/pneumo-shutoff-valve.xml)
- [vl80-equipment/include/compressor.h](../../vl80-equipment/include/compressor.h)
- [vl80-equipment/include/pneumo-electro-valve.h](../../vl80-equipment/include/pneumo-electro-valve.h)
- [vl80-equipment/include/pneumo-shutoff-valve.h](../../vl80-equipment/include/pneumo-shutoff-valve.h)
- [vl80-equipment/src/compressor.cpp](../../vl80-equipment/src/compressor.cpp)
- [vl80-equipment/src/pneumo-electro-valve.cpp](../../vl80-equipment/src/pneumo-electro-valve.cpp)
- [vl80-equipment/src/pneumo-shutoff-valve.cpp](../../vl80-equipment/src/pneumo-shutoff-valve.cpp)
- [vl80s/src/vl80s-init-pneumo-supply.cpp](../../vl80s/src/vl80s-init-pneumo-supply.cpp)
- [vl80s/src/vl80s-step-pneumo-supply.cpp](../../vl80s/src/vl80s-step-pneumo-supply.cpp)

## Карточки оборудования и алгоритмов

Перечисленные ниже карточки SOURCE_REVIEWED по исходникам; статическая проверка не доказывает корректность установленного SDK и реальную работу ВЛ80С. Динамические испытания OPEN.

[← Содержание](README.md)

- [Главные резервуары и питательная магистраль](pneumo-supply.md) — SOURCE_REVIEWED.

- [Пневматические цепи управления](pneumo-control.md) — SOURCE_REVIEWED.

- [Межсекционные пневматические соединения](pneumo-intersection.md) — локальная топология SOURCE_REVIEWED, SDK/joint OPEN.

## История технических решений

- [Пневматика и тормоза: исследование устройств — этапы, результаты и прежние задачи](history/brakes.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): текущие команды COMMON и локальные конфиги рукавов; уточнена [карточка ПМ](pneumo-supply.md).

[Сверка конфигураций R5](history/recovery-r5-config.md#пневматические-различия-и-текущая-конфигурация): в штатных XML 32 л перед редуктором / 150 л после, не значения defaults; [карточка ПМ](pneumo-supply.md) исправлена.

[Конфигурации тормозов/ТП/Joint R5](history/recovery-r5-build-equipment-config.md#неизменившиеся-xml--model-не-паспорт): архивные XML совпадают с текущими, параметры модели не подтверждают реальные размеры и динамику.
