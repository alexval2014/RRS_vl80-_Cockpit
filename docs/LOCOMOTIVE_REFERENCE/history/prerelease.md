# Контрольные точки предрелиза и старые очереди — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [16-validation.md](../16-validation.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md -->
### Предрелиз — исходная шапка

# CURRENT_CONTEXT

> PRE-01-FIX01: [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) — configure и compile PASS на `29d9c0b087e23728b67ff4f31d83354a255c71d4`, Linux, закреплённый RRS v1.10.0-devel, КЛУБ OFF. Предыдущий FAIL 50904892153 устранён заменой enum выпуска клапанов и подключением заголовка СМЕ. Windows SDK, КЛУБ ON и запуск в симуляторе не проверены в этом прогоне; формальная приёмка не повышена.

<!-- Источник: CURRENT_CONTEXT.md -->
### Актуальный указатель — PRE-01 (2026-12-22)

Repository: alexval2014/RRS_vl80-_Cockpit; branch: RRS_vl80_Cockpit; проверенный базовый HEAD: a86ce62f138fc66543fb8da4f35df5d96a505e82. Решение разработчика — сначала рабочий предрелиз, без второстепенной детализации. Активный порядок: [план предрелиза](../../../docs/RRS110_PRERELEASE_RU.md). M01-I07.16: standalone regression и legacy inventory SUCCESS на 8529ae0 (50889463101, 50889462912), Linux-ветка PRE-01 подтверждена [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129); далее подготовить запуск PRE-02 на проверяемом пакете и отдельно сверить совместимость Windows SDK и сборку КЛУБ ON. В PRE-02 зафиксировать SHA, комплект ресурсов и загрузку двух секций и кабин без падения. Не открывать P2/P3 вместо блокеров предрелиза. Приоритет P0/P1. Детальный аудит КМ-84 и SOUND expansion отложены; не менять ядро RRS, master, R5, WT32, классическую безопасность. Формальная приёмка 9/63 без изменений. Старый контекст ниже сохраняется как история, а не актуальная очередь.

<!-- Источник: CURRENT_CONTEXT.md -->
### Актуальный указатель — PRE-01 (2026-12-22)

Repository: alexval2014/RRS_vl80-_Cockpit
Branch: RRS_vl80_Cockpit
Base HEAD: 50c51ee46e09502ae5a4e9b78d818846f38fb4e0

<!-- Источник: CURRENT_CONTEXT.md -->
### Актуальный указатель — PRE-01 (2026-12-22)

Latest implementation: SOUND-07C (RT protection sound mirrors), ISOLATED_CI_VERIFIED; SOUND-07B isolated CI SUCCESS. Next SOUND-07D; I02 remains partial, 60 CAB1 + 20 COMMON.

<!-- Источник: NEXT_TASK.md -->
### Предрелиз — исходная шапка

# KLUB-05.6d4c3b — результат CI и интеграция замещения

> PRE-01-FIX01: [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) — configure и compile PASS на `29d9c0b087e23728b67ff4f31d83354a255c71d4`, Linux, закреплённый RRS v1.10.0-devel, КЛУБ OFF. Предыдущий FAIL 50904892153 устранён заменой enum выпуска клапанов и подключением заголовка СМЕ. Windows SDK, КЛУБ ON и запуск в симуляторе не проверены в этом прогоне; формальная приёмка не повышена.

<!-- Источник: NEXT_TASK.md -->
### АКТУАЛЬНО: PRE-01 — сборка предрелизного кандидата (2026-12-22)

См. [план предрелиза](../../../docs/RRS110_PRERELEASE_RU.md). Linux-ветка PRE-01 подтверждена [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129); далее подготовить запуск PRE-02 на проверяемом пакете и отдельно сверить совместимость Windows SDK и сборку КЛУБ ON. В PRE-02 зафиксировать SHA, комплект ресурсов и загрузку двух секций и кабин без падения. Не открывать P2/P3 вместо блокеров предрелиза. Старые очереди ниже сохранены как история. Не менять R5/master/ядро/WT32.

<!-- Источник: NEXT_TASK.md -->
### АКТУАЛЬНО: PRE-01 — сборка предрелизного кандидата (2026-12-22)

**Latest:** M01-I04 CI PASS; audit geometry API and remaining native inputs; see final entry. 166/167 deferred (RRS-UP-001).

<!-- Источник: NEXT_TASK.md -->
### АКТУАЛЬНО: PRE-01 — сборка предрелизного кандидата (2026-12-22)

Проверить тесты защёлки и входные признаки. Полная сборка DEFERRED.
