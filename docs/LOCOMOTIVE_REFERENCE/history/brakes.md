# Пневматика и тормоза: исследование устройств — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [05-pneumatics.md](../05-pneumatics.md) · [06-brakes.md](../06-brakes.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5a

DOC-01b5a: reservoirs, pressure regulator and FL balance documented; PN-SUP-01–04 OPEN. Next DOC-01b5b: control pneumatic circuit, PVU1/7, KEP6 and VZ. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5b

DOC-01b5b: pneumatic control circuit, PVU settings, reducer, shutoff and electrovalves documented; PN-CTRL-01–05 OPEN. Next DOC-01b5c: driver's brake valve 395. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5c

DOC-01b5c: krm395 seven positions, XML, flow equations and UBT coupling documented; BR395-01–05 OPEN. Next DOC-01b5d: loco brake valve 254. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5d

DOC-01b5d: kvt254 equations, controls, impulse line and UBT coupling documented; BR254-01–05 OPEN. Next DOC-01b5e: brake lock 367. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5e

DOC-01b5e: UBT367M states, flow routing, pressure lock and traction integration documented; UBT-01–05 OPEN. Next DOC-01b5f: air distributor, brake cylinders and pressure relay. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5f1

DOC-01b5f1: brake mechanics, BC splitter, RD304, local VR483 wiring and initial pressures documented; BRMECH-01–05 OPEN. Next DOC-01b5f2: internal VR483 model. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5f2

DOC-01b5f2: VR483 internal equations, all coefficients and algebraic flow balance documented; VR483-01–04 OPEN. Next DOC-01b5g: inter-section pneumatic connections. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5g

DOC-01b5g: seven hose/cock pairs, four lines, initialization and local flow routing documented. Upstream geometry API differs from local legacy calls; PN-SME-01–04 OPEN. Next DOC-01b5h: pneumatic/rheostatic brake interaction. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b5h

DOC-01b5h: brake interaction thresholds, latch, flows, SME and diagnostics documented; BI-01–05 OPEN. Next DOC-01b6: detailed rheostatic power circuit and BURT reference. Documentation only; KLUB-05.6d4c3c remains pending.

<!-- Источник: CURRENT_CONTEXT.md -->
## DOC-02b5 — пневматика и тормоза

Подготовлены две функциональные SVG-блок-схемы, четыре аналитических SVG-графика и автономный HTML-стенд резервуаров, крана 254, УР 395 и ВУП1/ВУП2. Обновлены оглавление, разделы 05/06, четыре профильные карточки и VISUAL_STANDARD. Исходные технические статусы не повышены; визуальный браузерный просмотр, версия SDK, полная сборка RRS, интегральные испытания и заводская сверка OPEN. Риск BI-02 остаётся OPEN. Программный код не изменён. Далее DOC-02b6: межсекционная пневматика, цепи управления и индикация. KLUB-05.6d4c3c OPEN.

<!-- Источник: NEXT_TASK.md -->
## DOC-02b5

Пневматические схемы и стенд добавлены; см. CURRENT_CONTEXT.md.
