# Межсекционные рукава и краны I03–I05 — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [pneumo-intersection.md](../pneumo-intersection.md) · [14-config.md](../14-config.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03 — approved schema extension / implementation OPEN

User decision: retain schema 615, preserve 60 CAB1 inputs, extend COMMON slot 1 using XML value (not value1). WT32-ETH01 client will be rewritten for native RRS 1.10.0 later; do not modify its branch. Approved allocation: 188 IL cock, 189 IL hose, 190 pant shutoff, 191 paired KN8/KN20, 192/193 SME fwd/bwd, 194–199 reserved. Existing 141–146, 149–154, 164–167 retained; 166/167 semantics remain OPEN. First implement BP 141/142 with actual initial isOpened, open/close, slot validation and tests; no legacy dual command. This records approval only, no runtime or CI evidence. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03a — COMMON profile validator / CI_PENDING

Added independent exact COMMON set and finite value validation, rejects dual-slot ID; synthetic tests for both profiles, missing ID, NaN and dual slot. Current production COMMON remains empty. Next implement actual BP pair and extend runtime preflight and generated fixtures. No physics changes; progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03a — CI PASS

Both workflows SUCCESS on 10804fdc821bcb9668020e2778adcf0c42d47a98: baseline 50642205671, control access 50642205593. COMMON validator accepted at test scope; production BP mapping remains OPEN. DOC-03 offline wiki deferred until main migration complete by user decision. Next I03b. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03b — startup evidence

Pinned RRS 89408787 PneumoAngleCock::isOpened reports calculated state, not ref_state; default BP XML IsOpened=1. VL80s::initBrakeDevices in vl80s/src/vl80s-init-brake-devices.cpp explicitly overrides BP targets according to hose isLinked(), independently for both ends. Initialize COMMON 141/142 from that same link-derived command after existing open/close branches, not from isOpened before integration. Preserve existing pressure, hose and ODE behavior. Verify upstream lifecycle and COMMON publication before accepting runtime. Production mapping and tests OPEN; progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03b — IMPLEMENTED / CI_PENDING

Base d862cc7d7a083912240814dc8d0d88f2eb9b4271; upstream v1.10.0-devel unchanged at 894087875ce9277236f5fa391154b148a6758da1. Schema 615: CAB1 retains 60 IDs, COMMON slot 1 gains BP anglecocks 141/142 (Toggle, XML value=0 placeholder). Existing Shift/Ctrl+F2/F3 mapped to native Toggle handler; no invented mesh/animation. Runtime preflight rejects missing/dual-slot required IDs and nonfinite COMMON values. After the train loads joints, initBrakeDevices publishes the same independent hose-link-derived open/close targets it applies; no physical position substitution. Vehicle::initClientInputSignal stores the target and Model replays it after connecting to TCP; IOController maps COMMON to last slot and processes its keyboard handlers. Each step applies finite COMMON commands (>0.5 opens, otherwise closes); missing/conflicting/nonfinite input retains the previous target. Legacy BP key path disconnected via setControl(nullptr); no other pneumatic device, geometry, flow, ODE or protection changed. Local extracted preflight/TD C++ test PASS 725 assertions; six selected Python tests PASS; BP startup and commands (four link masks, threshold, invalid/duplicate, native-disabled) PASS with local substitute container/actuators. Actual upstream Qt container CI and baseline CI PENDING; full RRS build, live keyboard/TCP, dynamic anglecock position and pressure NOT_RUN. Next: verify both CI on implementation SHA, then continue M01-I03 only according to research queue. Progress 9/63; R5/master/WT32 untouched. Recommended Sol 6.2 Medium.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03b — CI PASS (BP scope)

