# CURRENT_CONTEXT

> PRE-01-FIX01: [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) — configure и compile PASS на `29d9c0b087e23728b67ff4f31d83354a255c71d4`, Linux, закреплённый RRS v1.10.0-devel, КЛУБ OFF. Предыдущий FAIL 50904892153 устранён заменой enum выпуска клапанов и подключением заголовка СМЕ. Windows SDK, КЛУБ ON и запуск в симуляторе не проверены в этом прогоне; формальная приёмка не повышена.

## Актуальный указатель — PRE-01 (2026-12-22)

Repository: alexval2014/RRS_vl80-_Cockpit; branch: RRS_vl80_Cockpit; проверенный базовый HEAD: a86ce62f138fc66543fb8da4f35df5d96a505e82. Решение разработчика — сначала рабочий предрелиз, без второстепенной детализации. Активный порядок: [план предрелиза](docs/RRS110_PRERELEASE_RU.md). M01-I07.16: standalone regression и legacy inventory SUCCESS на 8529ae0 (50889463101, 50889462912), Linux-ветка PRE-01 подтверждена [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129); далее подготовить запуск PRE-02 на проверяемом пакете и отдельно сверить совместимость Windows SDK и сборку КЛУБ ON. В PRE-02 зафиксировать SHA, комплект ресурсов и загрузку двух секций и кабин без падения. Не открывать P2/P3 вместо блокеров предрелиза. Приоритет P0/P1. Детальный аудит КМ-84 и SOUND expansion отложены; не менять ядро RRS, master, R5, WT32, классическую безопасность. Формальная приёмка 9/63 без изменений. Старый контекст ниже сохраняется как история, а не актуальная очередь.

Repository: alexval2014/RRS_vl80-_Cockpit
Branch: RRS_vl80_Cockpit
Base HEAD: 50c51ee46e09502ae5a4e9b78d818846f38fb4e0

Latest implementation: SOUND-07C (RT protection sound mirrors), ISOLATED_CI_VERIFIED; SOUND-07B isolated CI SUCCESS. Next SOUND-07D; I02 remains partial, 60 CAB1 + 20 COMMON.

KLUB-02.5: imported 61 upstream files. KLUB-03.4 committed optional CMake; KLUB-03.5 static paths/resources PASS, actual build deferred by user. KLUB-04.2: instantiate KLUB and SpeedMap when build option ON. KLUB-04.3: feed existing section voltage (provisional Shield_210 N0), position, railway coordinate, wheel speed, ALSN, EPK key and vigilance buttons. KLUB-04.4: shadow step enabled after input publication; no control authority. SpeedMap::step is empty in audited RRS revision. Classic safety unchanged. RRS profile fields verified at 894087875ce9277236f5fa391154b148a6758da1. 110 km/h and section length provisional; full train length and dedicated power switch open. KLUB-04.5: load route topology/stations.conf using upstream EP1m path and parser. Missing file is optional; no fabricated station data. KLUB-04.6: partial static audit of CMake, init/step and EPK/traction paths; build/runtime and ownership/topology direction verification open. KLUB-05.1: centralize existing EPK coil and traction key interlock in two VL80s methods, preserving classic semantics. No KLUB authority. KLUB-05.2: XML requested equipment CLASSIC/KLUB-U parsed, default classic; warnings for unavailable/experimental or unknown value. Authority remains classic in all cases. KLUB-05.3: diagnostic-only pre-SME snapshot of actual reverser, UBT, EPK and incoming SME inhibit/connection. Role is candidate/conflict, not exclusive ownership. Native inputs initialized from actual devices, not XML IO defaults. Found follower traction local EPK key gate in addition to remote traction enable; no behavior change. KLUB-05.4: confirmed joint-vl80-sme does not exchange normalized SME packets, section count or reverser inhibit (generic copy loop commented); connected branch only forwards pantograph circuits. Follower local key blocks LK in traction AND RT; power-loss raw KLUB coil may remain true; SpeedMap sentinel 300/300 not valid evidence. Added read-only post-safety raw/classic output diagnostic. See docs/KLUB_05_4_SME_EPK_AUDIT_RU.md. KLUB-05.5: restored 28 symmetric SME fields, retained pantograph mapping, disconnected input clear, source routing with directional anti-reflection and observed conflict rejection, count limit up to 4. Isolated C++17 test PASS 563 checks (mock endpoints, synchronous linear model); actual RRS schedule/runtime DEFERRED. See docs/KLUB_05_5_SME_TRANSPORT_RU.md. Next KLUB-05.6 leading/follower EPK/LK and dedicated RT pair contract. No KLUB authority until tested. R5/master/WT32 excluded. See AGENTS.md.

KLUB-05.6b: traction LK interlock uses valid SME ENABLE; local source additionally checks its EPK key. Follower local key no longer blocks traction. Existing pressure, oil, fan and protection gates retained. RT unchanged; full build/runtime deferred.

KLUB-05.6c partial: RT source selects only a unique connected neighbor; two connected neighbors inhibit local RT command instead of guessing physical pairing. Feedback consumption limited to selected neighbor, but sender handshake and physical pair identity remain OPEN. Single section retains local command. Full build/runtime deferred.

KLUB-05.6c/d: rear-to-rear simulator pairing convention implemented via exchanged port flag; commands accepted only on paired rear connector; ACK and feedback only toward accepted source. ACK is not actual brake confirmation or freshness guarantee. Physical convention, stale feedback on reconnect, RT local EPK gate, build/runtime remain OPEN.

KLUB-05.6d1: RT power circuit uses explicit role, rear pair and ACK on master; follower requires live rear command, no local reverser, local emergency contact clear, not local EPK key. Existing pneumatic/electrical protections retained. ACK freshness across reconnect not solved; pneumatic substitution and inactive EPK contact behavior require runtime validation. Build deferred.

KLUB-05.6d3: session counter increments on observed local pair activation, echoed by follower; master gates feedback and RT on matching ACK session. Does not detect disconnect/reconnect entirely between samples, restart counter reuse or frozen transport; no runtime validation. EPK150 source audit confirms emergency contact depends on delay chamber pressure <=0.15 MPa, not key directly.

KLUB-05.6d4a: preserve local RT demand without rear pair; request pneumatic substitution before brake interaction evaluation at PT or higher when pair permission absent; include RT permission in final substitution calculation. Follower command-loss latch and explicit release remain OPEN; startup ACK timing may cause substitution, runtime not tested.

KLUB-05.6d4b: latch lost follower demand at PT or higher on invalid command; retain pneumatic substitution independently of electrical demand, clear only on valid zero command. No automatic release on missing frames. Runtime validation, reconnect identity and local takeover policy remain OPEN.

KLUB-05.6d4c1: clear electrical substitution request on valid zero command before early return to traction, preserving pneumatic recovery latch and emergency logic. Static source review only; startup ACK timing, actual pressure recovery and regression tests remain OPEN.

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


## DOC-02b5 — пневматика и тормоза

