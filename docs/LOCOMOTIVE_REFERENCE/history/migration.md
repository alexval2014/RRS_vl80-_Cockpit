# Миграция 1.10.0: SDK, API, базовые сборки — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [01-architecture.md](../01-architecture.md) · [16-validation.md](../16-validation.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS110 — план миграции ВЛ80С на RRS 1.10.0 (PLANNED / NOT_STARTED)

База постановки `f024012d3113e2cc41df969e59b9904ddb4e5988`; целевой исходный контракт RRS `894087875ce9277236f5fa391154b148a6758da1`; эталон EP1m `471ff31e087970f61b6f76b828763c627ea53248`. Подготовлен [план на 63 микроэтапа](../../../docs/RRS110_VL80S_MIGRATION_PLAN_RU.md), [очередь и журнал](../../../docs/RRS110_PROGRESS.md). Начать с RRS110-00.1 после команды пользователя. Выявленные ранее vc_inputs, TYPE30 params_size, TYPE39, Float/Qt/LZ4 различия не исправлены; SDK/релиз, сборка и live OPEN. Instant — узкие механические этапы, Sol Medium/High при неразрешённых API/ABI/порядке шага. Действующие KLUB/BI/RT статусы сохранены, не закрыты. R5/master/WT32 не менять; программный код не изменён.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS110-00.1 — STATIC_PASS

База 1e288851f82bfb21d58608d31ddd2a8acd3e0158. [Манифест](../../../docs/RRS110_BASELINE.md), полный инвентарь blob SHA. Исторический CI 50619460233 SUCCESS; сборка/live NOT_RUN. Рабочая ветка прежняя; R5/master/WT32 не менять. Далее RRS110-00.2: фактический SDK, Qt, compiler, ABI, релиз. G0 OPEN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-00.2 — SOURCE_REVIEWED / BLOCKED

[Аудит SDK](../../../docs/RRS110_SDK_AUDIT.md): RRS upstream 1.9.4, CMake 3.29, GCC/MinGW >=13.1 Windows, Qt6; network не экспортируется проверенным CMake. Фактический SDK/ABI OPEN. Следующий независимый этап 00.3, G0 OPEN; 00.2 не закрыт. Код не изменён.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS110 — обязательная фиксация целевой ветки

Указание пользователя 2026-12-20: выполнять портирование исключительно на `maisvendoo/RRS:v1.10.0-devel`, проверенный SHA `894087875ce9277236f5fa391154b148a6758da1` (на дату проверки). 1.9.x в CMake — числовые метаданные, не SDK-цель. Проверять HEAD upstream на каждом этапе; изучать изменения при движении ветки. Не считать отсутствие установленного релиза блокировкой сборки непосредственно с исходниками devel. См. docs/RRS110_SDK_AUDIT.md.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-00.3 — CI baseline pending

Добавлен отдельный workflow `.github/workflows/rrs110-regression.yml`: пять CTest групп с Qt6 и пять дополнительных автономных C++ тестов. Ubuntu 24.04 — среда тестирования, не целевой ABI RRS. Старый SME workflow сохранён. Результат нового запуска PENDING; 00.3 IN_PROGRESS, G0 OPEN. Следующее действие — проверить jobs/logs, не переходить к 00.4 до фиксации результата. Цель v1.10.0-devel SHA 894087875ce9277236f5fa391154b148a6758da1.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-00.3 — PASS (standalone baseline)

CI [50624890393](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50624890393), job 156210528838, tested SHA ecebd1fcccce0180de555de0259f3be0e3cba3c9. CTest 5/5, additional C++ 5/5. Qt 6.4.2, GCC 13.3.0, CMake 3.31.6, Python 3.12.3, Ubuntu 24.04. RT substitution characterization retains known startup defect. Artifact 17365945975. [Report](../../../docs/RRS110_REGRESSION_BASELINE.md). Next 00.4: baseline build with pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1. G0 OPEN, SDK ABI/runtime NOT_RUN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-00.4 — baseline build PENDING

