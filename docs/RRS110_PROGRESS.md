# RRS110_PROGRESS — ВЛ80С / RRS 1.10.0

## PRE-00 — решение о приоритете предрелиза

База `a86ce62f138fc66543fb8da4f35df5d96a505e82`. [Критерии](RRS110_PRERELEASE_RU.md) зафиксированы, формальная приёмка 9/63 неизменна. На 8529ae0 проверены GitHub Actions: baseline regression 50889463101 SUCCESS и legacy inventory 50889462912 SUCCESS. Новая контрольная компиляция PRE-01 инициируется существующим workflow; её результат ещё PENDING. Код локомотива не менялся. Старые очереди и статусы ниже — исторические записи.

Цель уточнена пользователем: **только `maisvendoo/RRS:v1.10.0-devel`**, проверенный HEAD `894087875ce9277236f5fa391154b148a6758da1` на 2026-12-20. Упоминания 1.9.4 являются значениями CMake внутри исходников devel, не целью миграции. Контроль актуального SHA upstream перед каждым этапом.
Дата: 2026-12-20. План: [RRS110_VL80S_MIGRATION_PLAN_RU.md](RRS110_VL80S_MIGRATION_PLAN_RU.md).
Репозиторий: alexval2014/RRS_vl80-_Cockpit; исходная рабочая ветка RRS_vl80_Cockpit.
База планирования: f024012d3113e2cc41df969e59b9904ddb4e5988.
Целевой исходный SHA RRS: 894087875ce9277236f5fa391154b148a6758da1.
Эталон ЭП1М: 471ff31e087970f61b6f76b828763c627ea53248.

## Состояние

- Инвентаризация исходной базы **STATIC_PASS**; реализация IN_PROGRESS. Проверки из прежних задач не переименованы в RRS110 PASS.
- Текущий микроэтап: **RRS110-02.3 / M01-I04** — семь рукавов реализованы, CI PASS (изолированные тесты); G0 OPEN. Накопительный результат 9/63, см. последние записи.
- Полная сборка исторически DEFERRED; фактический комплект SDK и точная версия релизного бинарника пока OPEN. Не выдавать 1.10.0-devel SHA за официальный релиз без проверки.
- KLUB-05.6d4c3c3b1, BI-01–05 и прочие параллельные задачи остаются в прежних статусах. R5, master, WT32 не изменять.
- Исходники управления адаптированы в 02.1; кодек не изменён.

| Группа | Микроэтапов | Состояние |
|---|---:|---|
| RRS110-00 | 4 | IN_PROGRESS (2/4) |
| RRS110-01 | 5 | STATIC_PASS (5/5) |
| RRS110-02 | 4 | IN_PROGRESS (1/4) |
| RRS110-03 | 4 | NOT_STARTED |
| RRS110-04 | 11 | NOT_STARTED |
| RRS110-05 | 4 | NOT_STARTED |
| RRS110-06 | 4 | NOT_STARTED |
| RRS110-07 | 7 | NOT_STARTED |
| RRS110-08 | 5 | NOT_STARTED |
| RRS110-09 | 11 | NOT_STARTED |
| RRS110-10 | 4 | NOT_STARTED |
| Всего | 63 | 8 выполнено (00.1, 01.1–01.5 STATIC_PASS; 00.3, 02.1 PASS) |

## Журнал микроэтапов

| ID | Базовый SHA | Проверки и результат | Коммит/артефакт | Следующий ID |
|---|---|---|---|---|
| PLAN | f024012d3113e2cc41df969e59b9904ddb4e5988 | Документ постановки; ни одного runtime/build теста в этом этапе | Этот план | RRS110-00.1 |

| RRS110-00.1 | 1e288851f82bfb21d58608d31ddd2a8acd3e0158 | STATIC_PASS: дерево, ревизии, CI history; build/live NOT_RUN | [Manifest](RRS110_BASELINE.md) | RRS110-00.2 |

| RRS110-00.2 | aa2109ab5b97930714be8d59542a3323c846d9be | SOURCE_REVIEWED / BLOCKED: фактический SDK/ABI отсутствует | [SDK](RRS110_SDK_AUDIT.md) | 00.3 независимо; G0 OPEN |

| RRS110-00.3 | 5e7b815e7c37a506127d70c7faca76dad6b8946d | IN_PROGRESS: новый CI, результаты PENDING | `.github/workflows/rrs110-regression.yml` | Проверить CI |

| RRS110-00.3 | ecebd1fcccce0180de555de0259f3be0e3cba3c9 | PASS: 5 CTest + 5 C++ groups; known RT startup defect retained | [CI report](RRS110_REGRESSION_BASELINE.md) | 00.4 |

| RRS110-00.4 | af14f91c11a81eb851745ea58ab0731d1ec25df0 | IN_PROGRESS: pinned upstream source build CI pending | `.github/workflows/rrs110-upstream-build.yml` | Проверить CI |

| RRS110-00.4 | 99d8dd9db51c2b970c7df1e2eca1731d2c84c410 | PARTIAL: Linux configure PASS, compile FAIL; other platforms NOT_RUN | [Build report](RRS110_UPSTREAM_BUILD_BASELINE.md) | 01.1 |

| RRS110-01.1 | 1d84c925c9b8578adea259c05c2c9f621bc2d4eb | STATIC_PASS: Vehicle/container matrix | [Audit](RRS110_VEHICLE_API_AUDIT.md) | 01.2 |

| RRS110-01.2 | 3a746d4dd5f185942278d885e5c68527acda841a | STATIC_PASS: IOController API, XML types, baseline link | [Audit](RRS110_IOCONTROLLER_API_AUDIT.md) | 01.3 |

| RRS110-01.3 | 842f566d82cfc3660ad9f17864a37707c682d427 | STATIC_PASS: device/factory/Joint/wheel/config inventory | [Audit](RRS110_DEVICE_API_AUDIT.md) | 01.4 |

| RRS110-01.4 | c031f546f0ce21e712913b3773ee3f901d3ebd4a | STATIC_PASS: principal electrical/safety API and callbacks | [Audit](RRS110_ELECTRICAL_API_AUDIT.md) | 01.5 |

| RRS110-01.5 | c343fc0beb22d7a49f42f76ad9085277b3d67b57 | STATIC_PASS: CMake and packaging inventory | [Audit](RRS110_CMAKE_AUDIT.md) | 02.1 |

| RRS110-02.1 | e5001fefcd73a13642f27f7df786249aa6e176ae | PASS: real container + regression | [CI](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50627939495) | 02.2 |

## Как продолжить

В текущем чате: `далее RRS110`. В новом чате использовать шаблон раздела 7 плана, проверив ветку и этот файл.
После каждого этапа заполнять строку журнала и текущий указатель, не заменять непроверенное на PASS. При BLOCKED указать конкретное условие возобновления, независимую задачу если допустима, и не повышать gate. История прежних проектов/задач остаётся в CURRENT_CONTEXT.md и NEXT_TASK.md.

## RRS110-01.3 — PARTIAL source audit

Device, Timer, coupling, brake crane, loco crane, hose and anglecock headers checked against pinned devel. EP1M front/rear spatial basis verified. Report docs/RRS110_DEVICE_API_AUDIT.md. Factory/config, Joint and wheelset detailed inventory still OPEN; next continue 01.3. No production changes or coefficient changes.

## RRS110-01.3 — STATIC_PASS (inventory)

Factory, Joint, wheel/brake and config inventory completed. IL legacy Length/ShiftSide/ShiftCoord not consumed by new loaders; geometry and config migration required in 04.2. No dimensions invented. Runtime/factory loading and port orientation NOT_RUN. Next 01.4; G0/G1 OPEN.

## RRS110-01.4 — PARTIAL

ALSN, SpeedMap, profile, sound, ProtectiveDevice and selected local electrical class contracts inspected. Report docs/RRS110_ELECTRICAL_API_AUDIT.md. Remaining EPK, topology registration, KLUB build, local callback order and other electrical classes inventory OPEN; continue 01.4. No source changes.

## RRS110-01.4 — continued PARTIAL

AutoTrainStop, Pantograph, Device::pressed_keys, Vehicle::addRailwayConnector, VL80S safety init/step, main step order and KLUB CMake inspected. Preserve classic authority and KLUB shadow; do not remove Device keyboard support indiscriminately. Remaining per-class inventory and upstream callback implementation review OPEN. No production changes.

## RRS110-01.4 — STATIC_PASS (API inventory)

Device callback implementation, ElectricModule wrapper and remaining principal electrical classes inspected. Preserve calculation order, local pantograph physics and classic EPK authority. Detailed per-device behavioral verification remains 04/09; KLUB ON NOT_RUN. Next 01.5 CMake audit; G0/G1 OPEN. No production changes.

## RRS110-01.5 — STATIC_PASS

CMake/dependency/install audit complete. Network SDK export absent; isolate optional probe in 05/07. Preserve pinned source build, verify installed SDK, Windows outputs, staged resources and KLUB ON. G1 static inventory complete, G0 OPEN; next 02.1 Vehicle adaptation. No production changes.

## RRS110-02.1 — IMPLEMENTED / CI_PENDING

Migrated controlValue and native preflight to vc_inputs; preserved finite fallback and >0.5 threshold. Updated existing test double; added real upstream container fragment CI. 02.1 remains open until results; 02.2 initialization review follows. Other obsolete Vehicle references untouched.

## RRS110-02.1 PASS / 02.2 CI_PENDING

02.1 tested e5001fef: real upstream container run 50627939495 SUCCESS; regression 50627939447 SUCCESS. 02.2 adds extracted production preflight against actual container and both XML profiles. Full Vehicle initialization NOT_RUN. Next verify CI before 02.3.

## RRS110-02.2-FIX01 — CI_PENDING

Run 50628142765 FAIL: Qt slots macro expands test variable slots, causing compilation errors. Rename to slot_count only; no production change or weakened assertion. General regression 50628142780 PASS. Retry real container CI before acceptance. 02.3 inventory: 49 obsolete setControl calls in six calculation files; migration pending, no blanket nullptr replacement. Progress 8/63.

## RRS110-02.3a — constructor migration / CI_PENDING

Removed obsolete pressed_keys_by_cabine resize/shrink from VL80s constructor. Cabine slots are initialized by upstream Vehicle::initControlInputs; analogSignal sizing unchanged. No device controls removed. 02.2 FIX01 general regression 50628365245 PASS; specialized run 50628365244 pending at observation. Next verify specialized CI and migrate device calls individually. Progress 8/63.

