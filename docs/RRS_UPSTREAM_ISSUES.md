# Реестр вопросов и возможных дефектов RRS

Цель: подготовить воспроизводимые технические вопросы автору. Подозрение не равно подтверждённому дефекту. Для каждой записи сохранять версию, SHA, исходник, ожидаемое и наблюдаемое поведение, доказательства, ограничения и вопрос автору. Не менять физику без отдельного решения.

## RRS-UP-001 — фиксация расцепного рычага

- Статус: SUSPECTED / AUTHOR_QUESTION.
- Целевой upstream: maisvendoo/RRS v1.10.0-devel, `894087875ce9277236f5fa391154b148a6758da1`.
- Источник замечания: предыдущий аудит M01-I03f, пример ВЛ60 и `OperatingRod::setExternalState()`; точные пути и строки предстоит повторно сверить в I03g.
- По предыдущему аудиту пример ВЛ60 передаёт -1 для FIX, а метод ограничивает аргумент диапазоном 0..2; потенциально получается 0 (сброс), а не фиксация.
- Фактическое динамическое поведение NOT_RUN. Не считать дефект подтверждённым.
- Вопрос автору: какой штатный контракт отдельной фиксации, корректен ли -1, требуется ли отдельная команда при наличии удерживаемого состояния 2?
- Решение ВЛ80С: 166/167 пока не подключать; сохранить 164/165 и физику без изменений до выяснения контракта.
- Связь: [NEXT_TASK](../NEXT_TASK.md), M01-I03g.

### I03g.1 — SOURCE_REVIEWED

Pinned source: [implementation](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/coupling-operating-rod.cpp), [header](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/include/coupling-operating-rod.h). `setExternalState` clamps to 0..2 after legacy keyboard override. With no override, -1 becomes reset (edge-triggered). Held 2 can fix or ignore force depending on calculated rod state. Public `uncoupleFix()` sets target UNCOUPLE_FIXED and ignore_coupling_force=true. VL60 call site still requires direct verification; runtime NOT_RUN. Keep 166/167 OPEN; no production change.

### I03g.2 — UPSTREAM_CALLSITE_CONFIRMED

Both [VL60k](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60k/src/vl60k-step-controls.cpp#L270-L279) and [VL60pk](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60pk/src/vl60pk-step-controls.cpp#L270-L279) use setExternalState(-1.0) at lines 271/277 for forward/backward FIX. The int parameter receives -1; absent legacy override, clamp produces 0, invoking edge-triggered reset rather than explicit fixation. Static contract mismatch confirmed; runtime impact NOT_RUN; author intent OPEN. Do not copy this path into VL80S. Comparison against current VL80S call site and XML remains pending. Candidate public uncoupleFix() is not approved yet. No production changes.
