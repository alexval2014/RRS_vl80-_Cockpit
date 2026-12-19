# Электрические цепи

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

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

[stepPowerCircuit](../../vl80s/src/vl80s-step-power-circuit.cpp) пока принудительно задаёт пантографу link(), высоту провода 6.56, напряжение 25000 В и частоту 50 Гц. Это временная модель, не питание от инфраструктуры маршрута. Единица высоты требует сверки API.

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

Это порядок программных вызовов, не принципиальная электрическая схема. Карточки ЭКГ, ГВ, трансформатора и выпрямителей OPEN.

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
