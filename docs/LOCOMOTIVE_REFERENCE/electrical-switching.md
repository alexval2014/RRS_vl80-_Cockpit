# Коммутационные аппараты

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

![Цепь разрешения](diagrams/electrical/switching.svg)

Внутренняя динамика ProtectiveDevice не исследована; показаны только подтверждённые внешние связи.

SOURCE_REVIEWED для ЛК и PowerUnit, база 5332735f86a25c9765c2f9fd558b5fc218d51f20.

## Линейный контактор

[CPP](../../vl80-equipment/src/vl80-line-contactor.cpp) · [H](../../vl80-equipment/include/vl80-line-contactor.h).

| Условие в порядке приоритета | Результат |
|---|---|
| FAULT_FAIL_OPEN | Разомкнут |
| FAULT_WELDED_CLOSED | Замкнут |
| Нет request_on | Разомкнут |
| Уже замкнут и request_on | Сохраняет состояние |
| Разомкнут, request_on и reclose_allowed | Замыкается |
| Иначе | Остаётся разомкнут |

Задержка и динамика катушки отсутствуют. reclose_allowed разрешает повторное включение, но не отключает уже включённый ЛК.

## PowerUnit

[CPP](../../vl80-equipment/src/power-unit.cpp). N43=E15*S19; N44=N43*S20. S19/S20 читаются из конфигурации, stepKeysControl пуст. Это блок цепей управления, не модель ГВ.

## Главный выключатель — конфигурация, внутренняя динамика OPEN

[XML](../../cfg/vehicles/vl80s/main-switch.xml): Order=1, SubStepNum=1, Solver=euler. Локальная реализация main-switch.cpp в дереве не найдена; класс и его внешняя интеграция установлены в следующем подразделе. Внутренний алгоритм и динамика остаются OPEN. Не выводить алгоритм из XML.

## ГВ: интеграция SOURCE_REVIEWED

[Инициализация](../../vl80s/src/vl80s-init-traction.cpp): new ProtectiveDevice(), read_config("main-switch", custom_cfg_dir). [Тяговый шаг](../../vl80s/src/vl80s-step-traction.cpp): setU_in(pantograph voltage), setState(GV command && !failed_to_close), setReturn(return command), setHoldingCoilState(GV command && traction_cmd_enable && protection_chain_ok), step(t,dt). getU_out питает трансформатор. Внутренний алгоритм ProtectiveDevice ядра RRS остаётся OPEN; не считать интеграцию доказательством динамики ГВ.

## ЛК51–54: цепь разрешения

Общие условия: traction_cmd_enable, ГВ включён, давление ТМ >0.30 МПа, safetyTractionAllowed(), ненулевое направление, КМ не ноль, разрешение масляного контура и цепь защит. ЛК51/52 дополнительно fan_command МВ3; ЛК53/54 — МВ4. Повторное включение — isLKAllowed() ЭКГ. Используются команды вентиляторов, не измеренный расход воздуха. Порядок: ЛК до шага ЭКГ. Проверка переходных процессов OPEN.
