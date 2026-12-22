# Электрические аппараты и силовые цепи — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [02-electrical.md](../02-electrical.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b1

DOC-01b1: architecture and power circuit entry reviewed from vl80s.cpp, CMakeLists.txt, vl80s-step-power-circuit.cpp; diagrams and limitations documented. Next DOC-01b2: electrical apparatus cards. KLUB-05.6d4c3c remains pending.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b2a

DOC-01b2a: transformer, EKG and rectifier API/XML cards; formula and primary reference review OPEN. Next DOC-01b2b: implementation equations and remaining apparatus.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b2b1

DOC-01b2b1: EKG 39-state generated contact/voltage table and rectifier equations reviewed. Next transformer cpp and remaining apparatus. No runtime or factory validation.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b2b2

DOC-01b2b2: transformer electrical and eight-node thermal equations reviewed; limitations documented. Next DOC-01b2c: remaining power apparatus. No code change or runtime validation.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b2c

DOC-01b2c: pantograph, reactors, line contactor and PowerUnit source cards. PANTO-01/02 static defects documented; no fixes. Main switch implementation OPEN. Next DOC-01b2d: trace main switch and effective reactor configuration, then control circuits.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b2d

DOC-01b2d: GV ProtectiveDevice integration, LK permission, effective reactor XML and two-group traction path documented. Core GV internals and runtime OPEN. Next DOC-01b3: control circuits.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b1 — электрические аппараты

Добавлены пять SVG (четыре графика и контактная матрица), автономный HTML и иллюстрации трёх карточек. Источник — существующие SOURCE_REVIEWED формулы и 39 строк ЭКГ. Браузерный просмотр и заводская сверка OPEN. Код не изменён. Следующий этап DOC-02b2 — трансформатор, токоприёмник и коммутационные аппараты.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b2 — трансформатор, токоприёмник и коммутация

Добавлены три функциональные SVG-схемы и три расчётных графика, встроены в три карточки. Основа — ранее проверенные формулы и параметры. Графики не являются заводскими или runtime-измерениями. Проверка браузером OPEN. Код не изменён. Следующий этап DOC-02b3 — тяговые двигатели и тепловые модели.