## RRS110-02.2 — PASS

FIX01 commit 4e225619ccae5bfd2d2b51c503d39e17012f47a5: real container CI 50628365244 SUCCESS; general regression 50628365245 SUCCESS. Extracted production preflight and both XML profiles passed. Full Vehicle runtime NOT_RUN. Completed 9/63. Current task 02.3, constructor patch a00388a27a67929804f0c17b14ebe387cb1bf699 awaiting regression; next migrate brake controls without silently disabling legacy-only functions.

## RRS110-02.3b — IMPLEMENTED / CI_PENDING

Brake lock 367, crane 395 and KVT254 now use one-argument Device::setControl(nullptr) after native stepControls. Removed obsolete analog/key fallback for these three devices only. Explicit runtime error for schema 0/non-native brake control rather than silently running with no controls; legacy profile migration remains OPEN. Pressure/flow/order and native KVT negative release range unchanged. Six hose/cock calls and geometry remain for later migration. Full compile/runtime NOT_RUN. Progress 9/63.

## RRS110-02.3c1 — IMPLEMENTED / CI_PENDING

Migrated seven call sites for shields 223–227 and KM84 to Device::setControl(nullptr); existing stepControls direct commands and SME reverser interlock preserved. Remaining 14 calls in shields 210/215/216/228/229 and panels 1–9 require individual audit; no blanket disabling. Prior brake patch regression 50628736680 PASS, full compile NOT_RUN. Progress 9/63. Next inspect remaining device key handlers and map missing commands.

## RRS110-02.3c2 — partial implementation / CI_PENDING

Inspected actual stepKeysControl bodies in shields 210/215/216/228/229 and panels 1–9. All empty except 228 (Space whistle, B horn, Delete sand). Migrated 13 empty-handler call sites to one-argument setControl(nullptr), preserving electrical calculations. Shield 228 intentionally unchanged pending direct button mapping and output routing audit; 229 empty handler does not establish functional sand support. Real reference docs/LOCOMOTIVE_REFERENCE/real-vl80s-sources.md. Prior 02.3c1 regression 50628930079 PASS. Full compile NOT_RUN. Progress 9/63.

## RRS110-02.3c3a — PKЕ-251 device API / CI_PENDING

Existing IDs 133 sand, 134 whistle, 135 horn are declared but absent from both XML profiles. 157/158 are separate shield225 commands. Added explicit Shield_228::setButtonState and external-control mode guarding legacy key handler; default legacy behavior unchanged. N014 supply and N178/E57/E36 outputs unchanged. Not yet connected to Vehicle: next audit output consumers, extend both XML profiles and 57-ID test contract to 60, then wire native commands and test release/power behavior. No invented animation names. Progress 9/63.

## RRS110-02.3c3b — IMPLEMENTED / CI_PENDING

Native Shield_228 commands 133/134/135 connected through stepControls and external-control mode; both XML profiles add momentary buttons Delete/Space/B with zero initial values. Required input contract expanded 57 to 60; legacy two-argument call replaced with setControl(nullptr). Electrical N014 and output equations unchanged. No animation names invented. Output consumer audit and release/power runtime tests remain OPEN; full compile NOT_RUN. Next verify CI and trace output consumers before accepting 02.3c3b. Progress 9/63.

## M01-I01 / RRS110-02.3c3b-FIX — IMPLEMENTED / CI_PENDING

Research: research/rrs110-m01/docs/research/RRS110-M01/RRS110_INSTANT_TASKS.md. Base 1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88; upstream unchanged 894087875ce9277236f5fa391154b148a6758da1. Baseline CI 50637185810 failed in prepare_native_fragments.py (expected 57 unique controls); control access 50637185740 SUCCESS. Fixed remaining live count in generator and native_behavior.cpp, strengthened exact profile set equality and explicit 133/134/135 presence; updated tests README. Static extraction confirms 60 unique required IDs and exact equality with both XML profiles, buttons initial zero. Historical 57 counts retained as evidence. No production/physics changes. Next verify both CI on fix SHA, then M01-I02; progress 9/63.

## M01-I01 — regression PASS / CI trigger fix

Base 5d00eba521db153761692eaf2118e6a0bdd1bdf5. Baseline regression 50638456813 SUCCESS. Control access not triggered by I01 test-only changes; extend workflow path filters to shared contract, XML profiles and headers. No production changes. Both CI required before I02. Progress 9/63.

## M01-I01 — CI evidence / M01-I02 started

General regression 50638456813 SUCCESS on 5d00eba521db153761692eaf2118e6a0bdd1bdf5; control access 50638913565 SUCCESS on 319206c8da8bb572bee37b81c47a232694eb4733 (workflow filter and documentation only). Same-SHA dual CI not observed; no production differences between these commits. I02 static Shield_228 equations confirmed: N014 gates E36 sand, N178 whistle, E57 horn; actual device unit and downstream audit remain OPEN. Progress 9/63. No physics changes.

## M01-I02 — isolated contact test / CI_PENDING

Added CTest compiling actual shield-228.cpp with explicit ElectricModule/Trigger dependency doubles. All eight combinations, hold/release, zero supply, restoration, invalid index and external mode guard. Not real SDK scheduler, not downstream horn/sand, not 157/158 independence. No production edits. Next verify CI and downstream audit. Progress 9/63.

## M01-I02 — isolated UNIT_PASS / downstream OPEN

CI 50640345813 SUCCESS on e3477f479ee87405b23161a1e3168f90e252b1a5; CTest 6/6 including actual shield228 source with dependency doubles. Static routing: 133/134/135 target Shield_228; 157/158 target Shield_225 independently. N014 from Shield_215. No active downstream horn/sand connection established in reviewed power, traction, pneumo and sound paths; horn publication commented. Real SDK scheduler and end-to-end effects OPEN, not new physics. Next M01-I03: inventory common slots and client compatibility before adding IDs; no silent schema changes. Progress 9/63.

## M01-I03 — approved schema extension / implementation OPEN

User decision: retain schema 615, preserve 60 CAB1 inputs, extend COMMON slot 1 using XML value (not value1). WT32-ETH01 client will be rewritten for native RRS 1.10.0 later; do not modify its branch. Approved allocation: 188 IL cock, 189 IL hose, 190 pant shutoff, 191 paired KN8/KN20, 192/193 SME fwd/bwd, 194–199 reserved. Existing 141–146, 149–154, 164–167 retained; 166/167 semantics remain OPEN. First implement BP 141/142 with actual initial isOpened, open/close, slot validation and tests; no legacy dual command. This records approval only, no runtime or CI evidence. Progress 9/63.

## M01-I03a — COMMON profile validator / CI_PENDING

Added independent exact COMMON set and finite value validation, rejects dual-slot ID; synthetic tests for both profiles, missing ID, NaN and dual slot. Current production COMMON remains empty. Next implement actual BP pair and extend runtime preflight and generated fixtures. No physics changes; progress 9/63.

## M01-I03a — CI PASS

Both workflows SUCCESS on 10804fdc821bcb9668020e2778adcf0c42d47a98: baseline 50642205671, control access 50642205593. COMMON validator accepted at test scope; production BP mapping remains OPEN. DOC-03 offline wiki deferred until main migration complete by user decision. Next I03b. Progress 9/63.

## M01-I03b — startup evidence

Pinned RRS 89408787 PneumoAngleCock::isOpened reports calculated state, not ref_state; default BP XML IsOpened=1. VL80s::initBrakeDevices in vl80s/src/vl80s-init-brake-devices.cpp explicitly overrides BP targets according to hose isLinked(), independently for both ends. Initialize COMMON 141/142 from that same link-derived command after existing open/close branches, not from isOpened before integration. Preserve existing pressure, hose and ODE behavior. Verify upstream lifecycle and COMMON publication before accepting runtime. Production mapping and tests OPEN; progress 9/63.

## M01-I03b — IMPLEMENTED / CI_PENDING

Base d862cc7d7a083912240814dc8d0d88f2eb9b4271; upstream v1.10.0-devel unchanged at 894087875ce9277236f5fa391154b148a6758da1. Schema 615: CAB1 retains 60 IDs, COMMON slot 1 gains BP anglecocks 141/142 (Toggle, XML value=0 placeholder). Existing Shift/Ctrl+F2/F3 mapped to native Toggle handler; no invented mesh/animation. Runtime preflight rejects missing/dual-slot required IDs and nonfinite COMMON values. After the train loads joints, initBrakeDevices publishes the same independent hose-link-derived open/close targets it applies; no physical position substitution. Vehicle::initClientInputSignal stores the target and Model replays it after connecting to TCP; IOController maps COMMON to last slot and processes its keyboard handlers. Each step applies finite COMMON commands (>0.5 opens, otherwise closes); missing/conflicting/nonfinite input retains the previous target. Legacy BP key path disconnected via setControl(nullptr); no other pneumatic device, geometry, flow, ODE or protection changed. Local extracted preflight/TD C++ test PASS 725 assertions; six selected Python tests PASS; BP startup and commands (four link masks, threshold, invalid/duplicate, native-disabled) PASS with local substitute container/actuators. Actual upstream Qt container CI and baseline CI PENDING; full RRS build, live keyboard/TCP, dynamic anglecock position and pressure NOT_RUN. Next: verify both CI on implementation SHA, then continue M01-I03 only according to research queue. Progress 9/63; R5/master/WT32 untouched. Recommended Sol 6.2 Medium.

## M01-I03b — CI PASS (BP scope)

All three push workflows complete SUCCESS on 43e7fea058f94e78f653c0481185274867987649: RRS110 control access [50648064536](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064536) (job 156283086108, actual pinned upstream Qt container, BP startup and command fragments with actuator doubles); baseline [50648064537](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064537) (job 156283085886, standalone configure/build/CTest and extra tests); SME [50648064526](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064526) (job 156283086163). BP 141/142 implementation accepted at isolated/static scope only, full RRS/live NOT_RUN. Next I03 continuation: FL/BC anglecock pairs using existing 143–146 after checking their source mapping and initialization order; local shutoffs, 164/165 and 166/167 separately according to research queue. I04 hose commands later. No overall 02.3 acceptance, progress 9/63. R5/master/WT32 untouched.

## M01-I03c — IMPLEMENTED / CI_PENDING

