# Цепи управления

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для перечисленных карточек на указанных в них снимках; полный runtime и заводская сверка не подтверждены.

## Функциональная схема питания и щитков

![Распределение питания щитка 210 и цепей управления](diagrams/control/supply-routing.svg)

Дополнительные связи и точные обозначения проводов приведены в таблице ниже. Полнота заводских цепей и фактическая динамика OPEN.

## Навигация по исходникам

- [cfg/vehicles/vl80s/km-84.xml](../../cfg/vehicles/vl80s/km-84.xml)
- [cfg/vehicles/vl80s/mode-switch.xml](../../cfg/vehicles/vl80s/mode-switch.xml)
- [cfg/vehicles/vl80s/panel-1.xml](../../cfg/vehicles/vl80s/panel-1.xml)
- [cfg/vehicles/vl80s/shield-210.xml](../../cfg/vehicles/vl80s/shield-210.xml)
- [cfg/vehicles/vl80s/shield-215.xml](../../cfg/vehicles/vl80s/shield-215.xml)
- [cfg/vehicles/vl80s/shield-216.xml](../../cfg/vehicles/vl80s/shield-216.xml)
- [cfg/vehicles/vl80s/shield-223.xml](../../cfg/vehicles/vl80s/shield-223.xml)
- [cfg/vehicles/vl80s/shield-224.xml](../../cfg/vehicles/vl80s/shield-224.xml)
- [cfg/vehicles/vl80s/shield-225.xml](../../cfg/vehicles/vl80s/shield-225.xml)
- [cfg/vehicles/vl80s/shield-226.xml](../../cfg/vehicles/vl80s/shield-226.xml)
- [cfg/vehicles/vl80s/shield-227.xml](../../cfg/vehicles/vl80s/shield-227.xml)
- [cfg/vehicles/vl80s/shield-228.xml](../../cfg/vehicles/vl80s/shield-228.xml)
- [cfg/vehicles/vl80s/shield-229.xml](../../cfg/vehicles/vl80s/shield-229.xml)
- [vl80-equipment/include/km-84.h](../../vl80-equipment/include/km-84.h)
- [vl80-equipment/include/mode-switch.h](../../vl80-equipment/include/mode-switch.h)
- [vl80-equipment/include/panel-1.h](../../vl80-equipment/include/panel-1.h)
- [vl80-equipment/include/panel-2.h](../../vl80-equipment/include/panel-2.h)
- [vl80-equipment/include/panel-3.h](../../vl80-equipment/include/panel-3.h)
- [vl80-equipment/include/panel-4.h](../../vl80-equipment/include/panel-4.h)
- [vl80-equipment/include/panel-5.h](../../vl80-equipment/include/panel-5.h)
- [vl80-equipment/include/panel-6.h](../../vl80-equipment/include/panel-6.h)
- [vl80-equipment/include/panel-7.h](../../vl80-equipment/include/panel-7.h)
- [vl80-equipment/include/panel-8.h](../../vl80-equipment/include/panel-8.h)
- [vl80-equipment/include/panel-9.h](../../vl80-equipment/include/panel-9.h)
- [vl80-equipment/include/shield-210.h](../../vl80-equipment/include/shield-210.h)
- [vl80-equipment/include/shield-215.h](../../vl80-equipment/include/shield-215.h)
- [vl80-equipment/include/shield-216.h](../../vl80-equipment/include/shield-216.h)
- [vl80-equipment/include/shield-223.h](../../vl80-equipment/include/shield-223.h)
- [vl80-equipment/include/shield-224.h](../../vl80-equipment/include/shield-224.h)
- [vl80-equipment/include/shield-225.h](../../vl80-equipment/include/shield-225.h)
- [vl80-equipment/include/shield-226.h](../../vl80-equipment/include/shield-226.h)
- [vl80-equipment/include/shield-227.h](../../vl80-equipment/include/shield-227.h)
- [vl80-equipment/include/shield-228.h](../../vl80-equipment/include/shield-228.h)
- [vl80-equipment/include/shield-229.h](../../vl80-equipment/include/shield-229.h)
- [vl80-equipment/src/km-84-rrs110.cpp](../../vl80-equipment/src/km-84-rrs110.cpp)
- [vl80-equipment/src/km-84.cpp](../../vl80-equipment/src/km-84.cpp)
- [vl80-equipment/src/mode-switch.cpp](../../vl80-equipment/src/mode-switch.cpp)
- [vl80-equipment/src/panel-1.cpp](../../vl80-equipment/src/panel-1.cpp)
- [vl80-equipment/src/panel-2.cpp](../../vl80-equipment/src/panel-2.cpp)
- [vl80-equipment/src/panel-3.cpp](../../vl80-equipment/src/panel-3.cpp)
- [vl80-equipment/src/panel-4.cpp](../../vl80-equipment/src/panel-4.cpp)
- [vl80-equipment/src/panel-5.cpp](../../vl80-equipment/src/panel-5.cpp)
- [vl80-equipment/src/panel-6.cpp](../../vl80-equipment/src/panel-6.cpp)
- [vl80-equipment/src/panel-7.cpp](../../vl80-equipment/src/panel-7.cpp)
- [vl80-equipment/src/panel-8.cpp](../../vl80-equipment/src/panel-8.cpp)
- [vl80-equipment/src/panel-9.cpp](../../vl80-equipment/src/panel-9.cpp)
- [vl80-equipment/src/shield-210.cpp](../../vl80-equipment/src/shield-210.cpp)
- [vl80-equipment/src/shield-215.cpp](../../vl80-equipment/src/shield-215.cpp)
- [vl80-equipment/src/shield-216.cpp](../../vl80-equipment/src/shield-216.cpp)
- [vl80-equipment/src/shield-223.cpp](../../vl80-equipment/src/shield-223.cpp)
- [vl80-equipment/src/shield-224.cpp](../../vl80-equipment/src/shield-224.cpp)
- [vl80-equipment/src/shield-225.cpp](../../vl80-equipment/src/shield-225.cpp)
- [vl80-equipment/src/shield-226.cpp](../../vl80-equipment/src/shield-226.cpp)
- [vl80-equipment/src/shield-227.cpp](../../vl80-equipment/src/shield-227.cpp)
- [vl80-equipment/src/shield-228.cpp](../../vl80-equipment/src/shield-228.cpp)
- [vl80-equipment/src/shield-229.cpp](../../vl80-equipment/src/shield-229.cpp)
- [vl80s/src/vl80s-init-power-control-circuit.cpp](../../vl80s/src/vl80s-init-power-control-circuit.cpp)
- [vl80s/src/vl80s-step-controls.cpp](../../vl80s/src/vl80s-step-controls.cpp)
- [vl80s/src/vl80s-step-power-control-circuit.cpp](../../vl80s/src/vl80s-step-power-control-circuit.cpp)

