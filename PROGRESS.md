# Ход разработки

2026-12-19 — начальная сводка из CURRENT_CONTEXT.md и AGENT_HANDOFF.md: восстановление R5 продолжается, предварительно 164/252 файлов проекта. Полная побайтовая проверка и сборка NOT_RUN. Исторический оригинал автора сохранен в history/rrs-author-original. master не изменять до приемки релиза.

История дальнейших рабочих контрольных точек добавляется с SHA, доказательствами, ограничениями и результатами тестов.


## KLUB-04.2–04.5

Optional KLUB and SpeedMap instantiated; live section inputs and shadow step wired; upstream station map path connected. Classic EPK/traction authority unchanged. Build and runtime verification deferred by user. Next: KLUB-04.6 static audit. Imported sources untouched.


## KLUB-04.6 — PARTIAL STATIC REVIEW

Reviewed CMake conditional target, initialization and shadow input/step order. Classic EPK remains authoritative. Traction code has an EPK key interlock; audit complete traction and active-cab contract before changing authority. Build/runtime deferred. Ownership, topology orientation and train length remain open. No control authority granted.


## KLUB-05.1

Centralized classic EPK coil and LK traction key interlock via safetyEPKPowered and safetyTractionAllowed. No semantic change or KLUB authority. Build/runtime deferred. Active cab and SME remain open.


## KLUB-05.2

Added Settings/SafetyEquipment to active and inactive vehicle configs and parser. CLASSIC default; KLUB-U request stored but not authoritative, explicit warnings for shadow/unavailable/unknown. Build/runtime deferred.

## KLUB-05.3 — STATIC REVIEW / DIAGNOSTIC

Base: 634450687bc4e5eed616514b4cc79ec06def753b. In stepSME, requested KLUB-U only, log actual cab indicators on changes before command publication and possible reverser removal by stepPowerControlCircuit. LOCAL_CANDIDATE / CONFLICT / REMOTE_INHIBIT / NO_LOCAL_OWNER are diagnostic classifications, not authority. EPK key and UBT independent. Native input initial values resynced from device state in initNativeControlInputs (UBT from brake_lock_init_state). Existing SME_NO_REVERS_HANDLE forwards remote prohibition, not unique owner; isConnected differs from getSignal (which checks is_linked). Traction and rheostatic SME source currently selected by reverser; traction additionally requires UBT and EPK key. Follower LK also checks its local EPK key: potential follower inhibit; verify before modifying. UBT mutual exclusion TODO remains. Classic/SME actuation unchanged; no imported source changes. Static API references checked; original SME body text unchanged, 512-state truth table verified separately (not a compiled C++ test); full build/runtime DEFERRED.

## KLUB-05.4 — STATIC AUDIT / DIAGNOSTIC

Base b13071407f86a846772e8dd239e1650bde087094. Confirmed critical missing transport in joint-vl80-sme connected branch; normalized traction/aux/brake/feedback and reverser inhibit/count are not copied. Follower local EPK key gate exists in traction and RT. Raw KLUB EPK/traction outputs are not equivalent, power-loss coil state may be stale; missing speedmap sentinel 300/300. Added requested KLUB-U read-only output diagnostics after EPK step. See docs/KLUB_05_4_SME_EPK_AUDIT_RU.md for source evidence and NOT_RUN matrix. Classic authority unchanged, build/runtime deferred. Next KLUB-05.5: explicit SME transport.

## KLUB-05.5 — SME TRANSPORT / ISOLATED TEST PASS

Base ac06eed9fa32c8424d5764e6defcdba9a5f44851. Restored 28 symmetric fields, existing pantograph cross mapping unchanged; connection count/limit, disconnected input clear, command source route/TTL and no echo, observed conflict -> invalid. RT feedback remains separate; RT TTL one hop, pair selection open. C++17 isolated production-header test 563 checks PASS. See docs/KLUB_05_5_SME_TRANSPORT_RU.md. Full RRS build and runtime DEFERRED; joint scheduling and transient conflict/reconnect need actual verification. Classic local EPK/LK and KLUB shadow authority unchanged. Next KLUB-05.6.

## KLUB-05.6b

