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

### I03g.3 — EP1m cross-check

Verified fork alexval2014/RRS_ep1m_Cockpit, branch devel-for-1.10.0, pinned HEAD 471ff31e087970f61b6f76b828763c627ea53248 (identical to author branch at verification). [EP1m controls](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-step-controls.cpp#L278-L285) also pass -1.0 at lines 278/283 for FIX. stepCouplings sets force then steps rod and coupling; ep1m.cpp calls stepControls before stepCouplings. Same static mismatch against pinned RRS; runtime NOT_RUN. Author question remains OPEN. Do not copy -1 into VL80S.

## RRS-UP-002 — EP1m SDK version declaration

Status: AUTHOR_QUESTION, not confirmed defect. [Root CMakeLists.txt](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/CMakeLists.txt) sets RRS_VERSION 1.9.0 even on devel-for-1.10.0; ep1m/CMakeLists.txt uses find_package(RRS ${RRS_VERSION} REQUIRED). Ask author whether this is intentional package compatibility or a stale version declaration. Actual package resolution/build NOT_RUN.


### RRS-UP-003 — duplicate ExistingSideAngle read
Status: SOURCE_MISMATCH / minor redundancy, not confirmed functional bug. Pinned RRS 894087875ce9277236f5fa391154b148a6758da1, simulator/device/src/pneumo-hose.cpp, PneumoHose::load_config: two consecutive identical reads and assignments of ExistingSideAngle. No local workaround required; ask author whether duplication is intentional or a missing different field. Runtime NOT_RUN.

## I02 — TrainHorn integration IMPLEMENTED / CI_PENDING
Per-section TrainHorn (parent this), default train-horn config, lockManualControl(true) as EP1M. Independent N178/E57 from shields225/228 ORed, FL pressure and flow integrated in stepPneumoSupply, sound IDs 201/202 uncommented. SHA 4c522ed. No audio files supplied yet; user will source VL80T ZDS_New recordings. SandingSystem remains pending: pinned core sanding-system.cpp stepKeysControl unconditionally overwrites is_sand from keyboard, Device::step calls it before ODE; EP1M uses external setSandDeliveryOn but no lock in this API. Need verify and use explicit native adapter or upstream fix, not silently bypass physics. 241 remains commented. Full build/live NOT_RUN. Next verify CI and audio resource layout, integrate sand safely.

## SOUND — открытые вопросы автору (не подтверждённые дефекты)

- SOUND-Q01: допустимый размер и частота analogSignal в фактической beta/release; штатные клиенты/сжатие/ограничения. [STD-04a](RRS_STD_04A_SDK_CAPACITY_RU.md) показывает динамический vector в проверенной ревизии, но реальный транспорт не измерен. 2400 — кандидат, не утверждённая ёмкость.
- SOUND-Q02: ожидаемое поведение Trigger/счётчика повторов 1→2→3→1 при старте, быстром переключении, пропуске пакета и новом подключении viewer; не считать статическую возможность потери события доказанным дефектом. См. sound-signal.h, trigger.cpp и SoundManager::setSoundState в закреплённом RRS.
- SOUND-Q03: готовность клик-зон вставки/извлечения рукояток и ключей в 1.10.0, ожидаемая пространственная схема и ограничения числа источников OpenAL; проверить на beta и релизе.

- SOUND-Q04: `third_party/ep1m-klub/ep1m-equipment/src/klub.cpp`, KLUB::step/preStep/onBeepTimer: таймер обрабатывается до проверки питания, в ветке отключения питания явной остановки нет. Вопрос автору: требуется ли сброс таймера и истории событий при выключении? Возможное устаревшее событие, акустическое проявление NOT_RUN; не подтверждённый runtime-дефект.
- SOUND-Q05: закреплённый RRS `894087875ce9277236f5fa391154b148a6758da1`, automatic-train-stop.h/.cpp: BP_DRAIN_FLOW_SOUND объявлен, но возвращает тишину (TODO). Вопрос автору: планируется ли отдельный звук атмосферного выпуска ЭПК-150? Не подменять расходом из другой магистрали; это незавершённый API, не подтверждённый дефект.


## SOUND-08A.9e.2 — VR483 atmospheric exhaust audit

STATIC_AUDITED: pinned AirDist483 preStep computes local Q_kdr_atm, Q_kdr_atm_dop, Q_bc_atm. External AirDistributor API exposes only BP/BC/SR flows. Summing QBP+QBC+QSR+Q[RK]+Q[ZK]+Q[KDR] cancels internal transfers and equals negative total atmospheric exhaust; internal storage flows are private, so external balance alone is insufficient. No synthetic exhaust publication, no new ID. Upstream proposal (not defect): expose actual total atmospheric exhaust or native sound signal in AirDist483; author owns core. Baseline 50884266269 SUCCESS on 90cbbae; control 50884266378 pending at audit. Next 9f inspect physical reversor and remaining actual-state gaps; 9g XML/regression. Tail 1701–2399 (699), full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.9g.1 — XML opt-out and final six draft bindings

Pinned SoundManager loadSounds does not read Enabled. It iterates Sound nodes, resolves Filename, uses loaded_sounds cache or loads resource. Never deploy authoring XML directly. New docs/sound-drafts/apparatus-extra-sounds.xml contains six IDs 1695–1700, Enabled=0 by default; all six excluded until local generator or upstream support exists. CSV updated, 1679 codec expression corrected. Proposal to upstream: optional Enabled integer 0/1 default 1, skip before resource lookup/allocation. No core edits. Next 9g.2 local offline generator and tests, then resource audit; no further secondary sounds. Full SDK/listening/RAM NOT_RUN. Tail 699.


## SOUND-OPT-01b — upstream resource lifetime questions (static)

Pinned RRS 8940878: ASound copy constructor copies buffer_ and wavData_ pointers; destructor calls deleteWAVEDataContainers, alDeleteSources and alDeleteBuffers. SoundManager stores raw ASound pointers and its destructor only destroys context and closes device. Questions for author: ownership of shared buffers, release of ASound/log objects and behavior on repeated vehicle loading; not confirmed runtime leaks. MaxSources default 65535, clamped 1..1000000, passed as ALC_MONO_SOURCES request, not measured capacity. Context attribute list has two elements with no explicit terminating zero: ask author to verify API contract. Do not edit core. Runtime tests pending. Next SOUND-OPT-01c offline bank inventory and measurement procedure; no new channels.

## RRS-UP-004 — инверсия флага разрешения сжатия TCP

- Статус: SOURCE_REVIEWED / AUTHOR_QUESTION, runtime NOT_RUN. [Сервер](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L399-L418) читает compression_allowed, default 1, передаёт условие == 0 в [serialize](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/network-data-types.cpp#L23-L52); фактический статический смысл 1 — без сжатия, 0 — разрешение попытки LZ4. Такое же условие было в R3.
- Вопрос автору: это штатная кодировка запроса или инверсия? Не править ядро. Зафиксирован точный контракт текущего SHA в [сетевой спецификации](Сетевой-протокол-взаимодействия.md). Отдельно выявлено несовпадение локальных R3-инструментов с Type 30 1.10.0; это не дефект ядра.
