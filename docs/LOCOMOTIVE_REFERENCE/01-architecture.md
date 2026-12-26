# Архитектура

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Состояние архитектуры уточнено по исходникам HEAD `97968f4bacf01b04c6f80924078f5717c0605bcd`. Это статическая карта, не доказательство работы установленной сборки.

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

Класс VL80s наследует Vehicle. Один экземпляр — одна секция и одна кабина; analogSignal расширяется до SIGNALS_NUM_TOTAL (текущая ёмкость 2400). Нативные слоты формирует Vehicle::initControlInputs по CabinesNum=1: CAB1=0 и COMMON=1. Свой контейнер клавиатуры не создаётся после [a00388a](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a00388a27a67929804f0c17b14ebe387cb1bf699). GET_MODULE(VL80s) экспортирует модуль. Источник: [vl80s.cpp](../../vl80s/src/vl80s.cpp).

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

### Сборка и границы API

Корневой [CMake](../../CMakeLists.txt): минимум 3.23, C++17, PIC, AUTOMOC, Qt6 Core/Xml/Network; совместимость Qt <6.5 через compat/qt64. `RRS_SOURCE_DIR` выбирает исходное дерево. Целевая ветка только RRS 1.10.0-devel, закреплённый SHA 894087875ce9277236f5fa391154b148a6758da1; число 1.9.4 в CMake и find_package — метаданные, не разрешение брать старый SDK. EP1m 471ff31e087970f61b6f76b828763c627ea53248 — пример интеграции, не донор физики. См. [SDK-аудит](../RRS110_SDK_AUDIT.md).

`VL80_ENABLE_KLUB` OFF по умолчанию, ON добавляет Gui/Widgets/OpenGL/display; полномочия классической безопасности сохраняются. PRE-01 Linux Release / OFF [50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) PASS; Windows SDK, КЛУБ ON и live остаются открыты. [Границы испытаний](16-validation.md).

| Что менялось в RRS | Где найти зафиксированный аудит |
|---|---|
| Vehicle: контейнер, слоты, отсутствующие ID, initClientInputSignal | [01.1 Vehicle](../RRS110_VEHICLE_API_AUDIT.md), [пульт](11-cockpit.md) |
| Viewer IOController и XML: Toggle/Button/Switcher/Axis | [01.2 IO](../RRS110_IOCONTROLLER_API_AUDIT.md) |
| Device/Timer, фабрики, Joint, колёса, пространственная геометрия | [01.3 Device](../RRS110_DEVICE_API_AUDIT.md), [пневматика](pneumo-intersection.md) |
| ALSН, EPK, SpeedMap, порядок Device callbacks, электрические классы | [01.4 Electrical](../RRS110_ELECTRICAL_API_AUDIT.md) |
| Модули, зависимости, SDK export и установка | [01.5 CMake](../RRS110_CMAKE_AUDIT.md) |

На закреплённой ревизии Device сохраняет одноаргументный setControl и свой указатель pressed_keys; удаление старых полей Vehicle не означает отмену Device клавиатуры везде. Миграция 02.3 отключала legacy только после проверки маршрута команды или пустого обработчика. В source mode network собирается из исходников; в [аудите](../RRS110_CMAKE_AUDIT.md) у network не найден export SDK. Текущий корневой CMake всё ещё требует network и добавляет TCP probe, изоляция probe для установленного SDK — не выполненное автоматически решение.

### Связанные разделы

[СМЕ](08-sme.md) · [Безопасность](09-safety.md) · [Конфигурация](14-config.md) · [Испытания](16-validation.md).

[← Содержание](README.md)

## История технических решений

- [Архитектура и ранняя инвентаризация — этапы, результаты и прежние задачи](history/overview.md)
- [Миграция 1.10.0: SDK, API, базовые сборки — этапы, результаты и прежние задачи](history/migration.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Исторический файловый реестр до КЛУБ

[Машиночитаемый TSV](../KNOWLEDGE_CORE/FILE_REGISTER.tsv) ([7db0156](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/7db0156bd0a9feefcb62c2b900adcde06c60a22b)) и [читаемая версия](../KNOWLEDGE_CORE/FILE_REGISTER.md) ([d845206](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/d8452067dab27b6220bde1d26b8ba410c28db8de)) относятся к снимку [3fd9946](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350), **не к нынешнему дереву**. Повторно разобраны 615 строк TSV: 350 уникальных blob SHA-1, 265 повторов, 260 рабочих, 240 восстановленных, 84 исторических, 23 справочных, 8 тестовых пути; набор путей в Markdown полностью совпадает с TSV. Роли/назначение предварительны (NAME_CLASSIFIED), одинаковые blob не дают права удалять копии. Для поставки использовать живой HEAD и [аудит миграции](../RRS110_BASELINE.md), а не считать исторический архив активным. Проверка целостности реестра не подтверждает происхождение или состояние каждого архивного файла.

[Раннее восстановление R1–R4: происхождение и проверка архивных материалов](history/recovery-r1-r4.md). Историческая проверка не расширяет текущую приёмку.


[Каноническое восстановление R5: 118/118 подтверждённых архивных blob](history/recovery-r1-r4.md#канонические-пути-r5-проверка-восстановления-118-файлов). Восстановление CMake, оборудования и IOController в канонические пути; текущая миграция отдельно.


[Раннее восстановление R5 и инженерной памяти](history/recovery-r5-import.md): установлена боковая история из 21 документационного коммита, 30/30 архивных blob сверены; исходные трекеры R5 и старый bootstrap не восстанавливать.

[Ранние устройства R5 и тестовый контур](history/recovery-r5-equipment.md): 31/31 архивный blob совпал с каноническим восстановлением; 23/31 с текущим. Исторический состав не является новой сборкой.

[Сверка CMake и архивной сборки R5](history/recovery-r5-build-equipment-config.md#сборка-исторический-результат-не-текущий-блокер): 4/5 CMake-файлов неизменны, vl80s получил условный KLUB; древний exit127 — отсутствие cmake, не ошибка компиляции.

[Начальная история и аудит покрытия 940 коммитов](history/pre-r5-root-and-coverage.md): начальный scaffold RRS1.6.0/CMake3.29; текущая конфигурация CMake3.23, package1.9.4 и RRS1.10.0-devel source. Скрипт install.sh требует RRS_DEV_ROOT; старый hardcoded путь не использовать. Runtime отдельно.