Подготовлены две функциональные SVG-блок-схемы, четыре аналитических SVG-графика и автономный HTML-стенд резервуаров, крана 254, УР 395 и ВУП1/ВУП2. Обновлены оглавление, разделы 05/06, четыре профильные карточки и VISUAL_STANDARD. Исходные технические статусы не повышены; визуальный браузерный просмотр, версия SDK, полная сборка RRS, интегральные испытания и заводская сверка OPEN. Риск BI-02 остаётся OPEN. Программный код не изменён. Далее DOC-02b6: межсекционная пневматика, цепи управления и индикация. KLUB-05.6d4c3c OPEN.


## DOC-02b6 — межсекционная пневматика, управление, индикация

Добавлены четыре функциональные SVG-схемы (линии FL/BP/BC/IL, воздух управления, распределение питания, публикация сигналов пульта); исправлена ранее неверная ветвь РД304 на схеме тормозов. Таблицы legacy/OUT и ламп пульта сверены по vl80s-signals.cpp и vl80s-output.cpp. Статусы PN-SME, PN-CTRL, BRMECH, SDK, заводская сверка и динамика не повышены. Пять SVG успешно разобраны XML-парсером, отрисованы Inkscape и просмотрены; проверка браузером OPEN. Сборка RRS не выполнялась; изменений кода нет.

Далее DOC-02b7: полный адресный/функциональный обзор индикации, XML-привязок и штатного TCP; затем DOC-01b6g и KLUB-05.6d4c3c остаются OPEN. Рекомендуемый режим — Sol Medium; High при исследовании несовместимого SDK или неоднозначной семантики сигналов.


## DOC-02b7 — адресный справочник пульта и штатный TCP

Подготовлены [адресный справочник](docs/LOCOMOTIVE_REFERENCE/cockpit-address-map.md), два CSV (88 ControlID и 975 SignalID), автономный HTML-поиск и SVG обмена. 57/57 входов XML обоих профилей читаются моделью; 31 только объявлен. 813 OUT и 93 legacy с найденными присваиваниями, 69 legacy без явной записи в проверенных 50 CPP. Статический аудит, не подтверждение приборов/транспорта. Проверены совпадение ID заголовков и XML, уникальность, предел 1400, соответствие CSV/HTML, XML SVG, визуальный рендер Inkscape, JS syntax и фильтры на заглушке DOM. Chromium не запустился (отсутствует бинарник); браузерный просмотр OPEN. Контракт TCP R3 исторический, текущая версия ядра, live-test, сжатие, действительные 3D-привязки и аппаратная проверка OPEN. Программный код не изменён.

Далее DOC-01b6g: итоговая последовательность реостатного торможения, диаграмма переходов, разрешения, ACK/сессия и замещение, затем KLUB-05.6d4c3c (CI и интеграция) OPEN. Рекомендуемый режим Sol Medium; High при неоднозначной семантике СМЕ и динамики. Полная сборка отложена пользователем; R5/master/WT32 не менять.


DOC-01b6g: интегральная последовательность РТ, разрешения, СМЕ/ACK, замещение, десять сценариев испытаний и SVG. SOURCE_REVIEWED; RT-SEQ/BI OPEN, сборка и динамика не выполнялись. Далее KLUB-05.6d4c3c: интеграция и проверка замещения, CI. R5/master/WT32 не менять.


## KLUB-05.6d4c3c1 — characterization запроса замещения РТ

База d98cb6f7a4a4a1f26f2012fbf63617b9f7c5fd06. Предыдущий CI [50549874197](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549874197) подтверждён по журналу: 567 SME + 12 latch PASS. В рабочем силовом шаге извлечены неизменённые предикаты pre/post в vl80-equipment/include/vl80-rt-substitution-request.h, тест tests/rt_substitution_request_behavior.cpp подключён к SME CI. GCC C++17 -Wall -Wextra -Werror -pedantic: 207 PASS (192 комбинации + 15 последовательных проверок). BI-01 воспроизведён на предикатах и latch: отсутствие ACK или задержанная передача 46/47 немедленно фиксируют замещение; позднее восстановление не снимает latch под командой. Это characterization, не исправление; новый CI pending, полная сборка/динамика DEFERRED. [Справочник](docs/LOCOMOTIVE_REFERENCE/brake-interaction.md). BI-01–05 OPEN; R5/master/WT32 и классическая безопасность не изменены.

Далее **KLUB-05.6d4c3c2**: проверить CI нового коммита, разработать раздельные состояния ожидания ACK, подготовки 49/50 и 46/47, установленного РТ и действительного срыва; ограничить ожидание, обосновать время по модели, не задерживать экстренное, защиту, потерю команды или пары. До реализации составить целевые проверки. Sol Medium; High при выборе таймаута и межсекционного контракта. Полная сборка по указанию пользователя отложена.


## KLUB-05.6d4c3c2 — прототип автомата подготовки РТ

База 97e0746fe9a4777016083b3ba3a2d9b3bec2aade. CI 50616798040 (job 156185295232) подтверждён по логам: 567 SME + 12 latch + 207 characterization PASS. Добавлены vl80-equipment/include/vl80-rt-preparation.h, tests/rt_preparation_behavior.cpp и CI. Локально 70 PASS (-Wall -Wextra -Werror -pedantic, UBSan); диаграмма SVG распарсена и просмотрена после рендера Inkscape. [Контракт проекта](docs/LOCOMOTIVE_REFERENCE/rt-preparation.md). Монотонные стадии ACK→49/50→46/47→ЛК→ready, каждый срок отдельно и без производственных значений; известный отказ, потеря команды/пары, emergency и потеря достигнутых разрешений обходят ожидание. Оценка ЭКГ 38×.70=26.60 с по умолчаниям, 49/50 .40 с; расписание SDK/СМЕ и реальные сроки OPEN. Рабочий силовой код НЕ изменён; 70 проверок тестируют проект, BI-01–05 остаются OPEN; новый CI pending, полная сборка и динамика DEFERRED. R5/master/WT32 не затронуты.

Далее KLUB-05.6d4c3c3: проверить CI, спроектировать и протестировать shadow-адаптер входов с текущей сессией, fresh VUP/GV, аппаратными отказами, фазами до/после расчёта и ранними return; уточнить таймеры по активному XML/SDK, P и сброс GV return, КЭБ не должен преждевременно блокировать ВР. Не передавать власть прототипу до проверки адаптера и приёмки. Sol Medium, High при неоднозначных межсекционных/пневматических условиях.

## KLUB-05.6d4c3c3a — снимки shadow-адаптера РТ

База 8a275116e3653dbbefee6bff8c19814836919b92. Предыдущий CI [50617602849](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50617602849) success (856 проверок). Добавлены vl80-equipment/include/vl80-rt-shadow-adapter.h и tests/rt_shadow_adapter_behavior.cpp, CI. В VL80s сохраняется наблюдаемая сессия, снимаются before/after на всех четырёх выходах stepRheostaticBrake. Маппинг отдельно от старой защёлки; история ACK ограничена ролью/сессией, P после PT не сбрасывает эпизод. Ведущий без пары может дать валидный 0; валидный 0 нового источника принят как диагностический сброс (проектное допущение). На стенде 46 PASS C++17 -Wall -Wextra -Werror -pedantic + UBSan. В рабочей модели только снимки, без таймеров, вызова автомата, новых OUT и изменения прежней логики. Полная сборка/динамика DEFERRED, новый CI ожидается. [Справочник](docs/LOCOMOTIVE_REFERENCE/rt-preparation.md). BI-01–05 OPEN.

