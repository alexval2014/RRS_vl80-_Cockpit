# Коммутационные аппараты

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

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

## Главный выключатель — OPEN

[XML](../../cfg/vehicles/vl80s/main-switch.xml): Order=1, SubStepNum=1, Solver=euler. Локальная реализация main-switch.cpp в дереве не найдена; необходимо установить точный класс/модуль ядра RRS и его интеграцию. Не выводить алгоритм из XML.
