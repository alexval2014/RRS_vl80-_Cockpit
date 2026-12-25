# Электрические цепи

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для перечисленных карточек на указанных в них снимках; полный runtime и заводская сверка не подтверждены.

## Навигация по исходникам

- [cfg/vehicles/vl80s/ekg-8zh.xml](../../cfg/vehicles/vl80s/ekg-8zh.xml)
- [cfg/vehicles/vl80s/main-switch.xml](../../cfg/vehicles/vl80s/main-switch.xml)
- [cfg/vehicles/vl80s/pantograph.xml](../../cfg/vehicles/vl80s/pantograph.xml)
- [cfg/vehicles/vl80s/trac-transformer-vl80s.xml](../../cfg/vehicles/vl80s/trac-transformer-vl80s.xml)
- [vl80-equipment/include/pantograph_new.h](../../vl80-equipment/include/pantograph_new.h)
- [vl80-equipment/include/vl80-ekg-8zh.h](../../vl80-equipment/include/vl80-ekg-8zh.h)
- [vl80-equipment/include/vl80-rectifier.h](../../vl80-equipment/include/vl80-rectifier.h)
- [vl80-equipment/include/vl80-smoothing-reactor.h](../../vl80-equipment/include/vl80-smoothing-reactor.h)
- [vl80-equipment/include/vl80-trac-transformer.h](../../vl80-equipment/include/vl80-trac-transformer.h)
- [vl80-equipment/include/vl80-transformer-cooling-control.h](../../vl80-equipment/include/vl80-transformer-cooling-control.h)
- [vl80-equipment/include/vl80-transition-reactor.h](../../vl80-equipment/include/vl80-transition-reactor.h)
- [vl80-equipment/src/pantograph_new.cpp](../../vl80-equipment/src/pantograph_new.cpp)
- [vl80-equipment/src/vl80-ekg-8zh.cpp](../../vl80-equipment/src/vl80-ekg-8zh.cpp)
- [vl80-equipment/src/vl80-rectifier.cpp](../../vl80-equipment/src/vl80-rectifier.cpp)
- [vl80-equipment/src/vl80-smoothing-reactor.cpp](../../vl80-equipment/src/vl80-smoothing-reactor.cpp)
- [vl80-equipment/src/vl80-trac-transformer.cpp](../../vl80-equipment/src/vl80-trac-transformer.cpp)
- [vl80-equipment/src/vl80-transformer-cooling-control.cpp](../../vl80-equipment/src/vl80-transformer-cooling-control.cpp)
- [vl80-equipment/src/vl80-transition-reactor.cpp](../../vl80-equipment/src/vl80-transition-reactor.cpp)
- [vl80s/src/vl80s-ekg-commutation-output.cpp](../../vl80s/src/vl80s-ekg-commutation-output.cpp)
- [vl80s/src/vl80s-init-power-circuit.cpp](../../vl80s/src/vl80s-init-power-circuit.cpp)
- [vl80s/src/vl80s-step-power-circuit.cpp](../../vl80s/src/vl80s-step-power-circuit.cpp)
- [vl80s/src/vl80s-transformer-cooling-output.cpp](../../vl80s/src/vl80s-transformer-cooling-output.cpp)
- [vl80s/src/vl80s-transformer-output.cpp](../../vl80s/src/vl80s-transformer-output.cpp)

## Карточки оборудования и алгоритмов

### Вход питания — SOURCE_REVIEWED

[stepPowerCircuit](../../vl80s/src/vl80s-step-power-circuit.cpp) пока принудительно задаёт пантографу link(), высоту провода 6.56, напряжение 25000 В и частоту 50 Гц. Это временная модель, не питание от инфраструктуры маршрута. Единица 6.56 — метры по объявлению INPUT_WIRE_HEIGHT и setWireHeight в [Pantograph_new](../../vl80-equipment/include/pantograph_new.h), совпавшему с R5.

Пневмопривод пантографа получает давление от valve_kep6. Затем силовые блоки получают E15 как максимум локального выхода щитка 223 и входа SME_E15_IN заднего соединителя.

```mermaid
flowchart TD
 A[Временный источник 25 кВ 50 Гц] --> B[Пантограф]
 P[Клапан КЭП6] --> B
 C[Щиток 223 E15] --> M[max]
 D[СМЕ E15 IN] --> M
 M --> E[PowerUnit E15]
 E --> F[Модель отказов]
 F --> G[Тяговая схема]
 G --> H[Вспомогательные машины]
 H --> I[Тепловые модели]
```