Далее KLUB-05.6d4c3c3b: подтвердить CI; сверить активную XML и порядок SDK/SME, допустимость auxiliary hard_fault при запуске, семантику смены источника/валидного нуля, P, GV return. Выбрать диагностические сроки с доказательствами, добавить трассу фаз до/после с одним dt и сравнение с прежней защёлкой; не изменять тормозную власть. Sol Medium; High для расписания SDK/SME. R5/master/WT32 не менять.


## KLUB-05.6d4c3c3b1 — автономный диагностический цикл

База 3b7ce253356947d3480ca5a7d3c4421570e63bf9. CI предыдущего этапа 50618914341 SUCCESS. XML: ЭКГ StepTime=.70 с, 38 механических переходов по три фазы (114 таймерных событий), номинально 26.60 с; 49/50 SwitchTime=.40 с, переход приостанавливается без обесточивания. ЛК переключаются в preStep без отдельного таймера. 27 с не являются уставкой: SDK Timer, порядок СМЕ, дискретность и обратный переход 49/50 остаются OPEN. Добавлен автономный RtShadowCycle: before с dt, after с 0, сравнение request/latch, тестовые сроки 1/4/2/1 с только на стенде. CI тест добавлен, NOT_RUN на момент записи. Рабочий силовой код не изменён. Далее проверить CI, расширить тесты переменного dt, исследовать SDK и подключить диагностический цикл к модели только с обоснованными сроками. BI-01–05 OPEN; R5/master/WT32 не менять. Sol Medium/High для SDK.


## RRS110 — план миграции ВЛ80С на RRS 1.10.0 (PLANNED / NOT_STARTED)

База постановки `f024012d3113e2cc41df969e59b9904ddb4e5988`; целевой исходный контракт RRS `894087875ce9277236f5fa391154b148a6758da1`; эталон EP1m `471ff31e087970f61b6f76b828763c627ea53248`. Подготовлен [план на 63 микроэтапа](docs/RRS110_VL80S_MIGRATION_PLAN_RU.md), [очередь и журнал](docs/RRS110_PROGRESS.md). Начать с RRS110-00.1 после команды пользователя. Выявленные ранее vc_inputs, TYPE30 params_size, TYPE39, Float/Qt/LZ4 различия не исправлены; SDK/релиз, сборка и live OPEN. Instant — узкие механические этапы, Sol Medium/High при неразрешённых API/ABI/порядке шага. Действующие KLUB/BI/RT статусы сохранены, не закрыты. R5/master/WT32 не менять; программный код не изменён.

## RRS110-00.1 — STATIC_PASS

База 1e288851f82bfb21d58608d31ddd2a8acd3e0158. [Манифест](docs/RRS110_BASELINE.md), полный инвентарь blob SHA. Исторический CI 50619460233 SUCCESS; сборка/live NOT_RUN. Рабочая ветка прежняя; R5/master/WT32 не менять. Далее RRS110-00.2: фактический SDK, Qt, compiler, ABI, релиз. G0 OPEN.

## RRS110-00.2 — SOURCE_REVIEWED / BLOCKED

[Аудит SDK](docs/RRS110_SDK_AUDIT.md): RRS upstream 1.9.4, CMake 3.29, GCC/MinGW >=13.1 Windows, Qt6; network не экспортируется проверенным CMake. Фактический SDK/ABI OPEN. Следующий независимый этап 00.3, G0 OPEN; 00.2 не закрыт. Код не изменён.

## RRS110 — обязательная фиксация целевой ветки

Указание пользователя 2026-12-20: выполнять портирование исключительно на `maisvendoo/RRS:v1.10.0-devel`, проверенный SHA `894087875ce9277236f5fa391154b148a6758da1` (на дату проверки). 1.9.x в CMake — числовые метаданные, не SDK-цель. Проверять HEAD upstream на каждом этапе; изучать изменения при движении ветки. Не считать отсутствие установленного релиза блокировкой сборки непосредственно с исходниками devel. См. docs/RRS110_SDK_AUDIT.md.

## RRS110-00.3 — CI baseline pending

Добавлен отдельный workflow `.github/workflows/rrs110-regression.yml`: пять CTest групп с Qt6 и пять дополнительных автономных C++ тестов. Ubuntu 24.04 — среда тестирования, не целевой ABI RRS. Старый SME workflow сохранён. Результат нового запуска PENDING; 00.3 IN_PROGRESS, G0 OPEN. Следующее действие — проверить jobs/logs, не переходить к 00.4 до фиксации результата. Цель v1.10.0-devel SHA 894087875ce9277236f5fa391154b148a6758da1.

## RRS110-00.3 — PASS (standalone baseline)

CI [50624890393](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50624890393), job 156210528838, tested SHA ecebd1fcccce0180de555de0259f3be0e3cba3c9. CTest 5/5, additional C++ 5/5. Qt 6.4.2, GCC 13.3.0, CMake 3.31.6, Python 3.12.3, Ubuntu 24.04. RT substitution characterization retains known startup defect. Artifact 17365945975. [Report](docs/RRS110_REGRESSION_BASELINE.md). Next 00.4: baseline build with pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1. G0 OPEN, SDK ABI/runtime NOT_RUN.

## RRS110-00.4 — baseline build PENDING

Добавлен `.github/workflows/rrs110-upstream-build.yml`, pinned upstream v1.10.0-devel 894087875ce9277236f5fa391154b148a6758da1. Ubuntu 24.04, source mode, KLUB OFF (базовый профиль), без исправлений production. Configure/build logs сохраняются даже при ошибках. Windows/Debian/EP1m control/KLUB ON/runtime NOT_RUN. Следующее действие: прочитать CI и классифицировать ошибки, G0 OPEN.

## RRS110-00.4 — Linux baseline captured / BUILD_FAIL

Run [50625122095](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50625122095), tested SHA 99d8dd9db51c2b970c7df1e2eca1731d2c84c410, upstream 894087875ce9277236f5fa391154b148a6758da1. Configure PASS; compile FAIL; artifact upload PASS. 48 compiler diagnostics captured. Old control API and pneumatic hose/cock geometry API. KLUB OFF; Windows/Debian/EP1M control and runtime NOT_RUN. Baseline evidence captured; 00.4 PARTIAL (platform checks pending), G0 OPEN. Next independent RRS110-01.1 API inventory; no production fixes yet.

## RRS110-01.1 — Vehicle/container STATIC_PASS

Pinned upstream 894087875ce9277236f5fa391154b148a6758da1. Matrix in docs/RRS110_VEHICLE_API_AUDIT.md. Preserve fallback and >0.5f threshold; use vc_inputs.contains/getValue/size. Old keyboard members absent from active Vehicle API; equipment migration separately audited, no fake compatibility fields. No production changes. Next RRS110-01.2. G0/G1 OPEN; 00.4 PARTIAL.

