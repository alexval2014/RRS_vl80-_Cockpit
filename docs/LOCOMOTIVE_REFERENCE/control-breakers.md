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
