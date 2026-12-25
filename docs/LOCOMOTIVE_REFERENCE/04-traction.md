# Тяга и тепловые модели

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для перечисленных карточек на указанных в них снимках; полный runtime и заводская сверка не подтверждены.

## Навигация по исходникам

- [cfg/vehicles/vl80s/NB-418K6.xml](../../cfg/vehicles/vl80s/NB-418K6.xml)
- [cfg/vehicles/vl80s/thermal-BTR-171.xml](../../cfg/vehicles/vl80s/thermal-BTR-171.xml)
- [cfg/vehicles/vl80s/thermal-NB-418K6.xml](../../cfg/vehicles/vl80s/thermal-NB-418K6.xml)
- [cfg/vehicles/vl80s/thermal-PRA-48.xml](../../cfg/vehicles/vl80s/thermal-PRA-48.xml)
- [cfg/vehicles/vl80s/thermal-RS-53.xml](../../cfg/vehicles/vl80s/thermal-RS-53.xml)
- [cfg/vehicles/vl80s/thermal-VUK-4000T-02.xml](../../cfg/vehicles/vl80s/thermal-VUK-4000T-02.xml)
- [cfg/vehicles/vl80s/traction-protection-vl80s.xml](../../cfg/vehicles/vl80s/traction-protection-vl80s.xml)
- [vl80-equipment/include/dc-motor.h](../../vl80-equipment/include/dc-motor.h)
- [vl80-equipment/include/vl80-thermal-node.h](../../vl80-equipment/include/vl80-thermal-node.h)
- [vl80-equipment/include/vl80-thermal-relay-trt.h](../../vl80-equipment/include/vl80-thermal-relay-trt.h)
- [vl80-equipment/src/dc-motor.cpp](../../vl80-equipment/src/dc-motor.cpp)
- [vl80-equipment/src/vl80-thermal-node.cpp](../../vl80-equipment/src/vl80-thermal-node.cpp)
- [vl80-equipment/src/vl80-thermal-relay-trt.cpp](../../vl80-equipment/src/vl80-thermal-relay-trt.cpp)
- [vl80s/src/vl80s-init-thermal.cpp](../../vl80s/src/vl80s-init-thermal.cpp)
- [vl80s/src/vl80s-init-traction.cpp](../../vl80s/src/vl80s-init-traction.cpp)
- [vl80s/src/vl80s-nb418k6-thermal-output.cpp](../../vl80s/src/vl80s-nb418k6-thermal-output.cpp)
- [vl80s/src/vl80s-step-thermal.cpp](../../vl80s/src/vl80s-step-thermal.cpp)
- [vl80s/src/vl80s-step-traction-sme.cpp](../../vl80s/src/vl80s-step-traction-sme.cpp)
- [vl80s/src/vl80s-step-traction.cpp](../../vl80s/src/vl80s-step-traction.cpp)
- [vl80s/src/vl80s-thermal-output.cpp](../../vl80s/src/vl80s-thermal-output.cpp)
- [vl80s/src/vl80s-traction-output.cpp](../../vl80s/src/vl80s-traction-output.cpp)

## Карточки оборудования и алгоритмов

- [НБ-418К6 — электромагнитная модель, параметры, ослабление возбуждения и диагностика](traction-nb418k6.md) — SOURCE_REVIEWED; испытания OPEN.


[← Содержание](README.md)

- [НБ-418К6 — тепловая модель и износ](traction-nb418k6-thermal.md) — SOURCE_REVIEWED, испытания OPEN.

- [Тепловые модели ВУК, ПРА, РС, БТР](traction-thermal-apparatus.md) — SOURCE_REVIEWED.


## DOC-02b3 — НБ-418К6

Две SVG-схемы, четыре графика, автономный HTML расчёт заданных токов, потока, момента, ЭДС и потерь. Встроены в электромагнитную и тепловую карточки. Заводская сверка, динамическая проверка и браузерный просмотр OPEN. Код не изменён. См. вспомогательные машины ниже.


## DOC-02b4 — вспомогательные машины

Две функциональные SVG-схемы, четыре расчётных графика и HTML-стенд ФР/маслонасоса. Карточки ФР, насоса, МВ и МК дополнены. Заводская сверка, визуальный браузерный просмотр и динамические испытания OPEN. Код не изменён. См. [электрическую главу](02-electrical.md) и [пневматику](05-pneumatics.md).

## История технических решений

- [ТЭД, тепловые модели и вспомогательные машины — этапы, результаты и прежние задачи](history/traction.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Проверка происхождения исходников R5](history/recovery-r5-equipment.md#что-означает-историческое-восстановление-для-текущего-проекта): TRT, thermal-node, cooling-control и ФР совпадают с рабочим снимком; параметры модели не нормативные уставки.

[Сверка output и stepThermal в R5](history/recovery-r5-signals.md#выходы-независимая-статическая-сверка-406-каналов): неизменённые файлы 50 NB418 выходов и thermal integration; старый узел ted_thermal не второй тепловой интегратор.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): R5-RSCH-001/002 сверены с существующими карточками, старую очередь не возобновлять.

[История thermal XML R5](history/recovery-r5-config.md#конфиги-аппаратуры-model): совпадение четырёх тепловых XML, model/calibration отдельно от паспортных полей; runtime OPEN.

[Конфигурации ТЭД, ФР, МВ и маслонасоса R5](history/recovery-r5-build-equipment-config.md#неизменившиеся-xml--model-не-паспорт): точное совпадение XML с текущим SHA; детальные и lump thermal не суммировать.