All three push workflows complete SUCCESS on 43e7fea058f94e78f653c0481185274867987649: RRS110 control access [50648064536](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064536) (job 156283086108, actual pinned upstream Qt container, BP startup and command fragments with actuator doubles); baseline [50648064537](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064537) (job 156283085886, standalone configure/build/CTest and extra tests); SME [50648064526](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064526) (job 156283086163). BP 141/142 implementation accepted at isolated/static scope only, full RRS/live NOT_RUN. Next I03 continuation: FL/BC anglecock pairs using existing 143–146 after checking their source mapping and initialization order; local shutoffs, 164/165 and 166/167 separately according to research queue. I04 hose commands later. No overall 02.3 acceptance, progress 9/63. R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03c — IMPLEMENTED / CI_PENDING

Base 2ba0270813e576e80b2901e77c0987bef355f8f1; upstream v1.10.0-devel unchanged 894087875ce9277236f5fa391154b148a6758da1. Schema 615 retains 60 CAB1; COMMON grows from 2 to 6 with FL 143/144 and BC 145/146. Both XML profiles preserve existing ID and old Shift/Ctrl+F6/F7/F10/F11 via native Toggle; no invented animation or geometry. All six anglecocks use applyAnglecockControls; startup publishes each link-derived target after existing BC→FL→BP branches; obsolete FL/BC anglecock setControl calls replaced by nullptr. IL, hoses, local shutoffs, coupling and physics untouched. Local extracted native preflight/TD PASS 797 assertions, 6 selected Python tests PASS, extracted anglecock tests PASS 12690 assertions / 64 startup combinations with container and actuator doubles. Actual upstream Qt container and baseline CI pending; full build/runtime NOT_RUN. Next verify both CI, continue I03 with approved IL anglecock 188 (rear only) and separate local shutoff contracts. Progress 9/63; R5/master/WT32 untouched. Sol 6.2 Medium recommended.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03c — CI PASS (FL/BC scope)

All three push workflows SUCCESS on c31e9876869b8e97b7009c51e6c8a0cd4253b597: [control access 50648776046](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776046), job 156285319731, log confirms 12690 anglecock assertions / 64 startup combinations with pinned upstream container; [baseline 50648776036](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776036), job 156285319745, configure/build/CTest and extra tests; [SME 50648776007](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776007), job 156285319372. All 141–146 accepted at isolated/static scope, full RRS/live NOT_RUN. Next I03d: rear-only IL anglecock 188 (approved allocation), verify its existing key, link-derived startup and add one COMMON control without introducing front IL. Separate local shutoffs and 164/165/166/167 later. Progress 9/63. R5/master/WT32 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03d — IMPLEMENTED / CI_PENDING

Base 4578603720f04909f6f57d26c4c215bf5bbd1a5f; upstream v1.10.0-devel unchanged 894087875ce9277236f5fa391154b148a6758da1. Approved rear-only IL anglecock 188 added to enum, both native XML profiles, COMMON preflight and applyAnglecockControls. Schema 615: 60 CAB1, 7 COMMON (141–146, 188); existing 141–146 unaffected. KEY_9 Shift/Ctrl preserved from IL initializer, verified in upstream keymap; no invented ObjectName. Existing IL link-derived startup publishes command 188; old IL anglecock setControl disabled via nullptr. Only rear IL connector remains; hose key/control and geometry/flow/ODE untouched. Local C++ extracted preflight/TD PASS 815 assertions, anglecock PASS 33173 assertions / 128 startup combinations with container and actuator doubles; 7 selected Python tests PASS including IL topology. Actual upstream Qt container CI, baseline and SME pending; full build/live NOT_RUN. Next verify all CI, then assess local shutoffs using approved 190/191 and existing IDs; hose 189 is I04. No overall 02.3 acceptance, 9/63. R5/master/WT32 untouched. Sol 6.2 Medium recommended.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03d — CI PASS (rear IL scope)

