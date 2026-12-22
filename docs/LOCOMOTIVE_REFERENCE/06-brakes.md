# Пневматические тормоза

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Функциональная схема торможения

![Кран 395, ВР483, кран 254, УБТ и тормозные цилиндры](diagrams/pneumatics/brake-overview.svg)

Условная схема связей, не монтажный чертёж. [Пороги ВУП1/ВУП2](charts/pneumatics/vup-thresholds.svg) · [Расчётный стенд](interactive/pneumatics.html).

## Навигация по исходникам

- [cfg/vehicles/vl80s/bc-splitter.xml](../../cfg/vehicles/vl80s/bc-splitter.xml)
- [cfg/vehicles/vl80s/brake-mech-bwd.xml](../../cfg/vehicles/vl80s/brake-mech-bwd.xml)
- [cfg/vehicles/vl80s/brake-mech-fwd.xml](../../cfg/vehicles/vl80s/brake-mech-fwd.xml)
- [vl80s/src/vl80s-init-brake-devices.cpp](../../vl80s/src/vl80s-init-brake-devices.cpp)
- [vl80s/src/vl80s-init-brakes-control.cpp](../../vl80s/src/vl80s-init-brakes-control.cpp)
- [vl80s/src/vl80s-init-brakes-equipment.cpp](../../vl80s/src/vl80s-init-brakes-equipment.cpp)
- [vl80s/src/vl80s-step-brakes-control.cpp](../../vl80s/src/vl80s-step-brakes-control.cpp)
- [vl80s/src/vl80s-step-brakes-equipment.cpp](../../vl80s/src/vl80s-step-brakes-equipment.cpp)

## Карточки оборудования и алгоритмов

Указанные ниже карточки SOURCE_REVIEWED; проверка интегральной динамики RRS, версии SDK и заводская сверка OPEN.

[← Содержание](README.md)

- [Кран машиниста №395](brake-crane-395.md) — SOURCE_REVIEWED.

- [Кран вспомогательного тормоза №254](brake-crane-254.md) — SOURCE_REVIEWED.

- [Устройство блокировки тормозов №367М](brake-lock-367.md) — SOURCE_REVIEWED.

- [Исполнительное тормозное оборудование](brake-mechanics.md) — SOURCE_REVIEWED; ВР483 internal OPEN.

- [Воздухораспределитель №483](brake-air-distributor-483.md) — SOURCE_REVIEWED.

- [Взаимодействие РТ и пневматики](brake-interaction.md) — SOURCE_REVIEWED; BI-01–05 OPEN.

## История технических решений

- [Пневматика и тормоза: исследование устройств — этапы, результаты и прежние задачи](history/brakes.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.