KLUB-05.6b: traction LK interlock uses valid SME ENABLE; local source additionally checks its EPK key. Follower local key no longer blocks traction. Existing pressure, oil, fan and protection gates retained. RT unchanged; full build/runtime deferred.

## KLUB-05.6c partial

KLUB-05.6c partial: RT source selects only a unique connected neighbor; two connected neighbors inhibit local RT command instead of guessing physical pairing. Feedback consumption limited to selected neighbor, but sender handshake and physical pair identity remain OPEN. Single section retains local command. Full build/runtime deferred.

## KLUB-05.6c/d

KLUB-05.6c/d: rear-to-rear simulator pairing convention implemented via exchanged port flag; commands accepted only on paired rear connector; ACK and feedback only toward accepted source. ACK is not actual brake confirmation or freshness guarantee. Physical convention, stale feedback on reconnect, RT local EPK gate, build/runtime remain OPEN.

## KLUB-05.6d1

KLUB-05.6d1: RT power circuit uses explicit role, rear pair and ACK on master; follower requires live rear command, no local reverser, local emergency contact clear, not local EPK key. Existing pneumatic/electrical protections retained. ACK freshness across reconnect not solved; pneumatic substitution and inactive EPK contact behavior require runtime validation. Build deferred.

## KLUB-05.6d3

KLUB-05.6d3: session counter increments on observed local pair activation, echoed by follower; master gates feedback and RT on matching ACK session. Does not detect disconnect/reconnect entirely between samples, restart counter reuse or frozen transport; no runtime validation. EPK150 source audit confirms emergency contact depends on delay chamber pressure <=0.15 MPa, not key directly.

## KLUB-05.6d4a

KLUB-05.6d4a: preserve local RT demand without rear pair; request pneumatic substitution before brake interaction evaluation at PT or higher when pair permission absent; include RT permission in final substitution calculation. Follower command-loss latch and explicit release remain OPEN; startup ACK timing may cause substitution, runtime not tested.

## KLUB-05.6d4b

KLUB-05.6d4b: latch lost follower demand at PT or higher on invalid command; retain pneumatic substitution independently of electrical demand, clear only on valid zero command. No automatic release on missing frames. Runtime validation, reconnect identity and local takeover policy remain OPEN.

## KLUB-05.6d4c1

KLUB-05.6d4c1: clear electrical substitution request on valid zero command before early return to traction, preserving pneumatic recovery latch and emergency logic. Static source review only; startup ACK timing, actual pressure recovery and regression tests remain OPEN.

## KLUB-05.6d4c2a

KLUB-05.6d4c2a: updated existing C++ transport regression expected map for four added RT fields, added four explicit session transport checks. Tests authored, NOT_RUN; no compiled result claimed. Full substitution and session lifecycle tests remain OPEN.

KLUB-05.6d4c2b: standalone GitHub Actions C++17 transport workflow added; result pending. Full RRS build deferred.

KLUB-05.6d4c2c: GitHub Actions run 50549613015 completed SUCCESS for 96be893d8280f93e2f8cfa73ee9513b2d77452e7. Standalone transport regression PASS; full RRS and pneumatic lifecycle not verified.

KLUB-05.6d4c3a: extracted unchanged production latch transition into shared header; 12 sequential checks added to CI. Result pending; pressure dynamics and caller integration not covered.


DOC-01a: [интерактивный справочник ВЛ80С](docs/LOCOMOTIVE_REFERENCE/README.md), инвентаризация исходников; подробные карточки OPEN. CI 50549874197 PASS.

DOC-01b1: architecture and power circuit entry reviewed from vl80s.cpp, CMakeLists.txt, vl80s-step-power-circuit.cpp; diagrams and limitations documented. Next DOC-01b2: electrical apparatus cards. KLUB-05.6d4c3c remains pending.

DOC-01b2a: transformer, EKG and rectifier API/XML cards; formula and primary reference review OPEN. Next DOC-01b2b: implementation equations and remaining apparatus.

DOC-01b2b1: EKG 39-state generated contact/voltage table and rectifier equations reviewed. Next transformer cpp and remaining apparatus. No runtime or factory validation.

DOC-01b2b2: transformer electrical and eight-node thermal equations reviewed; limitations documented. Next DOC-01b2c: remaining power apparatus. No code change or runtime validation.