Добавлен `.github/workflows/rrs110-upstream-build.yml`, pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1. Ubuntu 24.04, source mode, KLUB OFF (базовый профиль), без исправлений production. Configure/build logs сохраняются даже при ошибках. Windows/Debian/EP1m control/KLUB ON/runtime NOT_RUN. Следующее действие: прочитать CI и классифицировать ошибки, G0 OPEN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-00.4 — Linux baseline captured / BUILD_FAIL

Run [50625122095](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50625122095), tested SHA 99d8dd9db51c2b970c7df1e2eca1731d2c84c410, upstream 894087875ce9277236f5fa391154b148a6758da1. Configure PASS; compile FAIL; artifact upload PASS. 48 compiler diagnostics captured. Old control API and pneumatic hose/cock geometry API. KLUB OFF; Windows/Debian/EP1M control and runtime NOT_RUN. Baseline evidence captured; 00.4 PARTIAL (platform checks pending), G0 OPEN. Next independent RRS110-01.1 API inventory; no production fixes yet.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.1 — Vehicle/container STATIC_PASS

Pinned upstream 894087875ce9277236f5fa391154b148a6758da1. Matrix in docs/RRS110_VEHICLE_API_AUDIT.md. Preserve fallback and >0.5f threshold; use vc_inputs.contains/getValue/size. Old keyboard members absent from active Vehicle API; equipment migration separately audited, no fake compatibility fields. No production changes. Next RRS110-01.2. G0/G1 OPEN; 00.4 PARTIAL.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.2 — IOController STATIC_PASS

Native IOController signatures, four XML types, one cab per section, GET_MODULE and Linux link verified. Report docs/RRS110_IOCONTROLLER_API_AUDIT.md. Runtime lifecycle, animations, mouse/key behavior and rejected commands remain NOT_RUN; no production edits. Next 01.3; G0/G1 OPEN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.3 — PARTIAL source audit

Device, Timer, coupling, brake crane, loco crane, hose and anglecock headers checked against pinned devel. EP1M front/rear spatial basis verified. Report docs/RRS110_DEVICE_API_AUDIT.md. Factory/config, Joint and wheelset detailed inventory still OPEN; next continue 01.3. No production changes or coefficient changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.3 — STATIC_PASS (inventory)

Factory, Joint, wheel/brake and config inventory completed. IL legacy Length/ShiftSide/ShiftCoord not consumed by new loaders; geometry and config migration required in 04.2. No dimensions invented. Runtime/factory loading and port orientation NOT_RUN. Next 01.4; G0/G1 OPEN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.4 — PARTIAL

ALSN, SpeedMap, profile, sound, ProtectiveDevice and selected local electrical class contracts inspected. Report docs/RRS110_ELECTRICAL_API_AUDIT.md. Remaining EPK, topology registration, KLUB build, local callback order and other electrical classes inventory OPEN; continue 01.4. No source changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.4 — continued PARTIAL

AutoTrainStop, Pantograph, Device::pressed_keys, Vehicle::addRailwayConnector, VL80S safety init/step, main step order and KLUB CMake inspected. Preserve classic authority and KLUB shadow; do not remove Device keyboard support indiscriminately. Remaining per-class inventory and upstream callback implementation review OPEN. No production changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.4 — STATIC_PASS (API inventory)

Device callback implementation, ElectricModule wrapper and remaining principal electrical classes inspected. Preserve calculation order, local pantograph physics and classic EPK authority. Detailed per-device behavioral verification remains 04/09; KLUB ON NOT_RUN. Next 01.5 CMake audit; G0/G1 OPEN. No production changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-01.5 — STATIC_PASS

CMake/dependency/install audit complete. Network SDK export absent; isolate optional probe in 05/07. Preserve pinned source build, verify installed SDK, Windows outputs, staged resources and KLUB ON. G1 static inventory complete, G0 OPEN; next 02.1 Vehicle adaptation. No production changes.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.1 — IMPLEMENTED / CI_PENDING