## RRS110-01.2 — IOController STATIC_PASS

Native IOController signatures, four XML types, one cab per section, GET_MODULE and Linux link verified. Report docs/RRS110_IOCONTROLLER_API_AUDIT.md. Runtime lifecycle, animations, mouse/key behavior and rejected commands remain NOT_RUN; no production edits. Next 01.3; G0/G1 OPEN.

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


## RRS-STD-01 — инвентаризация имён (DRAFT, документация)

База 2e93f47e3f7ac8ccdc8907d838f0cc7c02b71cb4. [Карта](docs/RRS_STD_01_ADDRESS_UNIFICATION_RU.md), коммит e6cd715f99263e233b17f052b0e7e5a3df7a30b2: 78/78 XML-органов ВЛ80С классифицированы: 34 общих кандидата, 24 функциональных аналога с оговоркой, 20 остаточных органов. ЭП1м 471ff31e087970f61b6f76b828763c627ea53248, 74 записи. Проектные имена, не изменение текущих ControlID/SignalID; подтверждённая совместимость VL60 100..167 сохраняется. КЛУБ 144..199 — предложенный общий профиль дисплея; legacy коллизия 193..199 открыта. Следующее в этом отдельном документальном направлении: семантика C++ и ВЛ60, полная карта выходов, решение по версии/адаптеру. Основной следующий этап M01 после I04 (геометрия и оставшиеся native inputs) не заменён. Код, R5/master/WT32 не изменены; runtime не проверялся. Instant — для сверки; Medium — для миграции.

## RRS-STD-03a — HEADER_INVENTORY_COMPLETE / SEMANTIC_MAP_OPEN

Ветка RRS_vl80_Cockpit, база `ae8d0efb047005e2da3cc5ffa24c844c36948f10`. [Отчёт](docs/RRS_STD_03_ADDRESS_MAP_RU.md), [реестр](docs/RRS_STD_03_SIGNAL_INVENTORY.csv), [crosswalk](docs/RRS_STD_03_SIGNAL_CROSSWALK.csv). 2122 объявления: ВЛ80С 161 legacy + 813 OUT (974 уникальных), ЭП1м 678, ВЛ60 470 (458 уникальных, 12 алиасов). Пересечения ВЛ80С–ЭП1м 381, ВЛ80С–ВЛ60 208. Размер текущего analogSignal=1400; проект диапазонов (не утверждён) 0..699 ЭП1м, 700..1199 аналоги ВЛ60, 1200..1399 остаток, 1400..2379 OUT +1000; ёмкость 2400 требует проверки SDK и миграции клиентов. Следующий документальный этап STD-03b: смысловая карта 161 legacy, затем STD-03c 813 OUT и аудит потребителей. Приоритет ЭП1м, затем ВЛ60, затем ВЛ80С; не менять C++/XML до утверждения карты. STD-AUDIO-01 и RRS-AUX-R01 отложены до завершения адресации. M01-I04 только isolated/static CI PASS, full runtime OPEN; основной M01 геометрия и оставшиеся native inputs не заменён. R5/master/WT32 не затронуты. Medium рекомендуется для смыслового сопоставления; Instant для механической сверки.


## RRS-STD-03b/c — CANDIDATE_MAP_COMPLETE / SEMANTIC_VALIDATION_OPEN

База документации STD-03b `389b82f5c3f30dda0f35acbebcb67a905e321dbe`, STD-03c `9471c2f4822b77f54e887df7fc914453142a7584`. Рабочая ветка RRS_vl80_Cockpit. [Legacy](docs/RRS_STD_03_LEGACY_SEMANTIC_MAP.csv): 161 строк, 98 кандидатов ЭП1м, 58 ВЛ60, 5 без кандидата. [OUT](docs/RRS_STD_03_OUT_SEMANTIC_MAP.csv): 813 строк, 18 групп, 43 связанных ЭП1м, 15 ВЛ60, 755 сохранить с открытым исследованием. Все 974 исходных ID покрыты, OUT+1000 уникальны в 1400..2379. Это предварительная классификация по заголовкам, не доказанная эквивалентность; FinalID пуст. Следующий STD-03d: проверить writers, шкалы, кабины, неоднозначные соответствия и алиасы, затем SDK и потребителей STD-04. Не считать 755 уникальными для ВЛ80С. C++/XML не изменены, сборка/runtime NOT_RUN. R5/master/WT32 не затронуты. AUX-R01/AUDIO-01 отложены. Medium для семантического аудита.


## STD-03d1 — PARTIAL WRITER AUDIT

[Аудит приборов](docs/RRS_STD_03D_WRITER_AUDIT_RU.md): проверены активные writers ВЛ80С и ЭП1м, различия BC /1.0 vs /1.6, ток abs vs signed, KV2=98 (кандидат ЭП1м 19), валы 7/8 один источник. Следующий STD-03d2: безопасность, лампы, вспомогательные машины, звук; полная проверка потребителей OPEN. CSV кандидатов ещё требует коррекции. C++/XML не изменены, runtime NOT_RUN. R5/master/WT32 не затронуты.


## STD-03d2 — STATIC PARTIAL

Safety/lamp writer audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md. Legacy/OUT lamp and RB aliases confirmed by source, EP1m KLUB 181 bit encoding and 182 lamp number distinct, FR active readiness vs commented inverse, VU BRD trips vs commented fan states. EP1m module polarity and consumer audit OPEN. Next STD-03d3 auxiliary machines; AUX-R01 full model comparison deferred. No code changes, runtime NOT_RUN, CSV corrections pending. R5/master/WT32 untouched.


## STD-03d3 — STATIC PARTIAL

Auxiliary writer audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md. Confirmed command/power/ready/omega channels, cooling aliases, bypass priority and aggregate readiness. Fan loop bounds and physical units implementation remain OPEN. AUX-R01/AUDIO-01 deferred. Next STD-03d4 sound encoding. CSV corrections pending, no code changes, runtime NOT_RUN; R5/master/WT32 untouched.


## STD-03d4 — STATIC PARTIAL

Sound audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md: packed float contract, active vs commented writers, low/high fan pairs, rolling bands, zero vs canonical off, brightness offset observation. Player/resources OPEN. Next STD-03d5 reconcile candidate CSV and evidence. AUX-R01/AUDIO-01 deferred. No code changes, runtime NOT_RUN; R5/master/WT32 untouched.


## STD-03d5 — RECONCILED PARTIAL / STD-04 NEXT

Updated 50 legacy and 49 OUT rows from STD-03d1..4 evidence (commits 72167395e67606472cc30c54857e964ef72ac165, cb0cfdb5c01d292b6bc3002be14c68a2a2435ef4). Coverage remains 161+813; final IDs empty. FORMAT_MATCH means writer format only, not full compatibility. KV2=98 candidate EP1m 19; KV1=99 separate; fan LOW/HIGH not assigned; raw pressures and packed sounds distinct. Remaining candidate rows are not verified. Next STD-04a: inspect pinned RRS SDK signal capacity, serialization, bounds and TCP consumers before selecting address range; STD-04b resource bindings and collisions. No C++/XML changes, runtime NOT_RUN. R5/master/WT32 untouched. AUX-R01/AUDIO-01 deferred.


