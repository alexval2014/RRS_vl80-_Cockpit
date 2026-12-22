# Щитки 225–229 — SOURCE_REVIEWED

[Цепи управления](03-control.md) · [Оглавление](README.md)

База 25779459500c8094112cde5ff03e9991720a4b19. [225 CPP](../../vl80-equipment/src/shield-225.cpp) · [226 CPP](../../vl80-equipment/src/shield-226.cpp) · [227 CPP](../../vl80-equipment/src/shield-227.cpp) · [228 CPP](../../vl80-equipment/src/shield-228.cpp) · [229 CPP](../../vl80-equipment/src/shield-229.cpp).

Uout=Uin*state(tumbler). Таблица автоматически извлечена из присваиваний C++ (27 строк). Строка E57 щитка 225 актуализирована на 111edbf; остальные строки — базовая инвентаризация.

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
| 225 | N014 | E57 | TUMBLER_TIFON |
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

225,228,229 вычисляют выходы в preStep; 226,227 — в ode_system, preStep пуст. Проверить порядок вызова интегратора ElectricModule, не считать эквивалентность доказанной. 225/226/229 клавиатурное управление пустое; 227 Shift+8 включает вспомогательный компрессор, 8 выключает; 228 Space/B/Delete — моментные свисток/тифон/песок. В исторической базе 228 не проверял external_control; в текущем [shield-228.cpp](../../vl80-equipment/src/shield-228.cpp) установлен ранний return при external_control, аналогично [225](../../vl80-equipment/src/shield-225.cpp). Проверка арбитража на живом RRS отдельно. Все пять загрузчиков читают Tumbler Number/InitState; явной проверки отрицательного индекса нет.

## OPEN

- Заводская сверка независимых проводов N178/E57 и реальные реакции аппаратуры остаются OPEN; прежняя ошибка 225 исправлена в C++.
- 226 N512/N514, 227 N101/N511/N513/N505 принудительно нулевые в вызывающем коде. Проверить отдельный нормализованный тракт вспомогательных машин, не считать машины неработоспособными только по этому признаку.
- Объединение E36 щитков 228/229 подтверждено в текущем исходнике; трение/масса песка, физическая подача и живое поведение отдельно.
- Фактические XML состояния, внешние setters, заводская сверка и runtime OPEN.


## Свисток, тифон и песок: от щитка к устройству

- M01-I02: [e3477f4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e3477f479ee87405b23161a1e3168f90e252b1a5) — изолированный CTest с реальным Shield_228 и двойниками ElectricModule/Trigger. [50640345813](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50640345813) SUCCESS, проверены 8 комбинаций трёх кнопок, отключение/восстановление питания N014, удержание/отпускание, неверный индекс, внешний режим. Это не тест штатного планировщика RRS или TrainHorn.
- В 225 прежнее ошибочное E57 от TUMBLER_SVISTOK исправлено в [c937c23](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c937c238247e799cc3db9b2c90e5606b109144e9); текущий N178 — TUMBLER_SVISTOK, E57 — TUMBLER_TIFON. [stepControls](../../vl80s/src/vl80s-step-controls.cpp) отдельно применяет кнопки щитка 228 и тумблеры 225, не подменяя питание.
- [stepPneumoSupply](../../vl80s/src/vl80s-step-pneumo-supply.cpp) подаёт N178(228 OR 225) на TrainHorn::setSvistokOn, E57(228 OR 225) на setTifonOn, E36(228 OR 229) на SandingSystem::setSandDeliveryOn. Давление ГР вводится в устройства, их собственный расход суммируется в FL_flow. [Выходы звука](../../vl80s/src/vl80s-sounds.cpp) используют аппаратные состояния (201/202/241 legacy); это не подтверждение аудиобанка, адгезии или динамики SDK.

Сверено по источникам HEAD 111edbfba4f0685d23c362ee1e95803169f427fa. [История маршрутизации I02](history/inputs.md) · [звуки](13-sound.md). Не возвращать старый дефект в очередь и не повышать формальную приёмку.