Base 2ba0270813e576e80b2901e77c0987bef355f8f1; upstream v1.10.0-devel unchanged 894087875ce9277236f5fa391154b148a6758da1. Schema 615 retains 60 CAB1; COMMON grows from 2 to 6 with FL 143/144 and BC 145/146. Both XML profiles preserve existing ID and old Shift/Ctrl+F6/F7/F10/F11 via native Toggle; no invented animation or geometry. All six anglecocks use applyAnglecockControls; startup publishes each link-derived target after existing BC→FL→BP branches; obsolete FL/BC anglecock setControl calls replaced by nullptr. IL, hoses, local shutoffs, coupling and physics untouched. Local extracted native preflight/TD PASS 797 assertions, 6 selected Python tests PASS, extracted anglecock tests PASS 12690 assertions / 64 startup combinations with container and actuator doubles. Actual upstream Qt container and baseline CI pending; full build/runtime NOT_RUN. Next verify both CI, continue I03 with approved IL anglecock 188 (rear only) and separate local shutoff contracts. Progress 9/63; R5/master/WT32 untouched. Sol 6.2 Medium recommended.

## M01-I03c — CI PASS (FL/BC scope)

All three push workflows SUCCESS on c31e9876869b8e97b7009c51e6c8a0cd4253b597: [control access 50648776046](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776046), job 156285319731, log confirms 12690 anglecock assertions / 64 startup combinations with pinned upstream container; [baseline 50648776036](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776036), job 156285319745, configure/build/CTest and extra tests; [SME 50648776007](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776007), job 156285319372. All 141–146 accepted at isolated/static scope, full RRS/live NOT_RUN. Next I03d: rear-only IL anglecock 188 (approved allocation), verify its existing key, link-derived startup and add one COMMON control without introducing front IL. Separate local shutoffs and 164/165/166/167 later. Progress 9/63. R5/master/WT32 unchanged.

## M01-I03d — IMPLEMENTED / CI_PENDING

Base 4578603720f04909f6f57d26c4c215bf5bbd1a5f; upstream v1.10.0-devel unchanged 894087875ce9277236f5fa391154b148a6758da1. Approved rear-only IL anglecock 188 added to enum, both native XML profiles, COMMON preflight and applyAnglecockControls. Schema 615: 60 CAB1, 7 COMMON (141–146, 188); existing 141–146 unaffected. KEY_9 Shift/Ctrl preserved from IL initializer, verified in upstream keymap; no invented ObjectName. Existing IL link-derived startup publishes command 188; old IL anglecock setControl disabled via nullptr. Only rear IL connector remains; hose key/control and geometry/flow/ODE untouched. Local C++ extracted preflight/TD PASS 815 assertions, anglecock PASS 33173 assertions / 128 startup combinations with container and actuator doubles; 7 selected Python tests PASS including IL topology. Actual upstream Qt container CI, baseline and SME pending; full build/live NOT_RUN. Next verify all CI, then assess local shutoffs using approved 190/191 and existing IDs; hose 189 is I04. No overall 02.3 acceptance, 9/63. R5/master/WT32 untouched. Sol 6.2 Medium recommended.

## M01-I03d — CI PASS (rear IL scope)

Both triggered push workflows SUCCESS on 00f6e080a329e24b7b9d43515006e18e9c5eab6c: [control access 50649372026](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372026), job 156287228675, log confirms 33173 anglecock assertions / 128 startup combinations with actual pinned upstream container; [baseline 50649372065](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372065), job 156287229312, configure/build, 6/6 CTest (including SME transport), plus brake/RT tests SUCCESS. Separate SME standalone workflow was not triggered by changed paths; its regression coverage is included in baseline. All seven COMMON anglecocks accepted at isolated/static test scope; full RRS/live NOT_RUN. Next I03e: audit local shutoff control classes and approved 190/191 allocations; no invented IDs or semantics, separate 164/165 coupling and 166/167 FIX later. I04 begins hose commands including 189. Progress 9/63. R5/master/WT32 untouched.


## M01-I03e.4 — IMPLEMENTED / CI_PENDING

Base c23182083322b0416b511d3ad3feb1c9a083d2e7; upstream v1.10.0-devel HEAD 894087875ce9277236f5fa391154b148a6758da1 unchanged. Schema 615: 60 CAB1, 9 COMMON (141–146, 188, 190, 191). 190 = shutoff_pant, 191 = paired shutoff_ad_bp (KN8) and shutoff_ad_il (KN20). Both IO XML use value=0 placeholder, native Shift/Ctrl+Backslash and Period (verified upstream keymap). initNativeControlInputs after equipment initialization publishes actual Trigger states via isOpened; existing active profile remains 0/0, inactive 1/1, pant normally open. Mismatched pair throws explicit runtime_error with both AD-BP/AD-IL states before publication or native activation; no state normalization. Finite exclusive COMMON inputs use >0.5 opens; invalid input preserves all previous states. Only three legacy setControl paths disabled; pressure, flow, topology, configs of equipment, ODE unchanged. Local 117 new shutoff checks / 8 initial combinations, 33173 anglecock / 128 combinations, 851 preflight/TD and 18 Python contract tests PASS in selective checkout with test doubles; brake/RT/SME standalone regression PASS (12/207/70/46/14/567). Real upstream Qt container and complete baseline CI PENDING; full RRS/live NOT_RUN. Next verify CI, then separate 164/165 and 166/167 audit; I04 hose commands later. Progress 9/63; R5/master/WT32 untouched. Instant sufficient for this isolated migration; Medium if CI exposes integration ambiguity.


## M01-I03e.4 — CI PASS (shutoff scope)

All three push workflows SUCCESS on e746708c6c199d7b7126228868e25e26783ba38b: [control access 50654640102](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640102), job 156303663755, log confirms 117 shutoff assertions / 8 startup combinations and 33173 anglecock assertions / 128 combinations with actual pinned upstream Qt container; [baseline 50654640103](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640103), job 156303663932, configure/build, 6/6 CTest, extra brake/RT regression PASS; [SME 50654640113](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640113), job 156303663760, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Both native profiles accepted at isolated/static scope: 60 CAB1, 9 COMMON, schema 615. Known RT characterization defect unchanged. Full RRS build, live TCP/keyboard/pressure NOT_RUN. Next: separate 164/165 coupling audit, then 166/167 semantics; I04 hose commands later. Progress 9/63; R5/master/WT32 untouched. Instant suitable for narrow mechanical next stage, Medium if ambiguous contract.


## M01-I03f — IMPLEMENTED / CI_PENDING

Base 52cc60f4a63e807b2ef36c7b86f32a200a498846; pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1 unchanged. Schema 615, 60 CAB1, 11 COMMON (141–146, 164/165, 188, 190/191). Existing 164/165 use Switcher 0 reset / 1 neutral / 2 uncouple; spring return 0/2→1, Shift/Ctrl+X/C (ASCII KEY_C verified upstream). Corrected stale -1..1 comments for these two IDs only. Native startup publishes neutral commands (not 0..4 mechanical animation/feedback); no physical initialization/reset override. stepCouplings sets each actual coupling force, disables legacy Device key pointer with nullptr, passes validated command to pinned OperatingRod::setExternalState before original rod step and coupling output/step/force accumulation. Exact 0/1/2 accepted; absent/conflicting/nonfinite/fractional/out-of-range/wrong slot count or native disabled → neutral release; no latching or direct uncoupleFix introduced. A stale but valid 2 is not detectable here; SDK transport freshness/live input remains OPEN. Upstream own held-2 behavior (including fixation/force override) retained, 166/167 untouched, no geometry, ODE, force or connector changes. Local 100 rod checks / 9 command combinations (routing/order with actuator/container doubles), 117 shutoff and 33173 anglecock checks, 887 native preflight/TD, 19 Python contract + 37 codec tests and 12/207/70/46/14/567 brake/RT/SME PASS. Actual upstream Qt container/full standalone CI PENDING; full RRS/live NOT_RUN. Next verify CI then audit 166/167 FIX separately (VL60 example maps -1 into setExternalState clamped to 0; do not copy). Progress 9/63; R5/master/WT32 untouched. Instant for narrow mechanical stages; Medium if SDK integration ambiguous.


## M01-I03f — CI PASS (operating rod scope)

All three push workflows SUCCESS on e82e99737ba133853cd3e814ce9d3543a61f79de: [control access 50655302739](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302739), job 156305787309, logs confirm 100 rod assertions / 9 command combinations, 117 shutoff / 8 startup combinations and 33173 anglecock / 128 combinations with actual pinned upstream Qt container and actuator doubles; [baseline 50655302715](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302715), job 156305787493, 6/6 CTest and extra brake/RT regression PASS; [SME 50655302820](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302820), job 156305787748, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Schema 615: 60 CAB1, 11 COMMON. Accepted only at isolated/static scope; actual RRS full build, SA3 physical dynamics, Joint and live TCP/key behavior NOT_RUN. Next separate 166/167 FIX semantic audit: do not copy VL60's -1 argument (clamped to reset); check whether separate control duplicates held 2 and whether a distinct feature is needed. No change to 166/167 accepted here. I04 hose commands later; progress 9/63. R5/master/WT32 untouched; use Medium if FIX contract ambiguous.


## M01-I04 — IMPLEMENTED / CI_PENDING

Base fe9ed7c957a45ca7e82712033337d606281cae67; upstream RRS v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1 (HEAD checked). Schema 615, 60 CAB1, 18 COMMON (141–146, 149–154, 164/165, 188–191). Seven hose commands, 189 rear IL only, in both native XML profiles. Switcher 0 disconnect/fix, 1 neutral/release, 2 unfix/connect; spring return 0/2→1; Shift/Ctrl+F1/F4/F5/F8/F9/F12/0 as original. Native startup publishes neutral independent of actual link/connect state. Missing/duplicate/nonfinite/fractional/out-of-range input, native disabled or wrong slot count → 1. applyHoseControl calls setControl(nullptr) then setExternalState immediately before each hose step; upstream preStep consumes pending flags and owns hold/release behavior. No new physical connection, pressure, flow, topology, geometry or ODE logic; 166/167 remain unregistered (RRS-UP-001). Local selective checkout: 5859 hose / 128 link combinations, 100 rod, 117 shutoff, 33173 cock assertions (container and actuator doubles); 1013 native preflight/TD, 20 XML/source contract, 37 Python codec, 12/207/70/46/14/567 brake/RT/SME PASS. Actual pinned Qt container and complete baseline CI PENDING; full RRS build, Joint, runtime keyboard/TCP/flow NOT_RUN. Stale valid endpoint command and geometry API migration remain OPEN. Next verify CI, then separate geometry API and remaining native control audit. Progress 9/63 until 02.3 acceptance. R5/master/WT32 untouched.

