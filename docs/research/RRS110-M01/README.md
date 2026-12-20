# RRS110-M01 — независимое исследование

Снимок ВЛ80С: `1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88`. Единственная целевая база RRS: `894087875ce9277236f5fa391154b148a6758da1` (v1.10.0-devel). ЭП1М: `471ff31e087970f61b6f76b828763c627ea53248` (devel-for-1.10.0). Дата 2026-12-20. STATIC = доказано чтением этих исходников; SYNTHETIC = проверен автономный формат; UNIT/LIVE/BUILD не присваиваются без соответствующего запуска. Результат не меняет производственный код, R5, master, WT32, физику, полномочия КЛУБ.

## Вывод
На HEAD уже реализовано подключение щитка 228; оба XML содержат 60 входов. Дальше не требуется новый сервер, а требуется закрыть **21 старых двухаргументных вызова** и **14 старых геометрических строк** в 5 файлах, безопасно перевести команды в штатные слоты и заменить старый клиентский wire profile. Глобальное механическое удаление setControl не допускается.

| Приоритет | Находка | Доказательство | Решение |
|---|---|---|---|
| P0 | общий CI RED у 02.3c3b | [50637185810](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50637185810), Build standalone tests: expected 57 unique controls; [50637185740](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50637185740) control access SUCCESS | M01-I01, проверить все жёсткие 57, не ослаблять тест |
| P0 | старый TYPE30 в Qt probe и Python R3 | [main.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/tools/rrs-vl80-tcp-probe/main.cpp), [codec](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/tools/rrs-wire-reference/rrs_uncompressed_codec.py#L129), [server](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L344) | M01-I09–I12; старый пакет не посылать живому серверу |
| P0 | 7 рукавов нового геометрического API | [матрица](RRS110_API_MIGRATION_MATRIX.tsv), [пневматика](RRS110_PNEUMO_MIGRATION.md) | M01-I07; реальная геометрия OPEN |
| P0 | 16 объявленных общих ControlID для кранов/рукавов/рычагов не зарегистрированы | [реестр](RRS110_CONTROL_INVENTORY.tsv) | сохранить ID; общий слот 1, новые ID только по явному решению |
| P1 | щиток 228 имеет входы и расчёт контактов; downstream horn/sand не подтверждён | [схема шага](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-step-power-control-circuit.cpp#L100), [sounds](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-sounds.cpp) (horn/sand в комментариях) | M01-I02; не объявлять звук/песок реализованными |
| P1 | старый комментарий OperatingRod -1..1 не отвечает новому API 0..2; VL60 пример fix=-1 сам конфликтует с clamp | [core](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/coupling-operating-rod.cpp#L65), [VL60](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60k/src/vl60k-step-controls.cpp#L270) | M01-I05, отдельный тест, не переносить -1 |
| P1 | совместимость модуля/визуальных ресурсов не равна достоверности ВЛ80С | [vehicle XML](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/cfg/vehicles/vl80s/vl80s.xml) использует VL60k model/animations, Length=21.0 | сохранить текущую геометрию ПЕ; реальная 3D привязка отдельно |
| P1 | СМЕ transport уже есть; остаются API управления, scheduler, stale и physical pairing | [SME](RRS110_SME_MIGRATION.md) | M01-I06/I08/I15; не переделывать алгоритм тяги/РТ |

## Комплект
- [API migration matrix](RRS110_API_MIGRATION_MATRIX.tsv) — каждая оставшаяся строка с источником.
- [Control inventory](RRS110_CONTROL_INVENTORY.tsv) — 88 деклараций, 60 зарегистрированных в каждом XML (не приёмка).
- [Пневматика](RRS110_PNEUMO_MIGRATION.md), [СМЕ](RRS110_SME_MIGRATION.md).
- [Wire contract](RRS110_WIRE_CONTRACT.md), [vectors](RRS110_WIRE_VECTORS.tsv), [Qt oracle](qt_wire_oracle.cpp).
- [Instant tasks](RRS110_INSTANT_TASKS.md), [Acceptance matrix](RRS110_ACCEPTANCE_MATRIX.tsv).

## Границы
Никаких новых процентов готовности относительно 63 исходных задач: последнее подтверждение 9/63, 02.3c3b — IMPLEMENTED, не PASS. Не было сборки модели или запуска RRS в M01. Qt producer и фактические давления/владение/связь/ресурсы остаются OPEN. Векторы синтетические и подлежат Qt сверке. Ветку исследования не сливать целиком в рабочую без проверки изменения HEAD; переносить документы/решения адресно.

Автономная верификация M01: 8/8 позитивных байтовых сравнений, 5/5 отрицательных проверок Python struct (отдельная реализация, не production codec). [verify_vectors.py](verify_vectors.py). Qt NOT_RUN.