## STD-04a — STATIC PARTIAL

[SDK capacity audit](docs/RRS_STD_04A_SDK_CAPACITY_RU.md): dynamic vector, uint32 count, full vector serialization, LZ4 framing, viewer sound bounds. 2400 plausible, not approved; QDataStream default double precision expected, beta capture OPEN. Next STD-04b animation/IO/resource/TCP consumers and bounds; runtime NOT_RUN. No C++/XML changes; R5/master/WT32 untouched.


## STD-04b1 — STATIC PARTIAL

[Consumer audit](docs/RRS_STD_04B_CONSUMERS_RU.md): animation/IO/sound bounds checked, reference codec supports variable count up to 65536, current shared vl60 sound and vl60k animation resources require dedicated VL80S pack. Imported KLUB XML 144/145 not active integration proof. Next STD-04b2 full XML/display inventory and installed beta resources. No code changes, runtime NOT_RUN, R5/master/WT32 untouched.


## STD-04b2a — PARTIAL

323 VL60 animation XML paths inventoried in docs/RRS_STD_04B_RESOURCE_INVENTORY.csv; six bindings checked, 317 PATH_ONLY. Next STD-04b2b batch XML binding extraction and KLUB display internals. Installed beta resources OPEN. No code/resource changes, runtime NOT_RUN; R5/master/WT32 untouched.


## STD-04b2b — PARTIAL

Verified all six VL60 wheel XML IDs 1..6 and roof GV/Pant1/Pant2 IDs 100/101/102. EP1m roof candidates 200/201/202. Inventory 13/323 XML read, 310 PATH_ONLY; reverse index docs/RRS_STD_04B_REVERSE_BINDINGS.csv contains 13 verified bindings only. Imported KLUB display reads EP1m constants directly including SIGNAL_TIME 206 outside 144..199; ALSN 0 white,1 red,2 red-yellow,3 yellow,4 green, FB controls additional green indications. Full display data transfer and installed beta resources OPEN. Next batch cab instruments and switches. No C++/XML changes, runtime NOT_RUN, R5/master/WT32 untouched.


## STD-04b2c — PARTIAL

VL60 cab1 XML verified: controller 53, reversor 51, speed 38, CU pressure 40, FL 48, BC 47, BP 49, ER 50. Inventory 21/323 XML read; 302 PATH_ONLY. Reverse index updated. EP1m preferred; physical scales and per-cab semantics must be preserved.

KLUB acceptance requirement agreed with developer: exact equality of EPK state 181 (1 or 2) gives exclusive active display mode; state 3 satisfies neither. This is consistent with intended single active cab, not a confirmed upstream defect. Display power 144/145 separate. Investigate actual computational authority, EPK electrical/pneumatic interlocks and loss of inter-section connection before integration; inactive cab must not spuriously intervene, but never suppress legitimate safety braking. Do not infer actual interlock from display code. No code/resource changes, runtime NOT_RUN. Next cab electrical gauges and brake handles; R5/master/WT32 untouched.


## STD-04b2d — PARTIAL

Verified VL60 cab1 XML: Kluch_367=54, Kran395-ruk=57, Kran_kombin=56, Amp1=44, Amp2=45, kV_engine=43, kV_input=42, selsin=46. Inventory 29/323 XML read, 294 PATH_ONLY; reverse index refreshed. EP1m candidates 23 (key presence, not automatically equivalent to rotation), 24 (key position), 26 (395),25 (combined),18 (engine current, not both VL80S meters),19 (line voltage). Preserve distinct signed currents and raw diagnostic values; EKG selsin VL60 candidate, no EP1m equivalent established. XML ID verification only, keypoint/scale and installed beta validation OPEN. Next cab switches/lamps or automated bulk extraction. No code/resource changes, runtime NOT_RUN, R5/master/WT32 untouched.


## STD-04b2e — bulk scanner added, execution OPEN

Read-only Python standard-library tool tools/rrs-wire-reference/xml_signal_inventory.py scans XML directories, emits inventory.csv and reverse.csv, reports malformed XML, invalid and out-of-range IDs, returns nonzero on errors or empty scan. Example from repository root: python tools/rrs-wire-reference/xml_signal_inventory.py D:/RRS/RRS-source --directory data/animations/vl60 --directory data/sounds/vl60 --capacity 2400 --output audit-vl60 . Capacity 2400 is a proposed audit threshold, not an approved runtime contract. Scanner handles explicit SignalID elements only; specialized references remain OPEN. Tool committed and reread; execution NOT_RUN, local source checkout unavailable in current environment (GitHub DNS failure). Existing 29/323 verified rows unchanged. Next run synthetic tests and full scan on pinned source checkout, reconcile results, inspect installed beta separately. No locomotive code/resource changes, R5/master/WT32 untouched.


## STD-04b2g — отрицательные адреса анимаций

В проверенной ревизии RRS 894087875ce9277236f5fa391154b148a6758da1, viewer/src/ProcAnimation.cpp, anim_step проверяет signal_id >= 0 и границу массива. При отсутствии допустимой привязки server_signal остаётся 0; фиксированные анимации выходят раньше. SignalID=-1 для обычных анимаций классифицировать UNBOUND, не выделять новый адрес. Не распространять автоматически на звуки и специальные модули. По предыдущему локальному разбору архива прочитаны 323/323 XML ВЛ60, 10 резервных привязок -1; сверка архива с закреплённой ревизией и публикация CSV ещё OPEN. На GitHub ранее подтверждены 29 XML. Следующий этап: сверка и публикация реестров, затем звуки. Код и ресурсы не изменены; runtime NOT_RUN. R5 не менять.


## STD-04b2h — реестр ресурсов ВЛ60

Опубликованы 323 привязки XML из локального архива ресурсов: 29 ранее проверенных по закреплённой ревизии совпали по ID, 284 ARCHIVE_READ, 10 UNBOUND (-1). Обратный реестр: 313 привязок, 229 различных неотрицательных ID. Источник архива не подтверждён полностью по SHA; перенос выполнен по сортированному списку путей, полное побайтовое сравнение с upstream OPEN. Реестры: docs/RRS_STD_04B_RESOURCE_INVENTORY.csv (0f92761), docs/RRS_STD_04B_REVERSE_BINDINGS.csv (03289c2). Это аудит ресурсов ВЛ60, не новая адресация ВЛ80С. Код, ресурсы, R5 не изменены. Следующий этап STD-04b3 — звуковые привязки; runtime NOT_RUN.


## STD-04b3 — звуковые ресурсы ВЛ60