DOC-01b2c: pantograph, reactors, line contactor and PowerUnit source cards. PANTO-01/02 static defects documented; no fixes. Main switch implementation OPEN. Next DOC-01b2d: trace main switch and effective reactor configuration, then control circuits.

DOC-01b2d: GV ProtectiveDevice integration, LK permission, effective reactor XML and two-group traction path documented. Core GV internals and runtime OPEN. Next DOC-01b3: control circuits.

DOC-01b3a: control supply and inter-apparatus wire map, 11 zero placeholders, K_rect XML not read by Shield_210::load_config. Next DOC-01b3b: shields 215/216/223/224 and KM. No code change.

DOC-01b3b1: shields 215/216/223/224 source wire tables and keyboard behavior. Next DOC-01b3b2: KM-84 implementation and configuration. Runtime OPEN; documentation only.

DOC-01b3b2: KM84 all 23 contact rows, 19 output equations, interlocks and absolute brake axis documented. Static gaps recorded; no code changes. Next DOC-01b3c: shields 225–229 and panels.

DOC-01b3c1: shields 225–229, 27 wire equations extracted from source; keyboard and execution phase gaps recorded. Next DOC-01b3c2: relay panels 1–9. Documentation only.

DOC-01b3c2: all nine panel CPP reviewed, 1/9 partial, 2–8 stubs; K119/K248 and missing E13 documented. Next DOC-01b3c3: panel headers 2–8 and consumer/alternative logic trace. Documentation only.

DOC-01b3c3: panel headers 2–8 verified stubs; auxiliary functional mapping, direct tumbler command power dependency gap, K135/K248 consumers and OSN load approximation documented. Next DOC-01b4a: traction motor source and XML. Documentation only; runtime OPEN.

DOC-01b4a: local DCMotor electromagnetic equations, XML precedence, four field stages, cold/hot steady ratios, motor output and upstream Device Euler/preStep discrepancy documented (NB-MOTOR-01–05). No code change; actual SDK, factory and runtime OPEN. Next DOC-01b4b: detailed five-node thermal/brush/collector model and cooling.

DOC-01b4b: five-node NB-418K6 thermal equations, cooling routing, brush/collector wear and diagnostics documented; NB-THERM-01–05 OPEN. Documentation only. Next DOC-01b4c: remaining thermal apparatus and protection consumers.

DOC-01b4c: apparatus thermal model documented, THERM-01–06 OPEN (legacy TED outputs, outlet estimate, aggregate scope, interlocks, aftercool, validation). Next DOC-01b4d: auxiliary machines and thermal relay consumers. Documentation only.

DOC-01b4d1: phase splitter, auxiliary bus, fan latches and OSN equivalent documented; AUX-01–05 OPEN. Next DOC-01b4d2: oil pump and TRT/control interlocks. Documentation only.

DOC-01b4d2: oil pump, TRT153/155, K133/R247 equations and interlocks documented; PUMP-01–06 OPEN. Next DOC-01b4d3: motor fans and compressor, auxiliary protection outputs. Documentation only.

DOC-01b4d3: RRS ACMotorFan/ACMotorCompressor and local KB-1V, auxiliary SME documented. AUX-MOTOR-01–05 OPEN. Next DOC-01b5a: pneumatic supply, reservoirs and pressure regulation. Documentation only.

DOC-01b5a: reservoirs, pressure regulator and FL balance documented; PN-SUP-01–04 OPEN. Next DOC-01b5b: control pneumatic circuit, PVU1/7, KEP6 and VZ. Documentation only.

DOC-01b5b: pneumatic control circuit, PVU settings, reducer, shutoff and electrovalves documented; PN-CTRL-01–05 OPEN. Next DOC-01b5c: driver's brake valve 395. Documentation only.

DOC-01b5c: krm395 seven positions, XML, flow equations and UBT coupling documented; BR395-01–05 OPEN. Next DOC-01b5d: loco brake valve 254. Documentation only.

DOC-01b5d: kvt254 equations, controls, impulse line and UBT coupling documented; BR254-01–05 OPEN. Next DOC-01b5e: brake lock 367. Documentation only.