Migrated controlValue and native preflight to vc_inputs; preserved finite fallback and >0.5 threshold. Updated existing test double; added real upstream container fragment CI. 02.1 remains open until results; 02.2 initialization review follows. Other obsolete Vehicle references untouched.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.1 PASS / 02.2 CI_PENDING

02.1 tested e5001fef: real upstream container run 50627939495 SUCCESS; regression 50627939447 SUCCESS. 02.2 adds extracted production preflight against actual container and both XML profiles. Full Vehicle initialization NOT_RUN. Next verify CI before 02.3.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.2-FIX01 — CI_PENDING

Run 50628142765 FAIL: Qt slots macro expands test variable slots, causing compilation errors. Rename to slot_count only; no production change or weakened assertion. General regression 50628142780 PASS. Retry real container CI before acceptance. 02.3 inventory: 49 obsolete setControl calls in six calculation files; migration pending, no blanket nullptr replacement. Progress 8/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3a — constructor migration / CI_PENDING

Removed obsolete pressed_keys_by_cabine resize/shrink from VL80s constructor. Cabine slots are initialized by upstream Vehicle::initControlInputs; analogSignal sizing unchanged. No device controls removed. 02.2 FIX01 general regression 50628365245 PASS; specialized run 50628365244 pending at observation. Next verify specialized CI and migrate device calls individually. Progress 8/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.2 — PASS

FIX01 commit 4e225619ccae5bfd2d2b51c503d39e17012f47a5: real container CI 50628365244 SUCCESS; general regression 50628365245 SUCCESS. Extracted production preflight and both XML profiles passed. Full Vehicle runtime NOT_RUN. Completed 9/63. Current task 02.3, constructor patch a00388a27a67929804f0c17b14ebe387cb1bf699 awaiting regression; next migrate brake controls without silently disabling legacy-only functions.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3b — IMPLEMENTED / CI_PENDING

Brake lock 367, crane 395 and KVT254 now use one-argument Device::setControl(nullptr) after native stepControls. Removed obsolete analog/key fallback for these three devices only. Explicit runtime error for schema 0/non-native brake control rather than silently running with no controls; legacy profile migration remains OPEN. Pressure/flow/order and native KVT negative release range unchanged. Six hose/cock calls and geometry remain for later migration. Full compile/runtime NOT_RUN. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3c1 — IMPLEMENTED / CI_PENDING

Migrated seven call sites for shields 223–227 and KM84 to Device::setControl(nullptr); existing stepControls direct commands and SME reverser interlock preserved. Remaining 14 calls in shields 210/215/216/228/229 and panels 1–9 require individual audit; no blanket disabling. Prior brake patch regression 50628736680 PASS, full compile NOT_RUN. Progress 9/63. Next inspect remaining device key handlers and map missing commands.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3c2 — partial implementation / CI_PENDING

Inspected actual stepKeysControl bodies in shields 210/215/216/228/229 and panels 1–9. All empty except 228 (Space whistle, B horn, Delete sand). Migrated 13 empty-handler call sites to one-argument setControl(nullptr), preserving electrical calculations. Shield 228 intentionally unchanged pending direct button mapping and output routing audit; 229 empty handler does not establish functional sand support. Real reference docs/LOCOMOTIVE_REFERENCE/real-vl80s-sources.md. Prior 02.3c1 regression 50628930079 PASS. Full compile NOT_RUN. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3c3a — PKЕ-251 device API / CI_PENDING

Existing IDs 133 sand, 134 whistle, 135 horn are declared but absent from both XML profiles. 157/158 are separate shield225 commands. Added explicit Shield_228::setButtonState and external-control mode guarding legacy key handler; default legacy behavior unchanged. N014 supply and N178/E57/E36 outputs unchanged. Not yet connected to Vehicle: next audit output consumers, extend both XML profiles and 57-ID test contract to 60, then wire native commands and test release/power behavior. No invented animation names. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## RRS110-02.3c3b — IMPLEMENTED / CI_PENDING