Закреплённая ревизия RRS 894087875ce9277236f5fa391154b148a6758da1, data/sounds/vl60/sounds.xml: 223 Sound, 222 уникальных ID, 55 Loop=1. ID420 два пространственных источника пескоподачи, сохранять обе записи. Реестр docs/RRS_STD_04B_VL60_SOUND_BINDINGS.csv (e96b7b5). Числовые пересечения с декларациями: {"VL80S_LEGACY":85,"VL80S_OUT":23,"EP1M":218,"VL60":222}; docs/RRS_STD_04B_SOUND_NUMERIC_OVERLAPS.csv (cbbc120). Пересечение не означает семантическое соответствие. Например VL60 247 щелчок подсветки приборов, VL80S 247 звук МВ1. Предлагается отдельная конфигурация звуков ВЛ80С, общие ресурсы ВЛ60 не менять. Сохранять packed sound_state_t и пространственные источники; ЭП1м приоритет. WAV, установленная beta, фактическое воспроизведение и XML ЭП1м ещё OPEN. Следующий этап STD-04b3b — ресурсы ЭП1м и семантическая сверка. Код/ресурсы/R5 не изменены, runtime NOT_RUN.

## DOC upkeep / STD-04b3b — SOURCE_REVIEWED

Verified base `7ccf58265ebe2ccbf14821ec79c2ff32fe30504b`. The [thematic change history](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) distinguishes the branch snapshot from unreviewed older individual commits. Updated [sound](docs/LOCOMOTIVE_REFERENCE/13-sound.md), [validation](docs/LOCOMOTIVE_REFERENCE/16-validation.md), [address map](docs/LOCOMOTIVE_REFERENCE/cockpit-address-map.md) and [consumer audit](docs/RRS_STD_04B_CONSUMERS_RU.md). Pinned EP1m XML: 312 emitter records, 311 distinct SignalID, 222 distinct numeric overlaps with the documented VL80S OUT snapshot; XML inventory and CSV comparison only. Legacy 193 no longer emits crane 254 handle shift; OUT 431 remains. Next technical address stage STD-04c: verify effective writers and consumers and draft a collision-free map; installed WAV/live audio and full RRS runtime NOT_RUN. Documentation maintenance: backfill remaining historical sections and review new commits without changing source. No changes to R5/master/WT32.

## M01-I05.2–I05.4 — hose geometry SOURCE_REVIEWED

Verified technical base `e771adc92e34198992a7f24a13e280c3f955776f`; the [separate diffs of ten commits](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) cover the temporary VL60K BP/FL/BC XML, six local loaders and six spatial calls. Aft IL retains legacy position API and its own Length=0.71 m XML. Topology, pressure/flow and control order do not change in these patches. No workflow runs returned for this technical SHA; live RRS/Joint and the future VL80S body fit are not validated. [Inter-section pneumatic details](docs/LOCOMOTIVE_REFERENCE/pneumo-intersection.md), [configuration profiles](docs/LOCOMOTIVE_REFERENCE/14-config.md). Next technical checks: verify SDK build/runtime and migrate IL separately after evidence. Documentation backlog continues with faults/protection. R5/master/WT32 untouched in this documentation change.


### M01-I05.15 — hose geometry CI checkpoint

CI VERIFIED (static contracts and isolated controls only), tested commit `cf46be248df0327bd0379de17d2c842633917c73`. Baseline run [50757778134](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778134), job 156629443682: 6/6 CTest, project contracts PASS (individual geometry test name not printed). Control access run [50757778177](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778177), job 156629444569: 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions (39249 total), 273 combinations. Seven spatial calls and four local XML configs implemented. TEMPORARY_VL60_GEOMETRY remains provisional; exact beta resource comparison, Joint module compatibility, full RRS build, live dynamics and animation NOT_RUN/OPEN. No acceptance of full 02.3 implied. Next: review remaining native control migration against current branch plan; preserve parallel STD work and R5.

## DOC upkeep — I05 checkpoint and fault/protection reference

Reviewed individual diffs of 11 commits through `68e5568e0dccc5dbcce66cfb37a36407de839609`; [thematic history](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) and [XML chapter](docs/LOCOMOTIVE_REFERENCE/14-config.md) now reflect rear IL spatial migration and provisional 710 mm geometry. The [fault/protection chapter](docs/LOCOMOTIVE_REFERENCE/15-faults.md) distinguishes injection, latched protection and OUT diagnostics; source review only, no live or factory validation. Next documentation backfill: safety/KLUB and TCP. No production changes.


### M01-I06 — СМЕ: статическая интеграция и CI (2026-12-21)

- COMMON 192 `CTRL_SME_FWD`, 193 `CTRL_SME_BWD`: Switcher 0/1/2, нейтраль 1, самовозврат; Shift/Ctrl + Minus/Equals. Оба профиля: 60 CAB1 + 20 COMMON.
- `stepSME` отключает legacy keys, использует проверку `hoseCommand`: 0 disconnect, 2 connect, иначе без новой команды; штатный шаг и транспорт VL80SME сохранены.
- Проверенный SHA `2c4bb1da40120cab65f841266ece2f0abbdcbadf`: [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549678) SUCCESS, 6/6 CTest, RT shadow 14; [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549650) SUCCESS, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions. Новый SME routing test статический; эти численные проверки не являются динамическими тестами СМЕ.
- Статус: STATIC_CI_VERIFIED; динамический тест команд СМЕ, полная сборка RRS, живой TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг M01-I06.11 — изолированный тест динамики команд СМЕ, затем приёмка M01. Архив R5 не изменять.


### M01-I06.16 — динамическая проверка СМЕ (2026-12-21)

SHA `295c390d872096696f3a6eb3b628b8970a92221a`: [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693709) SUCCESS, 166 SME assertions / 9 command combinations; 5859 hose, 100 rod, 117 shutoff, 33173 anglecock; [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693969) SUCCESS, 6/6 CTest. Реальные методы VL80SME и маршрутизация извлекаются из исходников, контейнер upstream RRS, граница LegacyKeyDevice/Device подменена. Проверены удержание, нейтраль, независимость, невалидные значения, конфликт, ready, число слотов и независимое подтверждение. M01-I06 ISOLATED_CI_VERIFIED. Полная сборка, реальный Device/Joint, TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг — сверка критериев приёмки M01/02.3, без автоматического закрытия открытых проверок. R5 неизменяем.

## SOUND — дорожная карта (2026-12-21)

[План звуковой системы](docs/RRS110_SOUND_DEVELOPMENT_PLAN_RU.md): SOUND-01A/STD-04c NEXT, 01B–10 OPEN. Сохранять 615, 60 CAB1 + 20 COMMON, существующие OUT и физику. На базе `6a598455494845937610c97415e2c86c2640f6c1` оба vehicle XML используют vl60; собственный sounds.xml пуст. Проверены порядок volume/pitch и счётчики RRS, архитектура событий ЭП1м и идеи TWS. Предложение по отдельной области звуков >=1400 не утверждено до аудита и проверки beta. I02 сохраняется отдельной задачей, базовый CI для 149ec51 SUCCESS (50814837989), inventory SUCCESS (50814841030); routing/build/live/audio не подтверждены. Никаких новых технических статусов приёмки. Сначала реестр и карта, затем нативные события, органы управления, реле/контакторы, вспомогательные машины, гибридный ТЭД, WAV/геометрия и живой тест.


## SOUND-01A.1 — legacy sound inventory (2026-12-21)

