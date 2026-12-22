# Приборы безопасности

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Навигация по исходникам

- [cfg/vehicles/vl80s/3SL-2M.xml](../../cfg/vehicles/vl80s/3SL-2M.xml)
- [vl80-equipment/include/vl80-safety-device.h](../../vl80-equipment/include/vl80-safety-device.h)
- [vl80-equipment/include/vl80-sl2m.h](../../vl80-equipment/include/vl80-sl2m.h)
- [vl80-equipment/src/vl80-safety-device.cpp](../../vl80-equipment/src/vl80-safety-device.cpp)
- [vl80-equipment/src/vl80-sl2m.cpp](../../vl80-equipment/src/vl80-sl2m.cpp)
- [vl80s/src/vl80s-init-safety-devices.cpp](../../vl80s/src/vl80s-init-safety-devices.cpp)
- [vl80s/src/vl80s-safety-output.cpp](../../vl80s/src/vl80s-safety-output.cpp)
- [vl80s/src/vl80s-step-safety-devices.cpp](../../vl80s/src/vl80s-step-safety-devices.cpp)

## STD-03d2 — публикации безопасности (историческая сверка)

На [527ab46](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/527ab4676c5fc18bad7ef4bffb8d62de2d93bdb5) в [аудите writers](../RRS_STD_03D_WRITER_AUDIT_RU.md) подтверждены общие getters пяти ламп legacy 62,61,64,63,60 ↔ OUT 504..508, PSS legacy 50/51 ↔ OUT 509, кнопки бдительности legacy 4/5/6 ↔ OUT 517/518/519. OUT 510/511 — наличие/положение ключа ЭПК; 512..516 — питание, свисток, аварийный контакт, два расхода, не подменять одним битом. ФР legacy 48 берётся из isReady, ТР 57 — инверсия interlock, РП 53 — OR четырёх, РЗ/РКЗ 55 — ground trip; ВУ 58/59 — БРД, не вентиляторы. Это статические публикации на SHA аудита, не динамическая проверка защит. Сопоставление полярности ламп ЭП1м и КЛУБ не завершено. См. [КЛУБ](10-klub.md).

## Карточки оборудования и алгоритмов

OPEN — заполнить по исходникам и первичным техническим материалам. Не считать наличие файла доказательством реализации или приемки.

[← Содержание](README.md)

## История технических решений

- [КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт — этапы, результаты и прежние задачи](history/klub.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.