Both triggered push workflows SUCCESS on 00f6e080a329e24b7b9d43515006e18e9c5eab6c: [control access 50649372026](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372026), job 156287228675, log confirms 33173 anglecock assertions / 128 startup combinations with actual pinned upstream container; [baseline 50649372065](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372065), job 156287229312, configure/build, 6/6 CTest (including SME transport), plus brake/RT tests SUCCESS. Separate SME standalone workflow was not triggered by changed paths; its regression coverage is included in baseline. All seven COMMON anglecocks accepted at isolated/static test scope; full RRS/live NOT_RUN. Next I03e: audit local shutoff control classes and approved 190/191 allocations; no invented IDs or semantics, separate 164/165 coupling and 166/167 FIX later. I04 begins hose commands including 189. Progress 9/63. R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03e.4 — IMPLEMENTED / CI_PENDING

Base c23182083322b0416b511d3ad3feb1c9a083d2e7; upstream v1.10.0-devel HEAD 894087875ce9277236f5fa391154b148a6758da1 unchanged. Schema 615: 60 CAB1, 9 COMMON (141–146, 188, 190, 191). 190 = shutoff_pant, 191 = paired shutoff_ad_bp (KN8) and shutoff_ad_il (KN20). Both IO XML use value=0 placeholder, native Shift/Ctrl+Backslash and Period (verified upstream keymap). initNativeControlInputs after equipment initialization publishes actual Trigger states via isOpened; existing active profile remains 0/0, inactive 1/1, pant normally open. Mismatched pair throws explicit runtime_error with both AD-BP/AD-IL states before publication or native activation; no state normalization. Finite exclusive COMMON inputs use >0.5 opens; invalid input preserves all previous states. Only three legacy setControl paths disabled; pressure, flow, topology, configs of equipment, ODE unchanged. Local 117 new shutoff checks / 8 initial combinations, 33173 anglecock / 128 combinations, 851 preflight/TD and 18 Python contract tests PASS in selective checkout with test doubles; brake/RT/SME standalone regression PASS (12/207/70/46/14/567). Real upstream Qt container and complete baseline CI PENDING; full RRS/live NOT_RUN. Next verify CI, then separate 164/165 and 166/167 audit; I04 hose commands later. Progress 9/63; R5/master/WT32 untouched. Instant sufficient for this isolated migration; Medium if CI exposes integration ambiguity.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03e.4 — CI PASS (shutoff scope)

All three push workflows SUCCESS on e746708c6c199d7b7126228868e25e26783ba38b: [control access 50654640102](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640102), job 156303663755, log confirms 117 shutoff assertions / 8 startup combinations and 33173 anglecock assertions / 128 combinations with actual pinned upstream Qt container; [baseline 50654640103](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640103), job 156303663932, configure/build, 6/6 CTest, extra brake/RT regression PASS; [SME 50654640113](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640113), job 156303663760, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Both native profiles accepted at isolated/static scope: 60 CAB1, 9 COMMON, schema 615. Known RT characterization defect unchanged. Full RRS build, live TCP/keyboard/pressure NOT_RUN. Next: separate 164/165 coupling audit, then 166/167 semantics; I04 hose commands later. Progress 9/63; R5/master/WT32 untouched. Instant suitable for narrow mechanical next stage, Medium if ambiguous contract.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03f — IMPLEMENTED / CI_PENDING