## M01-I04 — CI PASS (isolated/static scope)

Implementation e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae: [control access 50679362560](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362560), job 156381184203, log confirms 5859 hose checks / 128 startup combinations, 100 rod, 117 shutoff and 33173 cock checks with actual pinned upstream Qt container and actuator doubles; [baseline 50679362518](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362518), job 156381183964, 6/6 CTest and extra brake/RT regression SUCCESS; [SME 50679362583](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362583), job 156381184237, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Schema 615, 60 CAB1, 18 COMMON. Full RRS build, real hose/Joint dynamics, TCP/keyboard and transport freshness NOT_RUN. Next: separate geometry API and remaining native control audit. 166/167 deferred per RRS-UP-001, progress 9/63 until 02.3 acceptance. R5/master/WT32 untouched.


### M01-I05.15 — hose geometry CI checkpoint

CI VERIFIED (static contracts and isolated controls only), tested commit `cf46be248df0327bd0379de17d2c842633917c73`. Baseline run [50757778134](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778134), job 156629443682: 6/6 CTest, project contracts PASS (individual geometry test name not printed). Control access run [50757778177](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778177), job 156629444569: 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions (39249 total), 273 combinations. Seven spatial calls and four local XML configs implemented. TEMPORARY_VL60_GEOMETRY remains provisional; exact beta resource comparison, Joint module compatibility, full RRS build, live dynamics and animation NOT_RUN/OPEN. No acceptance of full 02.3 implied. Next: review remaining native control migration against current branch plan; preserve parallel STD work and R5.


### M01-I06 — СМЕ: статическая интеграция и CI (2026-12-21)

- COMMON 192 `CTRL_SME_FWD`, 193 `CTRL_SME_BWD`: Switcher 0/1/2, нейтраль 1, самовозврат; Shift/Ctrl + Minus/Equals. Оба профиля: 60 CAB1 + 20 COMMON.
- `stepSME` отключает legacy keys, использует проверку `hoseCommand`: 0 disconnect, 2 connect, иначе без новой команды; штатный шаг и транспорт VL80SME сохранены.
- Проверенный SHA `2c4bb1da40120cab65f841266ece2f0abbdcbadf`: [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549678) SUCCESS, 6/6 CTest, RT shadow 14; [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549650) SUCCESS, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions. Новый SME routing test статический; эти численные проверки не являются динамическими тестами СМЕ.
- Статус: STATIC_CI_VERIFIED; динамический тест команд СМЕ, полная сборка RRS, живой TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг M01-I06.11 — изолированный тест динамики команд СМЕ, затем приёмка M01. Архив R5 не изменять.


### M01-I06.16 — динамическая проверка СМЕ (2026-12-21)

SHA `295c390d872096696f3a6eb3b628b8970a92221a`: [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693709) SUCCESS, 166 SME assertions / 9 command combinations; 5859 hose, 100 rod, 117 shutoff, 33173 anglecock; [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693969) SUCCESS, 6/6 CTest. Реальные методы VL80SME и маршрутизация извлекаются из исходников, контейнер upstream RRS, граница LegacyKeyDevice/Device подменена. Проверены удержание, нейтраль, независимость, невалидные значения, конфликт, ready, число слотов и независимое подтверждение. M01-I06 ISOLATED_CI_VERIFIED. Полная сборка, реальный Device/Joint, TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг — сверка критериев приёмки M01/02.3, без автоматического закрытия открытых проверок. R5 неизменяем.


### M01-I07.4 — инвентаризация legacy (2026-12-21)

[CI 50799198104](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50799198104) SUCCESS, SHA c7c5c4f7d340904399a835b2f2a4621c292fac13. В vl80s/src 42 совпадения setControl: 39 nullptr, 3 VUV60 (vl80s-step-rheostatic-brake.cpp:295,514,547). Старых двухаргументных вызовов в полученном перечне не обнаружено. Сканер построчный, не AST; отдельная проверка многострочного вызова VUV60 и классификация vl80-equipment необходимы. Полная сборка и live NOT_RUN. Производственный код не изменён.

## M01-I07.7 — КМ-84, SOURCE_REVIEWED / PARTIAL

`vl80s-step-controls.cpp:265–269` передаёт 124/128/129/168 в insertReversHandle, setReversHandlePos, setMainHandlePos, setBrakeHandleLevel. `vl80s-step-power-control-circuit.cpp:117–134` сохраняет межсекционную блокировку и отключает legacy. Активный XML: 129 Switcher 0..7, SpringReturnLow=0, High=7, Ctrl+D reset=1; 128 Switcher 0..5 W/S, без явного reset Ctrl+S; 168 Axis 0..1 Speed=0.35 Q/E, без явного reset Ctrl+E. Старый обработчик имеет Ctrl+S и Ctrl+E, таймеры и возврат БВ→0, АП→РП. Эквивалентность штатного обработчика, модификаторов W и повторного применения отклонённых команд OPEN. Не менять физику. Следующий шаг I07.8: проверить pinned upstream Switcher/Axis и оба XML, затем выбрать исправления. Full build/live NOT_RUN.

## M01-I07.8 — SOURCE_REVIEWED / Ctrl+S IMPLEMENTED, CI_PENDING
Pinned upstream 894087875ce9277236f5fa391154b148a6758da1: viewer/IO-controller/src/{switcher,axis,range}-handler.cpp. Switcher spring return increments low index and decrements high index; 129 configuration matches БВ→0 and АП→РП. RangeHandler reads ResetKey/ResetModkey/PositionForReset; Switcher suppresses inc/dec on reset and first modifier-release event. Both XML profiles 128 now Ctrl+S reset=1 (7b84051, e9c30b6). Axis calls RangeHandler then still processes inc/dec; Ctrl+E reset not added until modifier matching and held-key behavior checked. No physical changes. Next I07.9 verify CI, key modifier implementation and Axis reset semantics; runtime NOT_RUN.

## M01-I07.9 — Ctrl+S CI PASS / Ctrl+E IMPLEMENTED
CI on e9c30b6: baseline 50801939068 SUCCESS, control access 50801939026 SUCCESS (workflow conclusions; live keyboard NOT_RUN). Pinned control-handler.cpp isKeyModifier(empty) returns !isAnyModifier; thus Axis ordinary E decrement does not execute while Ctrl held. RangeHandler reset supports Ctrl+E; both XML 168 now ResetKey KEY_E, ResetModkey Ctrl, PositionForReset 0 (c910afc, f7f43a3). Releasing Ctrl before E may resume ordinary decrement, bounded at zero; live behavior OPEN. No physics changes. Next I07.10 add explicit XML reset contract tests and verify CI on final changes.

## M01-I07.10 — reset contract tests IMPLEMENTED / CI_PENDING
Ctrl+E XML commit f7f43a3: baseline 50802681455 SUCCESS, control access 50802681516 SUCCESS. Added test_km84_native_reset_contract in 4751fc5: both profiles, unique IDs 128/129/168, type, reset key/modifier/value, bounds, ordinary decrement and 129 spring return. New test CI pending; live keyboard and full build NOT_RUN. Next I07.11 verify new CI and continue KM84 physical setter/SME interlock review.

## M01-I07.11 — reset contract CI PASS / KM84 interlocks SOURCE_REVIEWED
4751fc5: baseline 50803089860 SUCCESS; control access 50803090008 SUCCESS. km-84.cpp setters retain extraction only in neutral, main forced neutral if revers neutral or brake nonzero, revers forced forward if brake nonzero, main nonzero prevents backward departure and forward-to-neutral crossing, brake forced zero unless revers forward and main neutral. Native stepControls reapplies requested values every step; potential delayed acceptance after interlock release remains OPEN, especially SME forced removal. Do not change physical setters or command semantics without behavioral evidence. Next I07.12 inspect native request/observed feedback and SME ordering; full build/live NOT_RUN.

## M01-I07.12 — KM84/SME ordering SOURCE_MISMATCH / runtime OPEN
vl80s.cpp:128,130,132,134 orders stepControls → stepSME → stepCouplings → stepPowerControlCircuit. stepControls:265–269 reapplies requested KM84 values each cycle; stepSME:59–69 emits SME_NO_REVERS_HANDLE based on current insertion; power-control:117–134 subsequently forces brake/main/revers neutral and removes handle if peer inhibit. Thus persistent insertion request can transiently insert and publish inhibit before removal; actual peer dynamics NOT_RUN. vl80s-output.cpp:23–27 publishes observed physical KM84 state, not request; initClientInputSignal at startup is not continuous correction. Next I07.13 construct isolated sequence test, determine whether guard before native insertion using existing peer inhibit is sufficient; do not change SME topology, physics or global step order. Delayed acceptance policy remains OPEN.

## M01-I07.13 — characterization test IMPLEMENTED / CI_PENDING
80d89b9 adds test_km84_sme_order_characterization to tests/test_project_contracts.py: checks actual source ordering, unconditional insertion request, SME publication and later forced reset sequence. Static characterization only, not isolated dynamic reproduction. Next I07.14 verify CI and add executable production-fragment sequence test before changing routing. No production changes.

## M01-I07.14 — early SME inhibit IMPLEMENTED / CI_PENDING
80d89b9 characterization CI baseline 50806423823 and control access 50806423812 SUCCESS. ff14590 applies same existing raw getSignal ==1.0 peer inhibit before KM84 native commands, forces original neutral/removal sequence when inserted, skips native commands while inhibited. Late guard retained. 2b1c74d updates static contract; 4461d33 and 855224e extract and execute actual early routing against KM84 boundary double and production SME connector, four peer combinations, three ticks each, 60 planned assertions. CI pending, full dynamics NOT_RUN. Persistent request after inhibit release remains OPEN; no new latch or topology change. Next verify CI and address failures, then consolidate I07 acceptance scope.