DOC-01b5e: UBT367M states, flow routing, pressure lock and traction integration documented; UBT-01–05 OPEN. Next DOC-01b5f: air distributor, brake cylinders and pressure relay. Documentation only.

DOC-01b5f1: brake mechanics, BC splitter, RD304, local VR483 wiring and initial pressures documented; BRMECH-01–05 OPEN. Next DOC-01b5f2: internal VR483 model. Documentation only.

DOC-01b5f2: VR483 internal equations, all coefficients and algebraic flow balance documented; VR483-01–04 OPEN. Next DOC-01b5g: inter-section pneumatic connections. Documentation only.

DOC-01b5g: seven hose/cock pairs, four lines, initialization and local flow routing documented. Upstream geometry API differs from local legacy calls; PN-SME-01–04 OPEN. Next DOC-01b5h: pneumatic/rheostatic brake interaction. Documentation only.

DOC-01b5h: brake interaction thresholds, latch, flows, SME and diagnostics documented; BI-01–05 OPEN. Next DOC-01b6: detailed rheostatic power circuit and BURT reference. Documentation only; KLUB-05.6d4c3c remains pending.

DOC-01b6a: BURT125 XML, controller equations, shunt and integration documented; BURT-01–05 OPEN. Next DOC-01b6b: VUV60 excitation. Documentation only.

DOC-01b6b: VUV60 RL equations, XML, analytical checks and master/follower integration documented; VUV-01–05 OPEN. Next DOC-01b6c: brake switches. Documentation only.

DOC-01b6c: brake switches 49/50 state machine, timing and power ownership documented; BSW-01–05 OPEN. Next DOC-01b6d: excitation contactors. Documentation only.

DOC-01b6d: excitation contactors 46/47, permissions, pair feedback and brake LK chain documented; EXC-01–06 OPEN. Next DOC-01b6e: BTR-171 and shunting. Documentation only.

DOC-01b6e: BTR-171 resistance, energy, shunt faults and cooling documented; BTR-01–06 OPEN. Next DOC-01b6f: NB-418K6 generator mode. Documentation only.

DOC-01b6f: generator equations, signed torque, energy and 1 Mohm stiffness risk documented; GEN-01–06 OPEN. Next DOC-01b6g: full RT sequence. Documentation only.

DOC-02a: visual reference standard, six RT SVG diagrams, four analytical SVG charts, one offline HTML with four calculation panels, links in equipment cards. Static documentation; actual RRS build/run and factory verification OPEN. Next DOC-02b: retrofit earlier electrical/traction/pneumatic cards; DOC-01b6g and KLUB-05.6d4c3c remain pending.


## DOC-02b1 — электрические аппараты

Добавлены пять SVG (четыре графика и контактная матрица), автономный HTML и иллюстрации трёх карточек. Источник — существующие SOURCE_REVIEWED формулы и 39 строк ЭКГ. Браузерный просмотр и заводская сверка OPEN. Код не изменён. Следующий этап DOC-02b2 — трансформатор, токоприёмник и коммутационные аппараты.


## DOC-02b2 — трансформатор, токоприёмник и коммутация

Добавлены три функциональные SVG-схемы и три расчётных графика, встроены в три карточки. Основа — ранее проверенные формулы и параметры. Графики не являются заводскими или runtime-измерениями. Проверка браузером OPEN. Код не изменён. Следующий этап DOC-02b3 — тяговые двигатели и тепловые модели.


## DOC-02b3 — НБ-418К6

Две SVG-схемы, четыре графика, автономный HTML расчёт заданных токов, потока, момента, ЭДС и потерь. Встроены в электромагнитную и тепловую карточки. Заводская сверка, динамическая проверка и браузерный просмотр OPEN. Код не изменён. Следующий этап DOC-02b4 — вспомогательные машины и охлаждение.


## DOC-02b4 — вспомогательные машины

Две функциональные SVG-схемы, четыре расчётных графика и HTML-стенд ФР/маслонасоса. Карточки ФР, насоса, МВ и МК дополнены. Заводская сверка, визуальный браузерный просмотр и динамические испытания OPEN. Код не изменён. Следующий этап DOC-02b5 — пневматические и тормозные схемы.