Base 52cc60f4a63e807b2ef36c7b86f32a200a498846; pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1 unchanged. Schema 615, 60 CAB1, 11 COMMON (141–146, 164/165, 188, 190/191). Existing 164/165 use Switcher 0 reset / 1 neutral / 2 uncouple; spring return 0/2→1, Shift/Ctrl+X/C (ASCII KEY_C verified upstream). Corrected stale -1..1 comments for these two IDs only. Native startup publishes neutral commands (not 0..4 mechanical animation/feedback); no physical initialization/reset override. stepCouplings sets each actual coupling force, disables legacy Device key pointer with nullptr, passes validated command to pinned OperatingRod::setExternalState before original rod step and coupling output/step/force accumulation. Exact 0/1/2 accepted; absent/conflicting/nonfinite/fractional/out-of-range/wrong slot count or native disabled → neutral release; no latching or direct uncoupleFix introduced. A stale but valid 2 is not detectable here; SDK transport freshness/live input remains OPEN. Upstream own held-2 behavior (including fixation/force override) retained, 166/167 untouched, no geometry, ODE, force or connector changes. Local 100 rod checks / 9 command combinations (routing/order with actuator/container doubles), 117 shutoff and 33173 anglecock checks, 887 native preflight/TD, 19 Python contract + 37 codec tests and 12/207/70/46/14/567 brake/RT/SME PASS. Actual upstream Qt container/full standalone CI PENDING; full RRS/live NOT_RUN. Next verify CI then audit 166/167 FIX separately (VL60 example maps -1 into setExternalState clamped to 0; do not copy). Progress 9/63; R5/master/WT32 untouched. Instant for narrow mechanical stages; Medium if SDK integration ambiguous.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I03f — CI PASS (operating rod scope)

All three push workflows SUCCESS on e82e99737ba133853cd3e814ce9d3543a61f79de: [control access 50655302739](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302739), job 156305787309, logs confirm 100 rod assertions / 9 command combinations, 117 shutoff / 8 startup combinations and 33173 anglecock / 128 combinations with actual pinned upstream Qt container and actuator doubles; [baseline 50655302715](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302715), job 156305787493, 6/6 CTest and extra brake/RT regression PASS; [SME 50655302820](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50655302820), job 156305787748, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Schema 615: 60 CAB1, 11 COMMON. Accepted only at isolated/static scope; actual RRS full build, SA3 physical dynamics, Joint and live TCP/key behavior NOT_RUN. Next separate 166/167 FIX semantic audit: do not copy VL60's -1 argument (clamped to reset); check whether separate control duplicates held 2 and whether a distinct feature is needed. No change to 166/167 accepted here. I04 hose commands later; progress 9/63. R5/master/WT32 untouched; use Medium if FIX contract ambiguous.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I04 — IMPLEMENTED / CI_PENDING

Base fe9ed7c957a45ca7e82712033337d606281cae67; upstream RRS v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1 (HEAD checked). Schema 615, 60 CAB1, 18 COMMON (141–146, 149–154, 164/165, 188–191). Seven hose commands, 189 rear IL only, in both native XML profiles. Switcher 0 disconnect/fix, 1 neutral/release, 2 unfix/connect; spring return 0/2→1; Shift/Ctrl+F1/F4/F5/F8/F9/F12/0 as original. Native startup publishes neutral independent of actual link/connect state. Missing/duplicate/nonfinite/fractional/out-of-range input, native disabled or wrong slot count → 1. applyHoseControl calls setControl(nullptr) then setExternalState immediately before each hose step; upstream preStep consumes pending flags and owns hold/release behavior. No new physical connection, pressure, flow, topology, geometry or ODE logic; 166/167 remain unregistered (RRS-UP-001). Local selective checkout: 5859 hose / 128 link combinations, 100 rod, 117 shutoff, 33173 cock assertions (container and actuator doubles); 1013 native preflight/TD, 20 XML/source contract, 37 Python codec, 12/207/70/46/14/567 brake/RT/SME PASS. Actual pinned Qt container and complete baseline CI PENDING; full RRS build, Joint, runtime keyboard/TCP/flow NOT_RUN. Stale valid endpoint command and geometry API migration remain OPEN. Next verify CI, then separate geometry API and remaining native control audit. Progress 9/63 until 02.3 acceptance. R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I04 — CI PASS (isolated/static scope)