## Карточки оборудования и алгоритмов

## Архитектура питания и межаппаратные связи — SOURCE_REVIEWED

[Порядок вычисления](../../vl80s/src/vl80s-step-power-control-circuit.cpp) · [Инициализация](../../vl80s/src/vl80s-init-power-control-circuit.cpp). База 703ea79e865f3ead6cf3d1bdd07191bf24173a22.

[АКБ и щиток 210](control-supply.md)

```mermaid
flowchart TD
 B[АКБ] --> S[210]
 T[ОСН трансформатора] --> S
 S --> A[215]
 S --> C[216]
 A --> D[223]
 A --> E[224]
 A --> F[225]
 C --> F
 A --> G[226]
 A --> H[227]
 E --> H
 S --> H
 A --> I[228 и 229]
 D --> K[КМ-84]
 A --> K
 D --> P[Панель 1]
 P --> Q[Панель 9]
 D --> Q
```

| Источник | Приёмник | Провода |
|---|---|---|
| 210 | 215 | N0,N119 |
| АКБ | 215 | N113 |
| 210 | 216 | N0 |
| 215 | 223 | N01,N02,N011 |
| 215 | 224 | N05,N09,N010,N014 |
| 215 | 225 | N012,N013,N014 |
| 216 | 225 | N033 |
| 215 | 226,227 | N010 |
| 224 | 227 | E18 |
| 210 | 227 | N66 |
| 215 | 228,229 | N014 |
| 223 | КМ | E1 через УБТ на N1; N88 |
| 215 | КМ | N03,N05 |
| 223/СМЕ | панель 1 | max(E16,SME_E30_IN) через ПВУ1 на E28_IN; SME_E35_IN на E35_IN |
| панель 1/СМЕ | панель 9 | max(E28_OUT,SME_E37_IN) на E37 |
| 223 | панель 9 | E16 |