## M01-I07.15 — early KM84 routing ISOLATED_CI_VERIFIED
Implementation/test SHA 855224e: control access run 50810155009 job 156805913284 SUCCESS, 60 KM84 +166 SME +5859 hose +100 rod +117 shutoff +33173 anglecock =39475 assertions. Baseline run 50810155055 job 156805914534 SUCCESS, 6/6 CTest, brake latch 12, RT substitution 207 (known defect retained), RT preparation 70. Boundary double, not full mechanical or two-section runtime. Persistent request after inhibit release remains OPEN. Next package: trace shield228 horn/whistle/sand downstream consumers and close I02 where supported; do not block on live tests until full integration. I07 remains partial pending remaining legacy review/live acceptance.

## M01-I02 downstream audit — partial
Verified shield228 actual preStep N014 × button -> N178 whistle, E57 horn, E36 sand; stepControls routes three native buttons, power-control circuit feeds N014 from shield215 and disables legacy. No consumers found in inspected step-power-control-circuit, step-pneumo-supply, step-sme, step-aux-machines, step-safety-devices, step-brakes-equipment, step-traction, signals/output or vl80s.h (EPK whistle is unrelated). Directory listing via fetch_file failed; exhaustive branch inventory not yet obtained. Do not infer absence across repository or invent pneumatic/sound consumers. Next obtain branch file inventory via CI scan of source/config, compare R5 and EP1M; preserve existing physical logic. I02 remains partial.

## I02 — downstream inventory CI_PENDING
26dd20f extends existing inventory workflow to scan source/config/resource names for shield228 N178/E57/E36 and horn/whistle/sand aliases. Read-only scan; no production changes. Next inspect workflow log, compare exact R5 and EP1M sources. No claim of exhaustive results before CI.

## I02 — inventory verified / inherited shield225 defect corrected
26dd20f inventory run 50812857240 and baseline 50812857071 SUCCESS. Sound publication in vl80s-sounds.cpp lines 23/24/81 references horn and sand_system (201/202/241); actual actuator command path still OPEN. Shield225 lines 51–55 drive N178 and E57 from TUMBLER_SVISTOK in both current branch and archive/vl80s-r3-r5. Corrected E57 to TUMBLER_TIFON in c937c23, static regression added, CI_PENDING. This is an inherited VL80S source defect, not an upstream RRS API defect. No changes to R5. Next verify CI, locate actual horn/sand actuator declarations and step path, compare EP1M. Full runtime NOT_RUN.

## I02 — inherited shield225 fix CI VERIFIED; actuator integration gap
EA76808 baseline 50813661917 and control access 50813661977 SUCCESS. Direct read vl80s-sounds.cpp confirms 201/202/241 assignments are block-commented; inventory is lexical and includes comments. vl80s.h lacks horn/sand_system declarations. EP1M devel-for-1.10.0 ep1m.h:324/327 declares TrainHorn per cab and shared SandingSystem; step-controls.cpp:189–194 ORs driver/assistant commands separately, 259–261 ORs sand buttons; step-pneumo-supply.cpp:29–30 includes their FL flow. VL80S is section-based; do not copy two-cab topology or bypass N014. Class initialization/config, pressure/flow and adhesion interface must be verified before implementing. No runtime claim. Next locate EP1M init/step actuator code and pinned core APIs; treat missing physical subsystem as separate implementation package, not merely migration of existing input.

## I02 — TrainHorn integration IMPLEMENTED / CI_PENDING
Per-section TrainHorn (parent this), default train-horn config, lockManualControl(true) as EP1M. Independent N178/E57 from shields225/228 ORed, FL pressure and flow integrated in stepPneumoSupply, sound IDs 201/202 uncommented. SHA 4c522ed. No audio files supplied yet; user will source VL80T ZDS_New recordings. SandingSystem remains pending: pinned core sanding-system.cpp stepKeysControl unconditionally overwrites is_sand from keyboard, Device::step calls it before ODE; EP1M uses external setSandDeliveryOn but no lock in this API. Need verify and use explicit native adapter or upstream fix, not silently bypass physics. 241 remains commented. Full build/live NOT_RUN. Next verify CI and audio resource layout, integrate sand safely.

## I02 — EP1M sanding port, IMPLEMENTED / CI_PENDING
149ec51: per-section SandingSystem, default config, provisional full bunker, E36 shield228/229 OR, FL pressure/flow, sound 241 restored. Thin subclass overrides only stepKeysControl to prevent pinned RRS keyboard overwrite; physical ODE unchanged. EP1M friction and payload integration not yet ported pending verification of VL80S psi lifecycle and payload configuration; no claim of adhesion support. Full build/live/audio NOT_RUN. Audio assets to be supplied later from ZDS_New. Next verify CI, add routing regression, integrate friction and mass safely.

## SOUND — дорожная карта (2026-12-21)

[План звуковой системы](RRS110_SOUND_DEVELOPMENT_PLAN_RU.md): SOUND-01A/STD-04c NEXT, 01B–10 OPEN. Сохранять 615, 60 CAB1 + 20 COMMON, существующие OUT и физику. На базе `6a598455494845937610c97415e2c86c2640f6c1` оба vehicle XML используют vl60; собственный sounds.xml пуст. Проверены порядок volume/pitch и счётчики RRS, архитектура событий ЭП1м и идеи TWS. Предложение по отдельной области звуков >=1400 не утверждено до аудита и проверки beta. I02 сохраняется отдельной задачей, базовый CI для 149ec51 SUCCESS (50814837989), inventory SUCCESS (50814841030); routing/build/live/audio не подтверждены. Никаких новых технических статусов приёмки. Сначала реестр и карта, затем нативные события, органы управления, реле/контакторы, вспомогательные машины, гибридный ТЭД, WAV/геометрия и живой тест.


## SOUND-01A.1 — legacy sound inventory (2026-12-21)

[Реестр](RRS110_SOUND_LEGACY_REGISTER.csv), commit 0957dec50e6e23fda4822dcbf9064ae45ab29847: 92 declared sound IDs, 46 active writers, 4 forced zero, 42 without active writer; no duplicate IDs in this enum. Lexical extraction excludes comments. VL60 binding CSV: active 297–299 unbound; 201/202/203/205/221 semantic mismatches. Binding semantics and live audio not verified. Native SoundManager unchanged; prioritize existing EP1M algorithms, STANDARD TED first; extended smoothing/crossfade deferred to separate optional task. Next SOUND-01A.2 inventory future apparatus and allocate collision-free IDs after capacity audit. No production changes, no new formal acceptance.


## SOUND-01A.2 — preliminary apparatus register

Candidate CSV: docs/RRS110_SOUND_CANDIDATES.csv (547f8451fcda68ebaeb85e440114627927fb275b). 119 rows: 42 control-state candidates, 6 native contactors, 1 K135 relay, 30 other state candidates, 34 EKG contacts deferred to avoid duplicate audio, 6 handle/key events. These are candidates, not 119 verified independent functions; shield215/216/228/229 and non-OUT devices still require audit. Current declared vector capacity 1400, 974 distinct numeric IDs in two headers including count constants, 426 numerical holes within vector (count constant excluded from hole calculation); 301–399 explicitly reserved, 1380–1399 numerically vacant. Holes are not approved allocations. No new sound IDs assigned, no vector expansion. Next SOUND-01A.3: verify actual XML consumers and native handle/contactors APIs, propose small first allocation within existing capacity. Native engine only; no code or runtime tests in this package. Formal acceptance 9/63 unchanged.


## SOUND-02A — native handle/key publication

Implementation dd670f2008d368be59a996a708f9d20a228d7fb9: IDs 1382/1383 PneumoBrakeLock LOCK_HANDLE_INSERTED/REMOVED; 1384/1385 AutoTrainStop KEY_INSERTED/REMOVED. Existing vector capacity unchanged. Five source/header/controller XML files checked for numeric collisions before allocation; complete consumer audit remains open. EP1M donor API confirmed, full compile/runtime and WAV bindings NOT_RUN. Four new publishers implemented, 50 active by previous lexical inventory plus four; formal acceptance 9/63. Next: verify CI, add native contactor sounds and KM84 handle events. No core changes.


## SOUND-04A — contactor and relay publication

Implementation d07aa8c364a8991771f050c85c1ef68ba1865a93: 1386–1389 LK51–54, 1390–1391 excitation contactors, 1392 K135. Native CHANGE_SOUND, null-safe publication, existing capacity unchanged. Five source/header/XML files checked for numeric collisions; full consumer audit, compile, CI and WAV binding remain open. 57 active publishers by previous inventory +11. Formal acceptance 9/63. Next verify native API/build and add KM84 handle events. No core or physics changes.


## SOUND-02B — KM84 handle audio

Implementation 025b5189634ef04a7f91bb979b22c48c3015195d. IDs 1380/1381 use existing is_revers_handle Trigger ON_SOUND/OFF_SOUND through ControllerKM84 getSoundState/getSoundSignal; original insertReversHandle and interlocks unchanged. NUM_SOUNDS 3->5, old indices preserved. 59 active publishers (46+13). Native Trigger startup/repeat behavior, full compile, CI and WAV bindings NOT_RUN. Next consolidate sound ID register and test native events before further expansion. Formal acceptance 9/63. Core and physics unchanged.


## SOUND-03A — existing shield audio discovery

Shield_223::stepSoundsSignals and Shield_224::stepSoundsSignals already publish 34 real Trigger ON/OFF channels for 17 controls, plus two forced-zero radio channels. ElectricModule::step invokes the publisher when analogSignal is non-null; actual pointer initialization/live execution still to verify. Prior 59 count covered central publisher only; 93 real source assignments across these three files, not a full project count. Preserve legacy numeric IDs; shield224 legacy FAN6/FAN5/FAN4/FAN3/FAN2/FAN1/COMPRESSOR/PHASESPLITTER actually map SIGNAL_LIGHTS/FAN4/FAN3/FAN2/FAN1/COMPRESSORS/PHASE_SPLITTER/AUX_MASHINES. No new code in this audit. First package control CI 50833582010 SUCCESS; baseline 50833581868 last observed in_progress. Next verify pointer initialization and add missing shield225–229 audio, after capacity audit. Formal 9/63.


## SOUND-03B — shield sound accessors

Implementation through a1dec7863aba842cc27f6539932f52a4ba07a0da: Shield_225/226/227/228/229 expose getTumblerSoundSignal(idx,event), bounds and ON/OFF checks, native Trigger state. 15+3+7+3+1=29 controls, 58 potential events. No global IDs allocated or publishers added; 93 previously discovered source assignments unchanged. Compile and runtime NOT_RUN. Next audit signal capacity and allocate bindings; do not expand array without approval. Formal acceptance 9/63.


