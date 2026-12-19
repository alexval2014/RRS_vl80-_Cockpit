# Релейные панели 1–9

[Цепи управления](03-control.md) · [Оглавление](README.md)

SOURCE_REVIEWED (CPP всех девяти панелей, H панелей 1/9), база c7e4abb5b507bcb33be491fd10a4f1914f7801b7.

| Панель | Исходник | Реализация |
|---|---|---|
| 1 | [CPP](../../vl80-equipment/src/panel-1.cpp) | S126, два выхода; K119 только init |
| 2 | [CPP](../../vl80-equipment/src/panel-2.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 3 | [CPP](../../vl80-equipment/src/panel-3.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 4 | [CPP](../../vl80-equipment/src/panel-4.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 5 | [CPP](../../vl80-equipment/src/panel-5.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 6 | [CPP](../../vl80-equipment/src/panel-6.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 7 | [CPP](../../vl80-equipment/src/panel-7.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 8 | [CPP](../../vl80-equipment/src/panel-8.cpp) | Заготовка; пустые preStep/ode_system/init/load_config |
| 9 | [CPP](../../vl80-equipment/src/panel-9.cpp) | K248, два выхода и ток |

## Панель 1

E35_OUT=E28_IN*S126; E28_OUT=E35_IN*S126. S126 читается из XML, default false. K119 загружает mk-69, три контакта исходно разомкнуты, катушка не питается и step реле не вызывается в данном CPP.

[Заголовок](../../vl80-equipment/include/panel-1.h) содержит следующие декларации (не реализованные цепи):

| Реле | Назначение по комментарию | Контакты |
|---|---|---|
| K160 | ТРПШ | C12–C111, C12–C112 |
| K159 | 2 печи | C219–C2 |
| K134 | 3 печи | C2–C218 |
| K119 | Пуск фазоращепителя | N107–N103, C101–C130, C302–C303 |
| K113 | Перегрузка вспомогательных цепей | N75–N76 |
| K125 | Фазоращепитель | N471–N404, N179–N170, N100–Э18, N103–NТ107 |
| K124 | Компрессор | N010–N146, N106–N110 |
| K127 | МВ1 | N475–N404, N104–N490, N467–N010 |
| K128 | МВ2 | N477–N404, N490–N104, N010–N468, N359–N363 |
| K129 | МВ3 | N479–N403, N496–N010, N439–N495, N13–N15 |
| K130 | МВ4 | N481–N403, N010–N470, N495–N439, N14–N16 |

## Панель 9

[H](../../vl80-equipment/include/panel-9.h). K248 питается E37, два исходно разомкнутых контакта. N125=E16*K248_E16_N125; N68=E13*K248_E13_N68; Icc=K248.getCurrent(). ElectricModule::step выполняется до обновления катушки, поэтому выходы используют предыдущее состояние контактов. E13 не подводится в вызывающем коде. [mk-69 XML](../../cfg/vehicles/vl80s/mk-69.xml): U_nom=50 В, R=48 Ом, T=0.1 с, level_off=0.6, level_on=0.7, Euler, один подшаг. Внутренний алгоритм Relay ядра OPEN.

## Связи

[Вызывающий код](../../vl80s/src/vl80s-step-power-control-circuit.cpp): E28_IN=U_E38*PVU1; E35_IN=SME_E35_IN заднего соединителя; E37=max(SME_E37_IN, E28_OUT); E16 от 223. Панели 2–8 вызываются, но их CPP не реализуют цепей. Токи всех девяти панелей включены в суммарную нагрузку 210 до обновления панелей.

## OPEN

Не считать декларации реле доказательством работы. Проверить заголовки панелей 2–8, заводские схемы, потребителей N125/N68 и альтернативные нормализованные вычислители тяги/РТ/вспомогательных машин. Не заменять работающие вычислители пустыми релейными моделями. Runtime OPEN.
