# Пневматические тормоза

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для перечисленных карточек на указанных в них снимках; полный runtime и заводская сверка не подтверждены.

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

## Владение командами УБТ, 395 и 254

[94e3509](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/94e35090bfd85b501131db44f88a5cae5d8bea00) перевёл эти три устройства на нативный тракт после stepControls, исключив старую двухаргументную передачу клавиш. На текущем HEAD: [stepControls](../../vl80s/src/vl80s-step-controls.cpp), [stepBrakesControl](../../vl80s/src/vl80s-step-brakes-control.cpp). УБТ принимает наличие рукоятки, включение только при вставленной и положение комбинированного крана -1..1; кран 395 — округлённый индекс 0..6; КВТ 254 — абсолютное значение -0.03..1, при отрицательном значении выставляется release. Давление/расход и шаг аппаратов остаются в штатной пневматике, `setControl(nullptr)` отключает второй источник клавиш. Нельзя считать управляющий индекс фактическим положением.

Схема 0/неактивный native для этих тормозных органов приводит к явному runtime_error «VL80 brake controls require native schema 615», а не к незаметной работе с отключёнными кранами. Базовые тесты [50628736680](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50628736680) SUCCESS на [94e3509](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/94e35090bfd85b501131db44f88a5cae5d8bea00); полная динамика и клавиатура NOT_RUN.

## Карточки оборудования и алгоритмов

Указанные ниже карточки SOURCE_REVIEWED; проверка интегральной динамики RRS, версии SDK и заводская сверка OPEN.

[← Содержание](README.md)

- [Кран машиниста №395](brake-crane-395.md) — SOURCE_REVIEWED.

- [Кран вспомогательного тормоза №254](brake-crane-254.md) — SOURCE_REVIEWED.

- [Устройство блокировки тормозов №367М](brake-lock-367.md) — SOURCE_REVIEWED.

- [Исполнительное тормозное оборудование](brake-mechanics.md) — SOURCE_REVIEWED; внутренняя модель ВР483 описана в следующей карточке, испытания OPEN.

- [Воздухораспределитель №483](brake-air-distributor-483.md) — SOURCE_REVIEWED.

- [Взаимодействие РТ и пневматики](brake-interaction.md) — SOURCE_REVIEWED; BI-01–05 OPEN.

## История технических решений

- [Пневматика и тормоза: исследование устройств — этапы, результаты и прежние задачи](history/brakes.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): initBrakeDevices публикует начальную команду 7 кранов, не состояние завершившегося открытия.

[Историческое происхождение питания, тормозов и сигналов](history/pre-r5-brakes-control-origin.md) — первоначальные ВР, ИМ, BC splitter, РД304 и две тормозные передачи. Историческое «Тормоза опробованы!» REPORTED, не текущая приёмка.