Порядок: АКБ → 210 → 215 → 216 → 223…229 → КМ → панели 1…9. АКБ использует выходы 210 предыдущего шага; суммарная нагрузка 210 включает токи панелей, PowerUnit, КЭП6, ВЗ104, якоря и поля вспомогательного компрессора до их текущего обновления.

## Незавершённые связи

Принудительный ноль: 210 SME_E62/E66; 223 SME_E16/E17; 226 N512/N514; 227 N511/N513/N505/N101; КМ N306. Это 11 входов. При запрете реверсивки СМЕ КМ принудительно переводит три рукоятки в ноль и извлекает реверсивку. Это историческое описание DOC-01b3a. На техническом SHA 29d9c0b все 11 перечисленных входов по-прежнему явно получают 0.0. Но после миграции нативного IO в `stepPowerControlCircuit` указатель Device-клавиатуры передаётся как nullptr для щитков 210, 215/216, 223–229, КМ и панелей 1–9. Не использовать старый вывод о частичном отключении клавиатуры как текущий контракт. [Нативный тракт и владение](11-cockpit.md), [карта адресов](cockpit-address-map.md). Внутренние схемы — ниже.

[← Содержание](README.md)

## Внутренние схемы щитков

- [215 и 216 — автоматы](control-breakers.md)
- [223 и 224 — тумблеры, выходные провода и клавиатура](control-switchboards.md)

- [КМ-84 — развёртки трёх валов, блокировки и электрические выходы](control-km84.md)

- [Щитки 225–229 — освещение, вспомогательные машины, свисток, тифон и песок](control-shields-225-229.md)

- [Релейные панели 1–9 — реализованные цепи и заготовки](control-relay-panels.md)

- [Соответствие аппаратов и функциональных вычислителей](control-functional-map.md)

## История технических решений

- [Цепи управления и щитки — этапы, результаты и прежние задачи](history/control.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[История щитков R5](history/recovery-r5-equipment.md#что-означает-историческое-восстановление-для-текущего-проекта): щиток 225 — E57 теперь TIFON, не SVISTOK; 228 — внешний ввод приоритетен. Исторические blob не заменяют текущий native control.

[Историческая сверка девяти панелей R5](history/recovery-r5-signals.md#панели-адаптер-км-и-совместимость): 9/9 совпадают с рабочим снимком, пустые методы не означают реализацию реальной панели.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): 54 стартовые записи в шести XML, 210, отличие R5 57 от актуальных 60+20.

[Историческая сверка заголовков щитков](history/recovery-r5-shield-headers.md) — 66 enum-слотов/65 XML-записей девяти щитков; VA7 щитка215 объявлен и озвучен, отдельного электрического выхода в preStep нет. Номер XML локален, не ControlID. Реальное назначение — отдельный справочник.

[Происхождение цепей ТП/ГВ, панелей 1 и 9](history/recovery-r5-pantograph-origin.md#историческая-последовательность--до-r5): исторические формулы E37/E28/N125/E30 сохранены, ПР-179 — заготовка, не реализованный аппарат.

[Историческое появление тумблера вспомогательного компрессора](history/pre-r5-aux-compressor.md#последовательность): щиток227 слот6, N66→N67, KEY_0→KEY_8. В действующем native тракте отдельно проверять ControlID, не переносить исторический способ управления как актуальный.

[Происхождение 226/227/228/229, панелей1–9 и шести нулевых входов](history/pre-r5-shields-dc-brake.md#щитки--от-деклараций-к-электрическим-выходам). 14/14 исходных заголовков и cpp панелей2–8 совпадают с текущими. Наличие класса не доказывает всю цепь.

**[CTRL-216-01 — выход за границы output_wire](control-breakers.md#ctrl-216-01--выход-за-границы-output_wire)**: при step 216 текущий vector size1, preStep пишет 0..4. Статически подтверждённая ошибка, runtime NOT_RUN. До PRE-02 нужен отдельный regression по согласованному исправлению. [Происхождение РЩ/215/216/223–225](history/pre-r5-supply-km84.md).

[Историческое происхождение питания, тормозов и сигналов](history/pre-r5-brakes-control-origin.md) — от каркаса ElectricModule и VA215 к регулятору РЩ210. Текущий K_rect=.18 из default, 2Р только управляет N116; альтернативный режим OPEN.
