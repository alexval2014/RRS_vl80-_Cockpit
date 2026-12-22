# ТЭД, тепловые модели и вспомогательные машины — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [04-traction.md](../04-traction.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4a

DOC-01b4a: local DCMotor electromagnetic equations, XML precedence, four field stages, cold/hot steady ratios, motor output and upstream Device Euler/preStep discrepancy documented (NB-MOTOR-01–05). No code change; actual SDK, factory and runtime OPEN. Next DOC-01b4b: detailed five-node thermal/brush/collector model and cooling.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4b

DOC-01b4b: five-node NB-418K6 thermal equations, cooling routing, brush/collector wear and diagnostics documented; NB-THERM-01–05 OPEN. Documentation only. Next DOC-01b4c: remaining thermal apparatus and protection consumers.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4c

DOC-01b4c: apparatus thermal model documented, THERM-01–06 OPEN (legacy TED outputs, outlet estimate, aggregate scope, interlocks, aftercool, validation). Next DOC-01b4d: auxiliary machines and thermal relay consumers. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4d1

DOC-01b4d1: phase splitter, auxiliary bus, fan latches and OSN equivalent documented; AUX-01–05 OPEN. Next DOC-01b4d2: oil pump and TRT/control interlocks. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4d2

DOC-01b4d2: oil pump, TRT153/155, K133/R247 equations and interlocks documented; PUMP-01–06 OPEN. Next DOC-01b4d3: motor fans and compressor, auxiliary protection outputs. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b4d3

DOC-01b4d3: RRS ACMotorFan/ACMotorCompressor and local KB-1V, auxiliary SME documented. AUX-MOTOR-01–05 OPEN. Next DOC-01b5a: pneumatic supply, reservoirs and pressure regulation. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b3 — НБ-418К6

Две SVG-схемы, четыре графика, автономный HTML расчёт заданных токов, потока, момента, ЭДС и потерь. Встроены в электромагнитную и тепловую карточки. Заводская сверка, динамическая проверка и браузерный просмотр OPEN. Код не изменён. Следующий этап DOC-02b4 — вспомогательные машины и охлаждение.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b4 — вспомогательные машины

Две функциональные SVG-схемы, четыре расчётных графика и HTML-стенд ФР/маслонасоса. Карточки ФР, насоса, МВ и МК дополнены. Заводская сверка, визуальный браузерный просмотр и динамические испытания OPEN. Код не изменён. Следующий этап DOC-02b5 — пневматические и тормозные схемы.
