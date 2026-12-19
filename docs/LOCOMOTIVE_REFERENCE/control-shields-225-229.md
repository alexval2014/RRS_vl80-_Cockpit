# Щитки 225–229 — SOURCE_REVIEWED

[Цепи управления](03-control.md) · [Оглавление](README.md)

База 25779459500c8094112cde5ff03e9991720a4b19. [225 CPP](../../vl80-equipment/src/shield-225.cpp) · [226 CPP](../../vl80-equipment/src/shield-226.cpp) · [227 CPP](../../vl80-equipment/src/shield-227.cpp) · [228 CPP](../../vl80-equipment/src/shield-228.cpp) · [229 CPP](../../vl80-equipment/src/shield-229.cpp).

Uout=Uin*state(tumbler). Таблица автоматически извлечена из присваиваний C++ (27 строк).

| Щиток | Вход | Выход | Тумблер |
|---|---|---|---|
| 225 | N012 | N153 | TUMBLER_TAILLIGHT_RIGHT |
| 225 | N012 | N154 | TUMBLER_TAILLIGHT_LEFT |
| 225 | N013 | N155 | TUMBLER_GAUGES_LIGHT |
| 225 | N033 | N453 | TUMBLER_BOGIE_LIGHT |
| 225 | N013 | N163 | TUMBLER_CAB_LIGHT_HIGH |
| 225 | N013 | N164 | TUMBLER_CAB_LIGHT_LOW |
| 225 | N013 | N160 | TUMBLER_CAB_HEAT_2 |
| 225 | N013 | N161 | TUMBLER_CAB_HEAT_3 |
| 225 | N014 | N178 | TUMBLER_SVISTOK |
| 225 | N014 | E57 | TUMBLER_SVISTOK |
| 225 | N013 | N139 | TUMBLER_DOCS_LIGHT1 |
| 225 | N013 | N159 | TUMBLER_DOCS_LIGHT2 |
| 225 | N013 | N145 | TUMBLER_GREEN_LIGHT |
| 226 | N010 | N104 | TUMBLER_COMPRESSOR |
| 226 | N512 | N128 | TUMBLER_FAN2 |
| 226 | N514 | N132 | TUMBLER_FAN4 |
| 227 | E18 | N169 | TUMBLER_WITHOUT_PHASE_SPLITTER |
| 227 | N101 | N103 | TUMBLER_PHASE_SPLITTER |
| 227 | N511 | N127 | TUMBLER_FAN1 |
| 227 | N513 | N131 | TUMBLER_FAN3 |
| 227 | N505 | N121 | TUMBLER_OILPUMP |
| 227 | N010 | N426 | TUMBLER_LOW_OIL_TEMPERATURE |
| 227 | N66 | N67 | TUMBLER_AUX_COMPRESSOR |
| 228 | N014 | N178 | TUMBLER_SVISTOK |
| 228 | N014 | E57 | TUMBLER_TIFON |
| 228 | N014 | E36 | TUMBLER_SAND |
| 229 | N014 | E36 | TUMBLER_SAND |

## Особенности исполнения

225,228,229 вычисляют выходы в preStep; 226,227 — в ode_system, preStep пуст. Проверить порядок вызова интегратора ElectricModule, не считать эквивалентность доказанной. 225/226/229 клавиатурное управление пустое; 227 Shift+8 включает вспомогательный компрессор, 8 выключает; 228 Space/B/Delete — моментные свисток/тифон/песок. 228 не проверяет external_control или nullptr в собственном обработчике; проверить базовый getKeyState и арбитраж внешнего пульта. Все пять загрузчиков читают Tumbler Number/InitState; явной проверки отрицательного индекса нет.

## OPEN

- 225 N178 и E57 связаны с SVISTOK, тогда как 228 E57 связан с TIFON. Сверить заводскую схему и потребителей.
- 226 N512/N514, 227 N101/N511/N513/N505 принудительно нулевые в вызывающем коде. Проверить отдельный нормализованный тракт вспомогательных машин, не считать машины неработоспособными только по этому признаку.
- 228 и 229 оба формируют E36; проверить объединение у потребителя.
- Фактические XML состояния, внешние setters, заводская сверка и runtime OPEN.
