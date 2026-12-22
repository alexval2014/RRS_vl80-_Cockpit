# Цепи управления и щитки — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [03-control.md](../03-control.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3a

DOC-01b3a: control supply and inter-apparatus wire map, 11 zero placeholders, K_rect XML not read by Shield_210::load_config. Next DOC-01b3b: shields 215/216/223/224 and KM. No code change.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3b1

DOC-01b3b1: shields 215/216/223/224 source wire tables and keyboard behavior. Next DOC-01b3b2: KM-84 implementation and configuration. Runtime OPEN; documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3b2

DOC-01b3b2: KM84 all 23 contact rows, 19 output equations, interlocks and absolute brake axis documented. Static gaps recorded; no code changes. Next DOC-01b3c: shields 225–229 and panels.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3c1

DOC-01b3c1: shields 225–229, 27 wire equations extracted from source; keyboard and execution phase gaps recorded. Next DOC-01b3c2: relay panels 1–9. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3c2

DOC-01b3c2: all nine panel CPP reviewed, 1/9 partial, 2–8 stubs; K119/K248 and missing E13 documented. Next DOC-01b3c3: panel headers 2–8 and consumer/alternative logic trace. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b3c3

DOC-01b3c3: panel headers 2–8 verified stubs; auxiliary functional mapping, direct tumbler command power dependency gap, K135/K248 consumers and OSN load approximation documented. Next DOC-01b4a: traction motor source and XML. Documentation only; runtime OPEN.
