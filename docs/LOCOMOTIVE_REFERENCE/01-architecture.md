# Архитектура

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Навигация по исходникам

- [CMakeLists.txt](../../CMakeLists.txt)
- [joint-vl80-sme/CMakeLists.txt](../../joint-vl80-sme/CMakeLists.txt)
- [tests/CMakeLists.txt](../../tests/CMakeLists.txt)
- [tools/rrs-vl80-tcp-probe/CMakeLists.txt](../../tools/rrs-vl80-tcp-probe/CMakeLists.txt)
- [vl80-equipment/CMakeLists.txt](../../vl80-equipment/CMakeLists.txt)
- [vl80-iocontroller/CMakeLists.txt](../../vl80-iocontroller/CMakeLists.txt)
- [vl80-klub/CMakeLists.txt](../../vl80-klub/CMakeLists.txt)
- [vl80s/CMakeLists.txt](../../vl80s/CMakeLists.txt)
- [vl80s/include/vl80s.h](../../vl80s/include/vl80s.h)
- [vl80s/src/vl80s.cpp](../../vl80s/src/vl80s.cpp)

## Карточки оборудования и алгоритмов

### Модель секции — SOURCE_REVIEWED

Класс VL80s наследует Vehicle. Один экземпляр — одна секция и одна кабина; analogSignal расширяется до SIGNALS_NUM_TOTAL, массив клавиш имеет одну кабину. GET_MODULE(VL80s) экспортирует модуль. Источник: [vl80s.cpp](../../vl80s/src/vl80s.cpp).

### Порядок инициализации

1. СМЕ; 2. сцепки; 3. питание пневматики; 4. управление тормозами; 5. тормозное оборудование; 6. цепи управления; 7. силовая схема; 8. безопасность; 9. нативные входы.

### Порядок шага

```mermaid
flowchart TD
 A[IOController: stepControls] --> B[СМЕ]
 B --> C[Сцепки]
 C --> D[Цепи управления]
 D --> E[Пневмопитание]
 E --> F[Управление тормозами]
 F --> G[Тормозное оборудование]
 G --> H[Приборы безопасности]
 H --> I[Силовая схема]
 I --> J[Анимация]
 J --> K[Звук]
 K --> L[Отладка]
```

preStep вызывает preStepCouplings. Это локальный порядок вызовов, не доказательство глобального порядка планировщика RRS. СМЕ публикуется до обновления цепей управления и безопасности; актуальность разрешений на том же шаге требует отдельной проверки.

### Сборка

CMake >= 3.23, C++17, PIC, AUTOMOC, Qt6 Core/Xml/Network. RRS_SOURCE_DIR выбирает исходное дерево RRS вместо установленного SDK 1.9.4. VL80_ENABLE_KLUB по умолчанию OFF; ON добавляет Gui/Widgets/OpenGL и display. КЛУБ работает в тени. Точные совместимые ревизии и полная сборка OPEN.

### Связанные разделы

[СМЕ](08-sme.md) · [Безопасность](09-safety.md) · [Конфигурация](14-config.md) · [Испытания](16-validation.md).

[← Содержание](README.md)

## История технических решений

- [Архитектура и ранняя инвентаризация — этапы, результаты и прежние задачи](history/overview.md)
- [Миграция 1.10.0: SDK, API, базовые сборки — этапы, результаты и прежние задачи](history/migration.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.