## SOUND-03C — approved capacity extension

User approved 2400 signals. Implementation 9bdec9371c6fd30c2069ab6670ec71a155a372d9; test 37a01748f02fe5c82c4b04f8ac9705e683877883. Capacity 1400->2400, 987 previous numeric declarations below 1400 compared against pre-change headers, zero changes. 58 unique new IDs 1400–1457, one writer each; 942 tail reserve. Shield225 1400–1429, 226 1430–1435, 227 1436–1449, 228 1450–1455, 229 1456–1457. 151 discovered real source assignments across central and shield publishers, not full inventory. Static SDK compatibility partial per STD-04a/b; beta build, network capture, external clients, WAV and CI pending. No RRS core changes. Formal 9/63. Next CI and capacity regression, then shields215/216.


## SOUND-03D — breaker audio and regression repair

Baseline 50835557224 FAILED compiling shield228 test double missing Trigger sound API; control 50835557100 SUCCESS. Stub interface fixed 46a0578a39b61268e6edbbdbfd8e96958e4823e4 (no actual sound encoding tested). Implementation 05a93a0226560c669b99268720bb47eb040d57f8 adds native Trigger accessors and 38 publishers: shield215 VA1–14 IDs1458–1485; shield216 VA32–36 IDs1486–1495. No breaker logic change. 189 discovered source assignments, reserve1496–2399. New CI/full compile/live pending. Formal 9/63. Next verify CI and breaker address contracts.


## SOUND-04B — apparatus state audio mirrors

Baseline 50836062598 and inventory 50836062724 SUCCESS for 05a93a0. New implementation 721051f3a650b4f5c727d1980798d2c6066868aa adds eight audio-only Trigger mirrors: 1496–1499 contactors31–34, 1500/1501 brake switch brake/traction position predicates, 1502/1503 TRT153/155 trip state. First observation uses native setInitState, missing device resets initialization; no physical state writes. Brake switch predicates may emit departure and arrival events; verify desired acoustic behavior, not independent 49/50 physical states. Sampling can miss intermediate transitions. 197 discovered source assignments, reserve1504–2399. New CI/full compile/audio NOT_RUN. Next static and native Trigger regression, remaining relay inventory. Formal 9/63.


## SOUND-04C — protection relay audio

Previous baseline 50836367510 and inventory 50836367623 SUCCESS. Implementation 0b6a9a082d0747d4ed5aa34485e309245aa41818: eight additional audio-only Trigger mirrors for actual latched protection flags RMT, RP1–4, BRD61/62, RZ88, IDs1504–1511. Trip/reset transitions, silent initial observation. These are protection model states, not independently modeled coil motion. EKG204/AUX113 and remaining relay candidates deferred pending semantics. 205 discovered source assignments; reserve1512–2399. New CI/full compile/WAV NOT_RUN. Formal 9/63. Next verify native mirror contracts and remaining apparatus or SOUND-05.


## SOUND-05A — auxiliary machines

Previous baseline 50836710793 and inventory 50836710154 SUCCESS. EP1M uses MotorFan LOW_FREQ/HIGH_FREQ, VL80S uses ACMotorFan single sound channel; pinned ACMotorFan ignores idx, supports RegulateSoundByOnOff/Pitch. Do not copy dual-speed channels blindly. Existing VL80OilPump getSoundSignal published at1512 in ddc71c86db84bb148477bfa226313d90ae06b8fd, no physics change. 206 discovered source assignments, reserve1513–2399. New CI/full compile/WAV pending. Next audit actual fan config and auxiliary compressor, oil pump pitch range and resource binding. Formal 9/63.


## SOUND-05B — fan sound configuration audit

Previous baseline 50837044872 and inventory 50837045492 SUCCESS. Existing motor-fan-vl80s.xml and initAuxMachines already set RegulateSoundByOnOff=false and RegulateSoundByPitch=true. Pinned ACMotorFan sound state threshold 0.5*omega0, pitch omega/omega0. No physics or fan config change needed. Static regression test c7c66e171643604d68538fd94ad66a32d3d2f83d added for four fan publishers and oil pump. Auxiliary compressor KB-1V/P11M is physically modeled and stepped; exact native Compressor sound API not located at attempted pinned path, nominal sound reference speed not established, deferred rather than inventing. 206 sources unchanged, formal9/63. Next SOUND-06A or resolve auxiliary compressor SDK source. New test CI pending.


## SOUND-06A — штатные скоростные диапазоны ТЭД

Предыдущий CI: baseline 50837570733, control 50837570774 SUCCESS. Перенесены 68 публикаций ЭП1м (донор 471ff31e), ID1513–1580, условие любого из четырех traction_motor с abs(getAncorCurrent()) >=100 A, скорость abs(velocity)*Physics::kmh. Первый диапазон (0.5;6], далее шаг 2 км/ч до138, последний >138. Сохранены формулы первого диапазона до акустической калибровки. Код 309e6e6, совместимость getter 438981b, статический тест c88d039. 274 обнаруженных публикации, резерв1581–2399. Новые WAV, полная сборка, воспроизведение, проверка РТ и новый CI пока не подтверждены. CROSSFADE отложен. Формальная приемка 9/63. Далее проверка CI и SOUND-07.


## SOUND-07A — пневматические аппараты

CI предыдущего SOUND-06A: baseline 50838521134, control 50838521224 SUCCESS. По штатным интерфейсам RRS (8940878) добавлено 48 публикаций: семь концевых кранов (открытие, закрытие, выпуск из рукава), семь рукавов (соединение, разъединение, выпуск из магистрали), два вентиля ВЗ104/КЭП6 (открытие, закрытие, выпуск). ID1581–1628, код 6d4ebe49d409a4cb54d93c027dd0a2cfa05f5550. CHANGE_SOUND не дублируется с OPEN/CLOSE. 322 обнаруженные публикации, резерв1629–2399. Новый CI, полная сборка, WAV и акустика не проверены. Далее SOUND-07B: РТ и остальные приборы, статический тест пневматики. Формальная приемка 9/63.


## SOUND-07B — разобщительные краны

Предыдущий CI baseline 50839862961, inventory 50839863026 SUCCESS. Добавлены девять штатных публикаций PneumoShutoffValve для shutoff_pant, shutoff_ad_bp, shutoff_ad_il, ID1629–1637, код b5eaf871250525547e067cfc2ff0bbc4f8ff3f34. Статический тест всех 57 новых пневматических каналов 8f2720adcaae2d1a1c4cf8d8300ff949f078ab18. 331 обнаруженная публикация, резерв1638–2399. Воздухораспределитель: точный SDK заголовок пока не найден; РТ: отдельный алгоритм не добавлен, существующие контакторы и вентиляторы уже озвучены, требуется аудит генераторного тока. Новый CI и полная сборка не подтверждены. Далее SOUND-07C, РТ. Формальная приемка 9/63.


## SOUND-07B — разобщительные краны и проверка РТ

Предыдущий CI 50839862961/50839863026 SUCCESS. В рабочей ветке обнаружены уже добавленные девять штатных публикаций PneumoShutoffValve 1629–1637; повторно не записывались. Добавлен статический тест всех 57 пневматических каналов 19830452619977f713f71eb2d2c967d18d3131ba. В stepRheostaticBrake фактический ток якоря traction_motor используется для brake_resistor[i]->setCurrent(std::abs(...)); существующий SOUND-06A уже использует абсолютный ток этих же двигателей, поэтому отдельный дублирующий канал ТЭД не нужен. Акустическое отличие РТ, охлаждение резисторов и воздухораспределитель остаются OPEN. 331 обнаруженная публикация, резерв1638–2399. Новый CI и полная сборка не подтверждены. Формальная приемка9/63.


## SOUND-07C — защиты реостатного тормоза (2026-12-21)

База `cbce7ee8b8de9518f7b925ff5dd68925a5179fd1`. SOUND-07B: тестовый коммит 19830452619977f713f71eb2d2c967d18d3131ba, [baseline 50841561480](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561480) и [control access 50841561541](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561541) SUCCESS.

Добавлены шесть локальных звуковых зеркал фактических защёлок защиты РТ: РПТ1–4 (1638–1641), РТВ1 (1642), РТВ2 (1643), без записи в физику, команды и СМЕ. Это события изменения модельных флагов, а не отдельно испытанная механика реле. Суммарный rt_protection_trip и удалённая защита не озвучиваются повторно. 337 обнаруженных публикаций, резерв 1644–2399 (756 адресов); 2400 сигналов, 60 CAB1 + 20 COMMON и прежние ID сохранены. Общий helper `vl80-apparatus-sound.h` сбрасывает звуковой Trigger при повторной доступности: upstream setInitState не сбрасывает старый счетчик. Штатный SoundManager и физика не изменены.

Точный API ВР483 найден в RRS 8940878: simulator/device/include/airdistributor.h и simulator/vr483/{include/vr483.h,src/vr483.cpp}; специализированного звукового интерфейса нет. QBC = Q_kdr_bc + Q_sr_bc_fast + Q_sr_bc_slow − Q_bc_atm; нет публичного независимого расхода атмосферного выпуска. Не имитировать весь выпуск из QBC или QBP без отдельной проверки. БТР171 не имеет звукового API, отдельный звук резистора/охлаждения требует подтверждения реального источника. МК основной уже использует ACMotorCompressor::getSoundSignal, локальный вспомогательный Compressor KB-1V не имеет собственного звукового API. ТЭД, ЛК/46–47 и вентиляторы не дублировать.

Тесты: статический контракт ID/слотов; изолированный C++17 тест реального upstream Trigger на 22 зеркалах (инициализация, удержание, переходы, циклический счётчик, исчезновение и возврат, независимость) в control-access workflow. CI для [50c51ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50c51ee46e09502ae5a4e9b78d818846f38fb4e0): [baseline 50843605679](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605679), [inventory 50843605622](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605622), [SME 50843605670](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605670), [control access 50843605664](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605664) — SUCCESS. Job 156921925986: реальный upstream Trigger, 22 зеркала, startup/hold/counter/wrap/reconnect/independence PASS; 60 KM84, 166 SME, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions PASS. SOUND-07C ISOLATED_CI_VERIFIED. Изолированная проверка не заменяет полную сборку SDK и прослушивание.  полный SDK/build, WAV, акустика NOT_RUN; формальная приёмка 9/63. Далее: проверить CI; SOUND-07D — сверить оставшиеся штатные ЭПК/КЛУБ сигналы и реестр публикаций, затем SOUND-08A (карта WAV, без переключения SoundDir до минимального полного банка). Рекомендуемый Sol Medium; повышение только для отдельного исследования ядра/неоднозначной акустики.