Native Shield_228 commands 133/134/135 connected through stepControls and external-control mode; both XML profiles add momentary buttons Delete/Space/B with zero initial values. Required input contract expanded 57 to 60; legacy two-argument call replaced with setControl(nullptr). Electrical N014 and output equations unchanged. No animation names invented. Output consumer audit and release/power runtime tests remain OPEN; full compile NOT_RUN. Next verify CI and trace output consumers before accepting 02.3c3b. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I01 / RRS110-02.3c3b-FIX — IMPLEMENTED / CI_PENDING

Research: research/rrs110-m01/docs/research/RRS110-M01/RRS110_INSTANT_TASKS.md. Base 1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88; upstream unchanged 894087875ce9277236f5fa391154b148a6758da1. Baseline CI 50637185810 failed in prepare_native_fragments.py (expected 57 unique controls); control access 50637185740 SUCCESS. Fixed remaining live count in generator and native_behavior.cpp, strengthened exact profile set equality and explicit 133/134/135 presence; updated tests README. Static extraction confirms 60 unique required IDs and exact equality with both XML profiles, buttons initial zero. Historical 57 counts retained as evidence. No production/physics changes. Next verify both CI on fix SHA, then M01-I02; progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I01 — regression PASS / CI trigger fix

Base 5d00eba521db153761692eaf2118e6a0bdd1bdf5. Baseline regression 50638456813 SUCCESS. Control access not triggered by I01 test-only changes; extend workflow path filters to shared contract, XML profiles and headers. No production changes. Both CI required before I02. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I01 — CI evidence / M01-I02 started

General regression 50638456813 SUCCESS on 5d00eba521db153761692eaf2118e6a0bdd1bdf5; control access 50638913565 SUCCESS on 319206c8da8bb572bee37b81c47a232694eb4733 (workflow filter and documentation only). Same-SHA dual CI not observed; no production differences between these commits. I02 static Shield_228 equations confirmed: N014 gates E36 sand, N178 whistle, E57 horn; actual device unit and downstream audit remain OPEN. Progress 9/63. No physics changes.

<!-- Источник: NEXT_TASK.md -->
## RRS110 — отдельная очередь миграции (план, не запуск)

При команде пользователя «далее RRS110» выполнять следующий микроэтап по [плану](../../../docs/RRS110_VL80S_MIGRATION_PLAN_RU.md) и [журналу](../../../docs/RRS110_PROGRESS.md). Первый ID — RRS110-00.1 (фиксация HEAD/SDK/границ). Старые задачи КЛУБ/СМЕ/РТ не отменены и сохраняют свои статусы; не переключаться между очередями неявно. Следовать AGENTS.md, подтверждать реальные тесты, не менять R5/master/WT32.

<!-- Источник: NEXT_TASK.md -->
## RRS110 — активная очередь

RRS110-00.1 STATIC_PASS. Следующий ID RRS110-00.2: проверить комплект SDK и точную версию релиза по плану. [Манифест](../../../docs/RRS110_BASELINE.md). G0 OPEN; старые задачи не закрывать.

<!-- Источник: NEXT_TASK.md -->
## RRS110 — выбор версии (обязательно для следующих агентов)

Цель ТОЛЬКО `maisvendoo/RRS:v1.10.0-devel`, последний проверенный SHA `894087875ce9277236f5fa391154b148a6758da1`; число 1.9.4 в корневом CMake upstream не означает старую целевую ветку. Перед 00.3 перепроверить HEAD upstream. Установленного релиза для тестов исходников не требовать. 00.2: проверка целевого исходного API SOURCE_REVIEWED, фактический ABI/runtime NOT_RUN. Следующий этап 00.3.