[Реестр](docs/RRS110_SOUND_LEGACY_REGISTER.csv), commit 0957dec50e6e23fda4822dcbf9064ae45ab29847: 92 declared sound IDs, 46 active writers, 4 forced zero, 42 without active writer; no duplicate IDs in this enum. Lexical extraction excludes comments. VL60 binding CSV: active 297–299 unbound; 201/202/203/205/221 semantic mismatches. Binding semantics and live audio not verified. Native SoundManager unchanged; prioritize existing EP1M algorithms, STANDARD TED first; extended smoothing/crossfade deferred to separate optional task. Next SOUND-01A.2 inventory future apparatus and allocate collision-free IDs after capacity audit. No production changes, no new formal acceptance.


## SOUND-01A.2 — preliminary apparatus register

Candidate CSV: docs/RRS110_SOUND_CANDIDATES.csv (547f8451fcda68ebaeb85e440114627927fb275b). 119 rows: 42 control-state candidates, 6 native contactors, 1 K135 relay, 30 other state candidates, 34 EKG contacts deferred to avoid duplicate audio, 6 handle/key events. These are candidates, not 119 verified independent functions; shield215/216/228/229 and non-OUT devices still require audit. Current declared vector capacity 1400, 974 distinct numeric IDs in two headers including count constants, 426 numerical holes within vector (count constant excluded from hole calculation); 301–399 explicitly reserved, 1380–1399 numerically vacant. Holes are not approved allocations. No new sound IDs assigned, no vector expansion. Next SOUND-01A.3: verify actual XML consumers and native handle/contactors APIs, propose small first allocation within existing capacity. Native engine only; no code or runtime tests in this package. Formal acceptance 9/63 unchanged.


## SOUND-02A — native handle/key publication

Implementation dd670f2008d368be59a996a708f9d20a228d7fb9: IDs 1382/1383 PneumoBrakeLock LOCK_HANDLE_INSERTED/REMOVED; 1384/1385 AutoTrainStop KEY_INSERTED/REMOVED. Existing vector capacity unchanged. Five source/header/controller XML files checked for numeric collisions before allocation; complete consumer audit remains open. EP1M donor API confirmed, full compile/runtime and WAV bindings NOT_RUN. Four new publishers implemented, 50 active by previous lexical inventory plus four; formal acceptance 9/63. Next: verify CI, add native contactor sounds and KM84 handle events. No core changes.


## SOUND-04A — contactor and relay publication

Implementation d07aa8c364a8991771f050c85c1ef68ba1865a93: 1386–1389 LK51–54, 1390–1391 excitation contactors, 1392 K135. Native CHANGE_SOUND, null-safe publication, existing capacity unchanged. Five source/header/XML files checked for numeric collisions; full consumer audit, compile, CI and WAV binding remain open. 57 active publishers by previous inventory +11. Formal acceptance 9/63. Next verify native API/build and add KM84 handle events. No core or physics changes.


## SOUND-02B — KM84 handle audio

Implementation 025b5189634ef04a7f91bb979b22c48c3015195d. IDs 1380/1381 use existing is_revers_handle Trigger ON_SOUND/OFF_SOUND through ControllerKM84 getSoundState/getSoundSignal; original insertReversHandle and interlocks unchanged. NUM_SOUNDS 3->5, old indices preserved. 59 active publishers (46+13). Native Trigger startup/repeat behavior, full compile, CI and WAV bindings NOT_RUN. Next consolidate sound ID register and test native events before further expansion. Formal acceptance 9/63. Core and physics unchanged.

## DOC upkeep — SME, KM84 and native audio

Reviewed 145 individual diffs through `d8830527ec6805d8589db6b920be611e08d8e12d`; [thematic history](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md), [SME](docs/LOCOMOTIVE_REFERENCE/08-sme.md), [XML](docs/LOCOMOTIVE_REFERENCE/14-config.md) and [sound](docs/LOCOMOTIVE_REFERENCE/13-sound.md) updated. 80 Controls confirmed in each profile. M01-I06 CI scope remains isolated; source publication of sound IDs is not WAV/runtime acceptance. No production changes.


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


## SOUND-07D.4 — reserved KLUB audio channels

Static audit: EPK 297–299, 1384–1385 already published; upstream BP_DRAIN_FLOW_SOUND returns silence. KLUB ON_SOUND and BUTTON_SOUND exist; shadow calculation has no safety authority. Reserve 1644/1645 and publish explicit silence in all builds until authority and event lifecycle are validated. These are reserved silent slots, not active sound sources; 337 active discovered publications unchanged, tail reserve 1646–2399 (754). Upstream beep timer may continue after power loss; runtime unverified. Next SOUND-07D.5 static regression; full build/audio NOT_RUN.


## SOUND-07D — итог / следующий этап

Статус: STATIC_AUDIT_AND_CI_VERIFIED (резервирование, не активация КЛУБ). Технический коммит `77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43`: baseline 50851181162, control access 50851181091, legacy inventory 50851181137 — SUCCESS. ID 1644/1645 уникальны в vl80s-signals.h и безусловно обнуляются. 337 действующих публикаций, 2 зарезервированных, хвост 1646–2399 (754), массив 2400. ЭПК 297–299/1384–1385 сохранены. Полная сборка SDK, прослушивание и активация КЛУБ NOT_RUN; формальная приёмка не изменена (9/63). Далее SOUND-08A — сначала код. Переиспользовать существующий реестр SignalID: уточнить программный контракт событий и параметров, реализовать недостающую логику через штатный SoundManager и проверить адреса и поведение тестами. Для будущего банка фиксировать ожидаемые имена WAV, режим и позицию без поиска файлов; отсутствующие WAV не блокируют реализацию. Подбор WAV и сверка источников/лицензий отложены до комплектования банка владельцем. Рабочий SoundDir не переключать до готовности минимального банка. Работать в Instant небольшими пакетами. Архив R5 и ядро не менять.


## SOUND-08A.2 — карта публикаций

309 прямых именованных публикаций извлечены из текущего C++; динамические адреса отдельно. docs/RRS110_SOUND_PUBLICATIONS.csv содержит предлагаемые имена WAV, не подтверждённые ресурсы. ЭП1М (312 XML-привязок) — программный образец, TWS/ZDS — источники ресурсов; WAV подбирает пользователь. Далее SOUND-08A.3 — XML-контракт и штатные алгоритмы оборудования, без переключения SoundDir.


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

## DOC upkeep — audio signal map

Reviewed 114 individual diffs through `f7be5ccb9e8118b2f348549730193599cb8951e9`. See [thematic history](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) and [sound range map](docs/LOCOMOTIVE_REFERENCE/13-sound.md). Distinguishes active publications, silent reserved KLUB slots, drafts and isolated CI from audible runtime. Current implementation pointer remains SOUND-08A.7a above; no change to production files or acceptance.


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


## SOUND-OPT — индивидуальное отключение звуков в XML

