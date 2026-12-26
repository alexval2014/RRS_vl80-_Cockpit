# Щитки 215 и 216

[Цепи управления](03-control.md) · [Оглавление](README.md)

SOURCE_REVIEWED, база e2bd33f0390883b4e785b5f51667d50a83e72ebd. [215 CPP](../../vl80-equipment/src/shield-215.cpp) · [216 CPP](../../vl80-equipment/src/shield-216.cpp) · [215 XML](../../cfg/vehicles/vl80s/shield-215.xml) · [216 XML](../../cfg/vehicles/vl80s/shield-216.xml).

Uout=Uin*state(VA). Таблица 215:

| VA | Вход | Выход |
|---|---|---|
| 1 | N0 | N01 |
| 2 | N0 | N02 |
| 3 | N0 | N03 |
| 4 | N0 | N04 |
| 5 | N0 | N05 |
| 6 | N119 | N122 |
| 8 | N113 | E94 |
| 9 | N0 | N09 |
| 10 | N0 | N010 |
| 11 | N0 | N011 |
| 12 | N0 | N012 |
| 13 | N0 | N013 |
| 14 | N0 | N014 |

Таблица 216:

| VA | Вход | Выход |
|---|---|---|
| 32 | N0 | N032 |
| 33 | N0 | N033 |
| 34 | N0 | N034 |
| 35 | N0 | N035 |
| 36 | N0 | N036 |

load_config читает AZV Number/InitState. Проверяется верхняя граница индекса; отрицательный индекс отдельно не проверяется. stepKeysControl и ode_system пусты. Собственного расчёта токовой защиты нет. Внешние setters и фактические начальные состояния требуют сверки. Runtime OPEN.

## CTRL-216-01 — выход за границы output_wire

**MODEL / SOURCE_REVIEWED — подтверждено статически на 64060ffc3f1180cd02525522b329ea6f6d5f441a.** Приоритет P0-кандидат для PRE-02, runtime NOT_RUN. Источник ошибки — исходное введение щитка [7ee1808](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/7ee18088086df56cdaef2090b62f7c268f19cfed), CPP blob 3b6fa9dad87aec13d8638af859f748e158de319a одинаков с текущим. Не неисправность реального автомата и не предлагаемая модификация локомотива.

1. [vl80s/include/vl80s.h](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/include/vl80s.h) L324–325 создаёт Shield_216(INPUTS_NUM, OUTPUTS_NUM), [vl80-equipment/include/shield-216.h](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80-equipment/include/shield-216.h) enum 1/5, N032=0…N036=4.
2. [vl80-equipment/src/shield-216.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80-equipment/src/shield-216.cpp) L6–12: конструктор принимает размеры, но пуст и **не вызывает** ElectricModule(input_wires_num, output_wires_num, parent). Базовый default [vl80-equipment/include/electric-module.h](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80-equipment/include/electric-module.h) 1/1; [vl80-equipment/src/electric-module.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80-equipment/src/electric-module.cpp) L6–18 resize этих векторов ровно на переданные размеры. Поэтому actual output_wire.size()==1. init/read_config выставляет только AZV, не resize. CPP всех 10 щитков210/215/216/223–229 проверены: остальные 9 передают размеры в base, этот единственный пропуск.
3. [vl80-equipment/src/shield-216.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80-equipment/src/shield-216.cpp) L25–42 безусловно пишет output_wire[0..4] через operator[]. Записи 1..4 за size=1 — undefined behavior C++, потенциальная порча памяти. Проверка bounds лишь в публичных getOutputVoltage/setInputVoltage, не внутри preStep. Даже Uin=0 не избегает записи.
4. [vl80s/src/vl80s-step-power-control-circuit.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s-step-power-control-circuit.cpp) L52–54 вызывает step постоянно, N033 читается для 225 L77. ElectricModule::step вызывает Device::step, в [прикреплённой версии SDK RRS](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/device.cpp#L41-L50) preStep(y,t) первый безусловный шаг, так что недостижимость preStep не оправдывает пропуск. Getter N033 при size1 возвращает0, **не защищает предыдущие записи**. 

PROPOSAL / NOT_IMPLEMENTED: передать размеры и parent конструктору ElectricModule в Shield_216, как во всех других щитках; не менять схему, XML, ID, либо цепи или физику. Отдельный smoke test в штатном SDK/ASan или debug bounds: создать 1/5, загрузить штатные AZV all1, подать условные 50 В на N0, step и проверить все N032–036=50; создать отдельный тестовый профиль AZV с одним InitState=0 и проверить только соответствующий выход=0 (штатный XML не менять). Точные значения в тесте условны, не реальные уставки. Повторить PRE-01/02 после исправления с отдельной проверкой N033→225. Не выполнено, программный код не менялся. CI compile PASS не обнаруживает такой дефект, фактическое падение симулятора не установлено. 

[Исторический журнал](history/pre-r5-supply-km84.md).