## SOUND-07D — итог / следующий этап

Статус: STATIC_AUDIT_AND_CI_VERIFIED (резервирование, не активация КЛУБ). Технический коммит `77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43`: baseline 50851181162, control access 50851181091, legacy inventory 50851181137 — SUCCESS. ID 1644/1645 уникальны в vl80s-signals.h и безусловно обнуляются. 337 действующих публикаций, 2 зарезервированных, хвост 1646–2399 (754), массив 2400. ЭПК 297–299/1384–1385 сохранены. Полная сборка SDK, прослушивание и активация КЛУБ NOT_RUN; формальная приёмка не изменена (9/63). Далее SOUND-08A: инвентаризация WAV/XML, карта SignalID → ресурс → источник/лицензия → режим/позиция; не переключать SoundDir до готовности минимального банка. Работать в Instant небольшими пакетами. Архив R5 и ядро не менять.


## SOUND-08A.3a — аудит штатных звуковых интерфейсов

Закреплённый RRS 894087875ce9277236f5fa391154b148a6758da1: ACMotorFan и ACMotorCompressor имеют один sound_state, состояние по питанию либо порогу 0.5 omega0, pitch=Y[0]/omega0; локальный VL80PhaseSplitter имеет порог 0.35 omega0 и pitch clamp 0..1.2. TrainHorn имеет штатные сигналы. SoundManager читает Filename, LocalPosition, PlayOnStart и применяет volume/pitch. Не изменять ядро. Следующий шаг SOUND-08A.3b: проверить публичные getters оборотов/питания и контракт событий, затем реализовать локальные START/STOP без дублирования LOOP. WAV не блокируют код. Статический аудит, сборка/акустика NOT_RUN; формальная приёмка 9/63 без изменений.


## SOUND-08A.3b — публичный контракт вспомогательных машин

STATIC_AUDITED: ACMotorFan/ACMotorCompressor публично предоставляют isPowered(), getSoundState(), getSoundSignal(); вентилятор также isReady(). Отдельного getOmega() в этих классах нет. VL80PhaseSplitter предоставляет isPowered(), isReady(), getOmega(), getSoundState(), getSoundSignal(). Для локальных START/STOP использовать фронты фактического isPowered(), а не команды щитков; первоначальное состояние синхронизировать без ложного события. Существующие LOOP 244–249 сохранить; 12 дополнительных каналов пока не выделены. Отключение питания не равно остановке ротора; STOP означает начало выбега. Далее SOUND-08A.4a — локальный детектор переходов и изолированные тесты, проверить штатное кодирование событий перед публикацией. Ядро RRS не менять. Сборка и прослушивание NOT_RUN; приёмка 9/63 без изменений.


## SOUND-08A.4a — локальный детектор START/STOP

IMPLEMENTED_CI_PENDING: AuxiliaryPowerSound в vl80-apparatus-sound.h хранит два независимых native sound_state_t счётчика; первый sample без события, фронты питания, удержание, wrap и повторная доступность. Trigger::ON_SOUND/OFF_SOUND являются уровнем, не отдельными счётчиками, поэтому для раздельных событий используется штатный sound_state_t::play(). Расширен существующий CI-тест apparatus_sound_behavior.cpp для шести машин. Публикация SignalID ещё не подключена, LOOP не изменён. Далее проверить CI и интегрировать в VL80s. Полная сборка/звук NOT_RUN; приёмка 9/63.


## SOUND-08A.4b — интеграция START/STOP в ВЛ80С

IMPLEMENTED_CI_PENDING: шесть независимых детекторов на секцию; 1646–1657 (МВ1–4, МК, ФР, пары START/STOP), питание из isPowered(), существующие LOOP 244–249 без изменений. Массив 2400, хвост 1658–2399 (742). XML/WAV ещё не подключены. Предыдущий 08A.4a: baseline 50872150478 и legacy 50872150603 SUCCESS, control access 50872150437 на момент проверки IN_PROGRESS. Далее CI и проверка XML/публикаций. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро и R5 не изменены.


## SOUND-08A.4c — CI и проект XML вспомогательных машин

Коммит 5f1f1a33b646899ac4cfed42d8ab435bf241fcb2: baseline 50872337493, control access 50872337593, legacy 50872337558, SME 50872337552 SUCCESS. Изолированные проверки подтверждены, полная сборка/прослушивание NOT_RUN. Создан docs/sound-drafts/auxiliary-sounds.xml (18 привязок, 12 событий + 6 LOOP), не активный банк. Имена MV/MK по TWS, FR-start/loop/stop предложены (FR-pusk/stop из TWS требуют согласования); координаты 0 0 0 и gain 1 временные, не физическая калибровка. SoundDir и активный sounds.xml не изменены. Карта дополнена 12 публикациями. Далее SOUND-08A.5a — проверить звуковые переходы свистка/тифона штатного TrainHorn и реализовать локальные события при необходимости. Приёмка 9/63.


## SOUND-08A.5a — свисток и тифон START/STOP

IMPLEMENTED_CI_PENDING: TrainHorn штатно публикует уровень команды и volume=clamp(pFL/p_nom,0,1), два LOOP 201/202 сохранены. Добавлены локальные независимые события 1658–1661, фронты native state при положительной громкости, громкость события фиксируется при переходе. При нулевом давлении STOP может быть неслышимым; акустическая настройка OPEN. Тест расширен на громкость события. Хвост 1662–2399 (738). XML не активирован. Далее CI и черновые привязки. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро не изменено.


## SOUND-08A.5b — черновой XML свистка и тифона

Создан docs/sound-drafts/horn-sounds.xml: 6 уникальных привязок, 201/202 LOOP и 1658–1661 START/STOP. Имена по TWS, координаты и gain предварительные. Активный SoundDir не изменён. Карта публикаций дополнена четырьмя событиями. CI 5b98238: SME 50878135809 и legacy 50878135813 SUCCESS; control access 50878135911 и baseline 50878135953 IN_PROGRESS на момент проверки. Далее SOUND-08A.6a — отдельный слой перестука колёс; существующий шум движения и ТЭД не дублировать. Полная сборка/прослушивание NOT_RUN; приёмка 9/63.


## SOUND-08A.6a — независимый перестук колёс

IMPLEMENTED_CI_PENDING: WheelClatterBand, 14 ID 1662–1675, абсолютная скорость, один активный диапазон, старт 5 км/ч, выключение ниже 4.5, гистерезис ±0.5 на границах, последний диапазон насыщается выше 140, нечисловая скорость выключает слой. Тесты границ, обратного движения, остановки, всех диапазонов. Штатные ТЭД и шум движения сохранены. Параметры предварительные; не моделирует реальные стыки пути. Horn 5b98238: все четыре CI SUCCESS. Хвост 1676–2399 (724). Далее CI и XML перестука. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.


## SOUND-08A.6b — XML перестука и актуализация плана

DRAFT: docs/sound-drafts/wheel-clatter-sounds.xml, 14 уникальных LOOP 1662–1675; Perestuk/5-10.wav ... 130-140.wav. Координаты и gain предварительные. Активный банк не изменён. Всего 38 черновых привязок (18 auxiliary + 6 horn + 14 clatter). Реестр дополнен 14 индексными публикациями. 927dd3e: SME 50878655589 и legacy 50878655631 SUCCESS; baseline 50878655598 и control access 50878655575 IN_PROGRESS при проверке. SOUND-08A.4b и 08A.5a четыре CI SUCCESS каждый; полный SDK и прослушивание NOT_RUN. Хвост 1676–2399 (724), приёмка 9/63. Далее SOUND-08A.7a — аудит оставшихся пневматических и электрических звуков, без дублирования существующих writers; приоритет коду, ядро/R5 не менять.


## SOUND-08A.7a — аудит аппаратов и масляный насос

927dd3e: baseline 50878655598, control 50878655575, SME 50878655589, legacy 50878655631 SUCCESS. Краны 395 (6), 254 (3), блокировка (5), токоприёмник и ГВ уже публикуют native sounds; не дублировать. VL80OilPump: публичный isPowered, native LOOP по omega > 0.20 omega_nom, pitch по speed_ratio. Добавлены START/STOP 1676/1677 через проверенный локальный детектор, LOOP сохранён. IMPLEMENTED_CI_PENDING. Хвост 1678–2399 (722). Вспомогательный компрессор: обнаружены aux_compr и aux_compr_motor, но точный upstream compressor.h по первому пути не найден (404); далее уточнить API и фактическую скорость/питание, не использовать тумблер как звук мотора. Полный SDK/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.


## SOUND-08A.7b — КБ-1В / П11М

IMPLEMENTED_CI_PENDING: local compressor.h getOmega() returns input shaft speed getY(0)*ip; P11M Unom=50 V, KB-1V ip=6.2. Mirror actual U_aux_compr before motor input, no physics writes. START/LOOP/STOP 1678–1680. Acoustic provisional thresholds U>1 V, omega>5 rad/s, reference 100 rad/s, pitch 0.5–1.5; not claimed nominal RPM. Invalid values silence/reset. Existing tumbler sounds preserved. Tail 1681–2399 (719). Next verify CI and XML/register oil pump + KB-1V; full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.7c — XML масляного насоса и КБ-1В

DRAFT: docs/sound-drafts/oil-pump-aux-compressor-sounds.xml, 6 unique bindings 1512,1676–1680. 44 draft bindings total; 33 new IDs and 11 legacy IDs. Register appended 5 publications. Oil pump f7be5cc all four CI SUCCESS (SME 50879131102, legacy 50879125758, baseline 50879125760, control 50879125852). KB-1V 3b3104b legacy 50879923345 SUCCESS; SME 50879923398, baseline 50879923391, control 50879923412 IN_PROGRESS at check. Active SoundDir unchanged; provisional gain/position/filenames. Tail 1681–2399 (719). Next SOUND-08A.8a audit actual wheel slip/brake friction and coupling state APIs; no synthetic events from command alone. Full SDK/listening NOT_RUN; acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8a — трение тормозных колодок

