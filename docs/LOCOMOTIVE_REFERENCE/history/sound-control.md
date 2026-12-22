# Звуки: управление и релейные аппараты — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-02A — native handle/key publication

Implementation dd670f2008d368be59a996a708f9d20a228d7fb9: IDs 1382/1383 PneumoBrakeLock LOCK_HANDLE_INSERTED/REMOVED; 1384/1385 AutoTrainStop KEY_INSERTED/REMOVED. Existing vector capacity unchanged. Five source/header/controller XML files checked for numeric collisions before allocation; complete consumer audit remains open. EP1M donor API confirmed, full compile/runtime and WAV bindings NOT_RUN. Four new publishers implemented, 50 active by previous lexical inventory plus four; formal acceptance 9/63. Next: verify CI, add native contactor sounds and KM84 handle events. No core changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-04A — contactor and relay publication

Implementation d07aa8c364a8991771f050c85c1ef68ba1865a93: 1386–1389 LK51–54, 1390–1391 excitation contactors, 1392 K135. Native CHANGE_SOUND, null-safe publication, existing capacity unchanged. Five source/header/XML files checked for numeric collisions; full consumer audit, compile, CI and WAV binding remain open. 57 active publishers by previous inventory +11. Formal acceptance 9/63. Next verify native API/build and add KM84 handle events. No core or physics changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-02B — KM84 handle audio

Implementation 025b5189634ef04a7f91bb979b22c48c3015195d. IDs 1380/1381 use existing is_revers_handle Trigger ON_SOUND/OFF_SOUND through ControllerKM84 getSoundState/getSoundSignal; original insertReversHandle and interlocks unchanged. NUM_SOUNDS 3->5, old indices preserved. 59 active publishers (46+13). Native Trigger startup/repeat behavior, full compile, CI and WAV bindings NOT_RUN. Next consolidate sound ID register and test native events before further expansion. Formal acceptance 9/63. Core and physics unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-03A — existing shield audio discovery

Shield_223::stepSoundsSignals and Shield_224::stepSoundsSignals already publish 34 real Trigger ON/OFF channels for 17 controls, plus two forced-zero radio channels. ElectricModule::step invokes the publisher when analogSignal is non-null; actual pointer initialization/live execution still to verify. Prior 59 count covered central publisher only; 93 real source assignments across these three files, not a full project count. Preserve legacy numeric IDs; shield224 legacy FAN6/FAN5/FAN4/FAN3/FAN2/FAN1/COMPRESSOR/PHASESPLITTER actually map SIGNAL_LIGHTS/FAN4/FAN3/FAN2/FAN1/COMPRESSORS/PHASE_SPLITTER/AUX_MASHINES. No new code in this audit. First package control CI 50833582010 SUCCESS; baseline 50833581868 last observed in_progress. Next verify pointer initialization and add missing shield225–229 audio, after capacity audit. Formal 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-03B — shield sound accessors

Implementation through a1dec7863aba842cc27f6539932f52a4ba07a0da: Shield_225/226/227/228/229 expose getTumblerSoundSignal(idx,event), bounds and ON/OFF checks, native Trigger state. 15+3+7+3+1=29 controls, 58 potential events. No global IDs allocated or publishers added; 93 previously discovered source assignments unchanged. Compile and runtime NOT_RUN. Next audit signal capacity and allocate bindings; do not expand array without approval. Formal acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-03C — approved capacity extension

User approved 2400 signals. Implementation 9bdec9371c6fd30c2069ab6670ec71a155a372d9; test 37a01748f02fe5c82c4b04f8ac9705e683877883. Capacity 1400->2400, 987 previous numeric declarations below 1400 compared against pre-change headers, zero changes. 58 unique new IDs 1400–1457, one writer each; 942 tail reserve. Shield225 1400–1429, 226 1430–1435, 227 1436–1449, 228 1450–1455, 229 1456–1457. 151 discovered real source assignments across central and shield publishers, not full inventory. Static SDK compatibility partial per STD-04a/b; beta build, network capture, external clients, WAV and CI pending. No RRS core changes. Formal 9/63. Next CI and capacity regression, then shields215/216.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-03D — breaker audio and regression repair

Baseline 50835557224 FAILED compiling shield228 test double missing Trigger sound API; control 50835557100 SUCCESS. Stub interface fixed 46a0578a39b61268e6edbbdbfd8e96958e4823e4 (no actual sound encoding tested). Implementation 05a93a0226560c669b99268720bb47eb040d57f8 adds native Trigger accessors and 38 publishers: shield215 VA1–14 IDs1458–1485; shield216 VA32–36 IDs1486–1495. No breaker logic change. 189 discovered source assignments, reserve1496–2399. New CI/full compile/live pending. Formal 9/63. Next verify CI and breaker address contracts.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-04B — apparatus state audio mirrors

Baseline 50836062598 and inventory 50836062724 SUCCESS for 05a93a0. New implementation 721051f3a650b4f5c727d1980798d2c6066868aa adds eight audio-only Trigger mirrors: 1496–1499 contactors31–34, 1500/1501 brake switch brake/traction position predicates, 1502/1503 TRT153/155 trip state. First observation uses native setInitState, missing device resets initialization; no physical state writes. Brake switch predicates may emit departure and arrival events; verify desired acoustic behavior, not independent 49/50 physical states. Sampling can miss intermediate transitions. 197 discovered source assignments, reserve1504–2399. New CI/full compile/audio NOT_RUN. Next static and native Trigger regression, remaining relay inventory. Formal 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-04C — protection relay audio

Previous baseline 50836367510 and inventory 50836367623 SUCCESS. Implementation 0b6a9a082d0747d4ed5aa34485e309245aa41818: eight additional audio-only Trigger mirrors for actual latched protection flags RMT, RP1–4, BRD61/62, RZ88, IDs1504–1511. Trip/reset transitions, silent initial observation. These are protection model states, not independently modeled coil motion. EKG204/AUX113 and remaining relay candidates deferred pending semantics. 205 discovered source assignments; reserve1512–2399. New CI/full compile/WAV NOT_RUN. Formal 9/63. Next verify native mirror contracts and remaining apparatus or SOUND-05.