Это порядок программных вызовов, не принципиальная электрическая схема. Карточки ЭКГ, ГВ (внешние связи), трансформатора и выпрямителей доступны ниже; их внутренние модели и пределы проверки описаны отдельно. Временный источник 25 кВ / 50 Гц и 6.56 сохраняется в исходнике на техническом SHA 29d9c0b.

[Цепи управления](03-control.md) · [Тяга](04-traction.md) · [СМЕ](08-sme.md).

[← Содержание](README.md)

## Карточки аппаратов

- [ОДЦЭ-5000/25Б](electrical-transformer.md)
- [ЭКГ-8Ж](electrical-ekg.md)
- [ВУК-4000Т-02](electrical-rectifier.md)

## Остальные аппараты

- [Токоприёмник](electrical-pantograph.md)
- [Переходный и сглаживающий реакторы](electrical-reactors.md)
- [Коммутационные аппараты и PowerUnit](electrical-switching.md)

## Тяговый тракт — SOURCE_REVIEWED

[stepTractionPower](../../vl80s/src/vl80s-step-traction.cpp), база 53350d8f4fd9ac93844a5ee9ee372edccb3d1749. Если stepRheostaticBrake возвращает true, тяговый расчёт пропускается. Иначе защиты по предыдущему состоянию → ГВ → ЛК → ЭКГ → трансформатор → ПРА → ВУ → РС → ТЭД → повторная оценка защит. Токи групп берутся до шага ТЭД. Две группы по два двигателя.

```mermaid
flowchart TD
 P[Токоприёмник] --> G[ГВ]
 G --> T[Трансформатор]
 E[ЭКГ] --> T
 T --> A[ПРА 1]
 T --> B[ПРА 2]
 A --> C[ВУ61]
 B --> D[ВУ62]
 C --> R1[РС55]
 D --> R2[РС56]
 R1 --> L1[ЛК51 и ЛК52]
 R2 --> L2[ЛК53 и ЛК54]
 L1 --> M1[ТЭД1 и ТЭД2]
 L2 --> M2[ТЭД3 и ТЭД4]
```

Функциональный тракт напряжения, не схема коммутации и не порядок вычислений ЛК. Передаточное число 88/21; коэффициенты поля 0.96, 0.70, 0.52, 0.43. Момент на оси Q_a=момент ТЭД*88/21. Модель двигателя рассматривается отдельно в [тяге](04-traction.md).

- [Фазорасщепитель и вспомогательная сеть](aux-phase-splitter.md) — SOURCE_REVIEWED.

- [Маслонасос 4ТТ-63/10 и защитные цепи](aux-oil-pump.md) — SOURCE_REVIEWED.

- [Мотор-вентиляторы и компрессоры](aux-fans-compressors.md) — SOURCE_REVIEWED.


## DOC-02b1 — электрические аппараты

[Автономный расчётный стенд ЭКГ, ВУК, ПРА и РС](interactive/electrical.html) — скачать HTML и открыть локально.

![ЭДС ЭКГ](charts/electrical/ekg-voltage.svg)


## DOC-02b2 — трансформатор, токоприёмник и коммутация

Добавлены три функциональные SVG-схемы и три расчётных графика, встроены в три карточки. Основа — ранее проверенные формулы и параметры. Графики не являются заводскими или runtime-измерениями. Проверка браузером OPEN. Код не изменён. См. [тяговые двигатели и тепловые модели](04-traction.md).


## DOC-02b4 — вспомогательные машины

Две функциональные SVG-схемы, четыре расчётных графика и HTML-стенд ФР/маслонасоса. Карточки ФР, насоса, МВ и МК дополнены. Заводская сверка, визуальный браузерный просмотр и динамические испытания OPEN. Код не изменён. См. [пневматику](05-pneumatics.md) и [тормоза](06-brakes.md).

## История технических решений

- [Электрические аппараты и силовые цепи — этапы, результаты и прежние задачи](history/electrical.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): сохранены R5-RSCH-001 и базовые модели ВУ/ПРА/РС. Никаких новых испытаний.

[Историческая проверка интерфейсов устройств и initPowerCircuit](history/recovery-r5-device-interfaces.md) — коннектор инфраструктуры уже объявлен, питание пока временное; никаких новых испытаний.

[Первоначальные цепи ТП и заготовка ПР-179](history/recovery-r5-pantograph-origin.md#историческая-последовательность--до-r5): не считать название коммита подтверждением live двух кабин.

[История возникновения ТП, СМЕ и БСА](history/pre-r5-pantograph-sme.md): 14 до-R5 коммитов, ссылки на текущее состояние и исторические исправления; PANTO-01/02 не дублируются.