IMPLEMENTED_CI_PENDING: native BrakeMech getBrakeTorque(0/1), wheel_omega[0..3], independent bogie LOOP 1681/1682. Acoustic proxy sum abs(M*omega), mute <=100 W, gain sqrt(P/100000) clamped to 1, fixed pitch. Provisional calibration, not measured acoustics. No physics feedback, pure RT without shoe torque silent, stationary wheels silent. Tests zero torque/speed, reverse, saturation. Tail 1683–2399 (717). Next verify native codec parameter order, CI and XML; then wheel slip audit. Full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8b.1 — исправление native codec

Pinned RRS common-headers/sound-signal.h: createSoundSignal(char state,float volume,float pitch=1). Исправлены локальные ошибки порядка аргументов: brake friction gain -> volume, pitch=1; KB-1V volume=0.999, ratio -> pitch. Добавлены native codec roundtrip assertions. CI_PENDING; полный SDK/listening NOT_RUN. Vehicle API предоставляет velocity, wheel_omega, rk, Q_a/Q_r; для юза требуется сверить знаки и фактическую формулу slip в ядре read-only, не считать нормальное упругое проскальзывание юзом. Новых ID нет, хвост 1683–2399 (717). Далее SOUND-08A.8b.2 audit wheel-rail slip convention. Core/R5 unchanged; acceptance 9/63.


## SOUND-08A.8b.2 — звук юза

IMPLEMENTED_CI_PENDING. Pinned Vehicle:: integration slip=w*rk[i]-v, friction reduced psi/(1+tanh(abs_slip)). Local wheelSlideGain uses signed speed deficit in direction of travel, min body speed 0.5 m/s, acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((deficit-deadband)/3,0,1). Provisional acoustic calibration, not adhesion physics. Max of two axles per bogie; IDs 1683/1684, codec state/volume/pitch. Tests rolling, small slip, overspeed, locked wheel both directions, standstill, partial slide, invalid radius. Tail 1685–2399 (715). Next CI and traction slip audio. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.8c — звук боксования

IMPLEMENTED_CI_PENDING: wheelSpinGain uses actual Q_a[axle+1] from traction motor torque, requires torque and omega same sign, signed excess omega*r-v in rotation direction, supports standstill spin. Same provisional acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((excess-deadband)/3,0,1). Independent bogie max, IDs 1685/1686. Tests rolling, small slip, both directions, standstill, zero/opposing torque, slide. Opposite-direction wheel rotation may overlap slide audio; runtime calibration OPEN. Previous 74cbbf0 baseline and legacy SUCCESS, control pending at check. Tail 1687–2399 (713). Next coupling native API audit, CI and XML/register. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.8d — СА-3

IMPLEMENTED_CI_PENDING: pinned Coupling isCoupled/getCurrentForce/getCurrentShift; JointCouplingSA3 signed shift positive tension, negative compression. Local CouplingSound per end, events connect/disconnect/tension/compression IDs 1687–1694. Initial sync silent, force entry >10 kN, release <5 kN, gain abs(force)/100 kN capped .999; provisional acoustic calibration. Suppress load event on connection transition; uncoupled compression possible. Both vehicles may publish same joint event; spatial duplicate mitigation OPEN, no core changes. Tests initial sync, sustained load, reversal, coupling, loss availability. Tail 1695–2399 (705). Next CI, XML/register, mechanical regression. Full SDK/listening NOT_RUN, acceptance 9/63, R5 unchanged.


## SOUND-08A.8e — механические XML-привязки

STATIC_DRAFT_VERIFIED: 14 unique header IDs 1681–1694, 6 LOOP + 8 event bindings; all five draft XML files contain 58 distinct IDs (47 new, 11 existing). Register +14. CI 4124fba SME 50882661431 and legacy 50882661408 SUCCESS; baseline 50882661421 and control 50882661394 IN_PROGRESS at check. Active bank unchanged. Next SOUND-08A.8e.2 verify completed CI, inspect actual wheel/radius indexing and codec saturation, resolve failures before further features. Full SDK/listening NOT_RUN; provisional positions/gain, duplicate joint events OPEN. Tail 1695–2399 (705), acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8e.2 — изолированная регрессия механических звуков

ISOLATED_CI_VERIFIED: technical 4124fba all four SUCCESS: SME 50882661431, legacy 50882661408, control 50882661394, baseline 50882661421. Static indexing verified against vl80s-step-brakes-equipment.cpp (FWD wheel_omega[0,1], BWD [2,3], Q_r[1..4]), vl80s-step-traction.cpp Q_a[i+1], pinned Vehicle:: wheel loop rk[i] and incremented Qa/Qr iterators. Native sound-signal.h clamps volume to 0.999 and pitch 0.49..2.0; gain=1 safe. 58 draft IDs unique, 705 tail reserve. Full locomotive SDK build/listening NOT_RUN; opposite rotation overlap, duplicated joint events and acoustic calibration OPEN. Next SOUND-08A.9a audit existing electrical apparatus and pneumatic sound coverage against EP1M/VL60, prioritize missing actual-state publications; no core or R5 changes. Acceptance 9/63.


## SOUND-08A.9a — аудит электрических аппаратов

STATIC_AUDITED: 35 existing publications across LK51–54 (4), excitation 46–47 (2), contactors 31–34 (4), K135 (1), brake switch (2), TRT153/155 (2), RMT (1), RP1–4 (4), BRD61/62 (2), RZ88 (1), RPT1–4 (4), RTV1/2 (2), VZ104 (3), KEP6 (3). Native Trigger/Relay/valve or actual-state mirrors. EKG one/auto, reversor, pantograph and GV also already published; no duplicate implementation. This is source coverage, not WAV/runtime acceptance. Next SOUND-08A.9b inspect remaining actual apparatus state fields and native API; compare EP1M/VL60 semantics before assigning IDs. Draft bindings 58 = 49 new IDs 1646–1694 + 9 existing (corrects earlier 47/11 count). Tail 1695–2399 (705). No code changes, core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.9b — контакторы охлаждения

IMPLEMENTED_CI_PENDING: actual VL80TransformerCoolingControl getters 129/130/133/247 -> independent native Trigger mirrors 22–25, IDs 1695–1698. Existing 22 mirrors preserved, test arrays expanded to 26. No command-derived synthetic relay states, no motor audio replacement. Tail 1699–2399 (701). Next verify CI and audit EKG/reversor. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9c — привод ЭКГ

IMPLEMENTED_CI_PENDING: existing native ONE/AUTO events on completed mechanical commutation preserved. New ID 1699 LOOP uses local isDriveMoving(): dir != 0, timer started, no stuck fault. Discrete movement proxy, not measured RPM; no physics changes. Reversor KM handle and brake switch publications preserved; physical reversor audit remains open. Tail 1700–2399 (700). Next verify CI and pneumatic coverage. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9d — пневматические аппараты

IMPLEMENTED_CI_PENDING: 71 existing publications (7 cocks and 7 hoses x3, 2 electrovalves x3, 3 shutoffs x3, 395 x6, 254 x3, brake lock x5). Pinned PneumoRelay::preStep QFL=-Qfill, QPIPE=Qfill-Qatm; local relayExhaustGain recovers Qatm=-QFL-QPIPE, ID1700 LOOP, provisional reference .005 native flow units, deadband 1e-6. Tests fill, reverse transfer, zero, exhaust, saturation. AirDistributor exhaust not inferred until concrete module balance audited. Tail 1701–2399 (699). Next donor comparison and AD audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9e.1 — исправление контракта регрессии

Baseline 50883998216 on 72730a7 FAILED: test_rt_protection_sound_contract hardcoded 22 observers after 9b expanded to 26. Updated active tests/test_project_contracts.py to require 26 slots and verify all four cooling IDs, unique publications and actual getters, preserving old RT assertions. No production changes. EP1M donor relay.wav and revers*.wav, VL60 ekg-8g_rp.wav / ekg-8g_auto.wav are resource candidates only; no numeric ID copying. Next verify CI before 9e.2 semantic comparison / VR483 audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9e.2 — VR483 atmospheric exhaust audit

STATIC_AUDITED: pinned AirDist483 preStep computes local Q_kdr_atm, Q_kdr_atm_dop, Q_bc_atm. External AirDistributor API exposes only BP/BC/SR flows. Summing QBP+QBC+QSR+Q[RK]+Q[ZK]+Q[KDR] cancels internal transfers and equals negative total atmospheric exhaust; internal storage flows are private, so external balance alone is insufficient. No synthetic exhaust publication, no new ID. Upstream proposal (not defect): expose actual total atmospheric exhaust or native sound signal in AirDist483; author owns core. Baseline 50884266269 SUCCESS on 90cbbae; control 50884266378 pending at audit. Next 9f inspect physical reversor and remaining actual-state gaps; 9g XML/regression. Tail 1701–2399 (699), full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.9f — physical reversor boundary

STATIC_AUDITED: tractionDirection() maps traction_cmd_revers_pos directly to -1/0/+1; tractionFieldBeta() maps OP1/2/3 to field ratios. No independent physical reversor state in VL80s owner or active reversor model in tree. KM84 handle sounds are not physical power reversor events. Brake switch actual position mirrors slots 4/5 already exist. Do not synthesize physical reversor sound from command; future separate locomotive equipment modeling task (not upstream defect), including actual position, transition and interlocks, requires electrical design review. No new ID or production change. Baseline 50884266269 and control 50884266378 SUCCESS on 90cbbae. Next 9g consolidate six new IDs 1695–1700 XML and publication register, verify codec and CI. Tail 1701–2399 (699); full SDK/listening NOT_RUN, acceptance 9/63.

## PRE-01-FIX01 — Linux source build verified

На `29d9c0b087e23728b67ff4f31d83354a255c71d4` [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129), job 157137421413: configure, compile и загрузка артефакта успешны. RRS v1.10.0-devel pinned, Release, BUILD_TESTING=OFF, VL80_ENABLE_KLUB=OFF. Исправления [b670298](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b67029895c93efd7f13cd82bc0b4467d121ca389) и [b5abd02](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b5abd0298362506b4b64194a19416a7790df155e); предыдущий блокирующий Linux compile FAIL остаётся в истории. PRE-02, Windows SDK, КЛУБ ON и формальная приёмка не подтверждены этим запуском.