Решение разработчика: один основной редактируемый XML звукового банка; каждый Sound можно исключить индивидуально до загрузки ресурсов. Приоритет — отсутствие загрузки WAV, создания буфера и источника для отключённой записи, а не нулевая громкость. Не вводить неподдерживаемый Enabled в штатный XML: сначала проверить pinned SoundManager; совместимый базовый способ — исключение/комментирование целого блока Sound, либо локальный генератор XML при необходимости. Сохранять SignalID и алгоритмы, не менять ядро RRS. Не расширять второстепенные звуки до аудита RAM/CPU. SOUND-08A.9g: завершить черновые привязки с индивидуальным отключением, не активировать неполный банк; проверить загрузчик и затем измерить ресурсы. Runtime memory verification OPEN.


## SOUND-08A.9g.1 — XML opt-out and final six draft bindings

Pinned SoundManager loadSounds does not read Enabled. It iterates Sound nodes, resolves Filename, uses loaded_sounds cache or loads resource. Never deploy authoring XML directly. New docs/sound-drafts/apparatus-extra-sounds.xml contains six IDs 1695–1700, Enabled=0 by default; all six excluded until local generator or upstream support exists. CSV updated, 1679 codec expression corrected. Proposal to upstream: optional Enabled integer 0/1 default 1, skip before resource lookup/allocation. No core edits. Next 9g.2 local offline generator and tests, then resource audit; no further secondary sounds. Full SDK/listening/RAM NOT_RUN. Tail 699.


## SOUND — заморозка расширения (решение разработчика)

Не добавлять новые звуковые каналы, алгоритмы и SignalID без отдельного разрешения разработчика. Сохранить существующие реализации и адреса. Разрешены исправления дефектов, завершение XML-привязок, индивидуальное Enabled=0/1 через совместимый генератор, тесты, оптимизация RAM/CPU и акустическая настройка. Следующий этап SOUND-08A.9g.2, затем ресурсный аудит и испытания. Не активировать неполный банк, ядро RRS и R5 не менять. Резерв 1701–2399 не является целью заполнения.


## SOUND-08A.9g.2 — offline XML filter

IMPLEMENTED_TEST_PENDING: tools/generate_sound_xml.py source destination filters Enabled=0, strips Enabled=1, defaults absent to 1, rejects invalid/duplicate flags, atomically writes distinct output. Python 3.9+ standard library. Tests: python tests/test_sound_xml.py. No active bank change, no new IDs, no RRS core changes. Next run tests and resource audit. Do not deploy incomplete draft. Freeze remains active.


## SOUND-08A.9g.3 — local filter behavior verified

Local Python execution of reproduced generator function passed filter/default/strip, invalid and duplicate flags preserving output, same-path protection, all-disabled output. Exact repository test suite and full SDK build remain pending. Pinned sound-signal.h confirms bool overload createSoundSignal(bool is_play); EKG call valid. No production changes. Next SOUND-OPT-01 resource audit; sound expansion frozen.


## SOUND-OPT-01a — static buffer reuse audit

Pinned RRS SoundManager caches ASound by dir_path + Filename string. Cache hit uses ASound copy constructor; asound.cpp copies buffer_ IDs and calls alGenSources(1), so same exact path shares OpenAL buffer IDs but has independent source. Six inactive draft XMLs: 64 bindings, 46 distinct filename strings. Counts are potential, not active resources. Two identical sections using same resolved path may share buffers in same manager, but each binding creates source. RAM/CPU measurement and buffer lifetime review pending. No new sounds, no active bank or core edits. Next SOUND-OPT-01b source count and lifetime audit.


## SOUND-OPT-01b — upstream resource lifetime questions (static)

Pinned RRS 8940878: ASound copy constructor copies buffer_ and wavData_ pointers; destructor calls deleteWAVEDataContainers, alDeleteSources and alDeleteBuffers. SoundManager stores raw ASound pointers and its destructor only destroys context and closes device. Questions for author: ownership of shared buffers, release of ASound/log objects and behavior on repeated vehicle loading; not confirmed runtime leaks. MaxSources default 65535, clamped 1..1000000, passed as ALC_MONO_SOURCES request, not measured capacity. Context attribute list has two elements with no explicit terminating zero: ask author to verify API contract. Do not edit core. Runtime tests pending. Next SOUND-OPT-01c offline bank inventory and measurement procedure; no new channels.


## SOUND-OPT-01c — offline WAV inventory

IMPLEMENTED_TEST_PENDING: tools/audit_sound_bank.py config.xml bank_directory prints JSON inventory, enabled/disabled counts, exact filename reuse, PCM size estimate, SHA256 identical file groups, missing/unreadable files. Read-only; standard Python wave supports PCM formats supported by installed Python, not all RRS WAV variants. Incomplete inventory returns exit 1. Tests tests/test_audit_sound_bank.py written, not executed. No new IDs, no active bank changes. Next run exact tests and prepare runtime measurement procedure.


## SOUND-OPT-01d — automated tests and measurement protocol

Baseline workflow now explicitly runs both sound Python test scripts and triggers on their tool changes. CI result PENDING, do not claim PASS until checked. Windows measurement protocol docs/SOUND_RESOURCE_TEST_RU.md. No active bank, production code, SignalID or RRS core changes. Next verify CI and proceed to bank assembly/acceptance.


## SOUND-OPT-01e — standalone regression verified

GitHub Actions 50888575279 on 006d7f3: completed success; explicit sound XML and WAV inventory test step success, standalone CMake build, five registered tests and additional brake/RT tests success. Sound feature expansion frozen; software utility work VERIFIED in standalone CI. Full RRS SDK build, working WAV bank, runtime RAM/CPU and acoustic acceptance OPEN. Do not equate standalone regression with full locomotive acceptance. Return to main locomotive work; pending sound bank and runtime acceptance tracked separately. No production changes.


## M01-I07.16 — KM84 dependency order

Moved N414 calculation before N415/E115 in ControllerKM84::preStep. Same contact matrix, no changes to IDs or mechanical interlocks. Removes previous-invocation dependency on N414. Static source verification only; CI and full SDK pending. Further audit: blocked requests vs forced zero, unreachable revers_pos<0 animation branch (do not change scale without consumer audit), XML brake index bounds and angles, timer/selsyn ownership. Next KM84 mechanical interlock reference and regression. Sound expansion frozen.


## DOC-CHM-KM84 — справочник реального ВЛ80С (2026-12-22)

База: HEAD 8529ae0e29230518518dfc4b91e3b52935d21fc0 до документационных коммитов. Полученные от разработчика сведения о распакованном ВЛ80с.chm / VL80S_HTML.rar (698 записей, 487 HTML, ~200 иллюстраций) зарегистрированы как вторичный источник. В docs/LOCOMOTIVE_REFERENCE/control-km84.md добавлена выборка 19 контактных групп из html/kontroller.htm с проводами и сравнением с preStep. Н32 vs N302 на 39–40 — OPEN, не доказанный дефект. M01-I07.16 N414 before N415/E115 уже исправлен в C++, устаревшее замечание удалено. Заводская сверка вариантов, полное чтение CHM, механическая блокировка и runtime OPEN. Следующая техническая работа — KM84 механические блокировки и регрессия, никаких повышений CI/приёмки. Ядро RRS/R5 не изменены.