Implementation e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae: [control access 50679362560](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362560), job 156381184203, log confirms 5859 hose checks / 128 startup combinations, 100 rod, 117 shutoff and 33173 cock checks with actual pinned upstream Qt container and actuator doubles; [baseline 50679362518](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362518), job 156381183964, 6/6 CTest and extra brake/RT regression SUCCESS; [SME 50679362583](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362583), job 156381184237, 567 SME and 12/207/70/46/14 brake/RT checks PASS. Schema 615, 60 CAB1, 18 COMMON. Full RRS build, real hose/Joint dynamics, TCP/keyboard and transport freshness NOT_RUN. Next: separate geometry API and remaining native control audit. 166/167 deferred per RRS-UP-001, progress 9/63 until 02.3 acceptance. R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## M01-I05.2–I05.4 — hose geometry SOURCE_REVIEWED

Verified technical base `e771adc92e34198992a7f24a13e280c3f955776f`; the [separate diffs of ten commits](../../../docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) cover the temporary VL60K BP/FL/BC XML, six local loaders and six spatial calls. Aft IL retains legacy position API and its own Length=0.71 m XML. Topology, pressure/flow and control order do not change in these patches. No workflow runs returned for this technical SHA; live RRS/Joint and the future VL80S body fit are not validated. [Inter-section pneumatic details](../../../docs/LOCOMOTIVE_REFERENCE/pneumo-intersection.md), [configuration profiles](../../../docs/LOCOMOTIVE_REFERENCE/14-config.md). Next technical checks: verify SDK build/runtime and migrate IL separately after evidence. Documentation backlog continues with faults/protection. R5/master/WT32 untouched in this documentation change.


### M01-I05.15 — hose geometry CI checkpoint

CI VERIFIED (static contracts and isolated controls only), tested commit `cf46be248df0327bd0379de17d2c842633917c73`. Baseline run [50757778134](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778134), job 156629443682: 6/6 CTest, project contracts PASS (individual geometry test name not printed). Control access run [50757778177](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778177), job 156629444569: 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions (39249 total), 273 combinations. Seven spatial calls and four local XML configs implemented. TEMPORARY_VL60_GEOMETRY remains provisional; exact beta resource comparison, Joint module compatibility, full RRS build, live dynamics and animation NOT_RUN/OPEN. No acceptance of full 02.3 implied. Next: review remaining native control migration against current branch plan; preserve parallel STD work and R5.

<!-- Источник: NEXT_TASK.md -->
## M01-I05.2 — temporary geometry staged

Developer approved temporary VL60K body geometry until a VL80S model exists. Source: supplied RRS-1.10.0-beta.7z, cfg/vehicles/vl60k/pneumo-hose-{BP,FL,BC}.xml, directly extracted and inspected. All 22 device field values copied into individual cfg/vehicles/vl80s XMLs; BP 65d835f, FL 8634bb2, BC 2b02645; readback exact. TEMPORARY_VL60_GEOMETRY. Next adapt six loaders and spatial step calls using EP1m orientation, audit individual IL separately (old Length 0.71 m). Preserve topology and pressure calculations. C++ integration, CI and live dynamics NOT_RUN. R5/master/WT32 untouched. Instant only unless developer approves otherwise.

<!-- Источник: NEXT_TASK.md -->
## M01-I05.7 — spatial API source audit
Seven hoses now use setVehiclePosition; rear right/orth negated, up unchanged. Local BP/FL/BC loaders use custom_cfg_dir (6116ae2, c0692bd, 6c4e4e5); spatial calls cf53b11, 459e9dc, e771adc, a2a507b. IL provisional XML 5052034: root -0.3 10.18 0.66 m, middle 0.553 m, head 0.157 m; longitudinal/height and angles provisional, total 0.710 m retained. Pinned PneumoHose and Device declarations checked, load_config supports geometry fields. Duplicate ExistingSideAngle read recorded RRS-UP-003. Order/LinesNum base loader, Joint compatibility, animation, CI/full build/live dynamics still OPEN. Next inspect base loader and joint contract. R5/master/WT32 untouched.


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
