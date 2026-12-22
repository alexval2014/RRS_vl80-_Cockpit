# Нативные органы управления и I02 — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [11-cockpit.md](../11-cockpit.md) · [12-tcp.md](../12-tcp.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b6 — межсекционная пневматика, управление, индикация

Добавлены четыре функциональные SVG-схемы (линии FL/BP/BC/IL, воздух управления, распределение питания, публикация сигналов пульта); исправлена ранее неверная ветвь РД304 на схеме тормозов. Таблицы legacy/OUT и ламп пульта сверены по vl80s-signals.cpp и vl80s-output.cpp. Статусы PN-SME, PN-CTRL, BRMECH, SDK, заводская сверка и динамика не повышены. Пять SVG успешно разобраны XML-парсером, отрисованы Inkscape и просмотрены; проверка браузером OPEN. Сборка RRS не выполнялась; изменений кода нет.

Далее DOC-02b7: полный адресный/функциональный обзор индикации, XML-привязок и штатного TCP; затем DOC-01b6g и KLUB-05.6d4c3c остаются OPEN. Рекомендуемый режим — Sol Medium; High при исследовании несовместимого SDK или неоднозначной семантики сигналов.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## DOC-02b7 — адресный справочник пульта и штатный TCP

Подготовлены [адресный справочник](../../../docs/LOCOMOTIVE_REFERENCE/cockpit-address-map.md), два CSV (88 ControlID и 975 SignalID), автономный HTML-поиск и SVG обмена. 57/57 входов XML обоих профилей читаются моделью; 31 только объявлен. 813 OUT и 93 legacy с найденными присваиваниями, 69 legacy без явной записи в проверенных 50 CPP. Статический аудит, не подтверждение приборов/транспорта. Проверены совпадение ID заголовков и XML, уникальность, предел 1400, соответствие CSV/HTML, XML SVG, визуальный рендер Inkscape, JS syntax и фильтры на заглушке DOM. Chromium не запустился (отсутствует бинарник); браузерный просмотр OPEN. Контракт TCP R3 исторический, текущая версия ядра, live-test, сжатие, действительные 3D-привязки и аппаратная проверка OPEN. Программный код не изменён.

Далее DOC-01b6g: итоговая последовательность реостатного торможения, диаграмма переходов, разрешения, ACK/сессия и замещение, затем KLUB-05.6d4c3c (CI и интеграция) OPEN. Рекомендуемый режим Sol Medium; High при неоднозначной семантике СМЕ и динамики. Полная сборка отложена пользователем; R5/master/WT32 не менять.


DOC-01b6g: интегральная последовательность РТ, разрешения, СМЕ/ACK, замещение, десять сценариев испытаний и SVG. SOURCE_REVIEWED; RT-SEQ/BI OPEN, сборка и динамика не выполнялись. Далее KLUB-05.6d4c3c: интеграция и проверка замещения, CI. R5/master/WT32 не менять.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I02 — isolated contact test / CI_PENDING

Added CTest compiling actual shield-228.cpp with explicit ElectricModule/Trigger dependency doubles. All eight combinations, hold/release, zero supply, restoration, invalid index and external mode guard. Not real SDK scheduler, not downstream horn/sand, not 157/158 independence. No production edits. Next verify CI and downstream audit. Progress 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## M01-I02 — isolated UNIT_PASS / downstream OPEN

CI 50640345813 SUCCESS on e3477f479ee87405b23161a1e3168f90e252b1a5; CTest 6/6 including actual shield228 source with dependency doubles. Static routing: 133/134/135 target Shield_228; 157/158 target Shield_225 independently. N014 from Shield_215. No active downstream horn/sand connection established in reviewed power, traction, pneumo and sound paths; horn publication commented. Real SDK scheduler and end-to-end effects OPEN, not new physics. Next M01-I03: inventory common slots and client compatibility before adding IDs; no silent schema changes. Progress 9/63.

<!-- Источник: NEXT_TASK.md -->
## M01-I02 downstream audit — partial
Verified shield228 actual preStep N014 × button -> N178 whistle, E57 horn, E36 sand; stepControls routes three native buttons, power-control circuit feeds N014 from shield215 and disables legacy. No consumers found in inspected step-power-control-circuit, step-pneumo-supply, step-sme, step-aux-machines, step-safety-devices, step-brakes-equipment, step-traction, signals/output or vl80s.h (EPK whistle is unrelated). Directory listing via fetch_file failed; exhaustive branch inventory not yet obtained. Do not infer absence across repository or invent pneumatic/sound consumers. Next obtain branch file inventory via CI scan of source/config, compare R5 and EP1M; preserve existing physical logic. I02 remains partial.

<!-- Источник: NEXT_TASK.md -->
## I02 — downstream inventory CI_PENDING
26dd20f extends existing inventory workflow to scan source/config/resource names for shield228 N178/E57/E36 and horn/whistle/sand aliases. Read-only scan; no production changes. Next inspect workflow log, compare exact R5 and EP1M sources. No claim of exhaustive results before CI.

<!-- Источник: NEXT_TASK.md -->
## I02 — inventory verified / inherited shield225 defect corrected
26dd20f inventory run 50812857240 and baseline 50812857071 SUCCESS. Sound publication in vl80s-sounds.cpp lines 23/24/81 references horn and sand_system (201/202/241); actual actuator command path still OPEN. Shield225 lines 51–55 drive N178 and E57 from TUMBLER_SVISTOK in both current branch and archive/vl80s-r3-r5. Corrected E57 to TUMBLER_TIFON in c937c23, static regression added, CI_PENDING. This is an inherited VL80S source defect, not an upstream RRS API defect. No changes to R5. Next verify CI, locate actual horn/sand actuator declarations and step path, compare EP1M. Full runtime NOT_RUN.

<!-- Источник: NEXT_TASK.md -->
## I02 — inherited shield225 fix CI VERIFIED; actuator integration gap
EA76808 baseline 50813661917 and control access 50813661977 SUCCESS. Direct read vl80s-sounds.cpp confirms 201/202/241 assignments are block-commented; inventory is lexical and includes comments. vl80s.h lacks horn/sand_system declarations. EP1M devel-for-1.10.0 ep1m.h:324/327 declares TrainHorn per cab and shared SandingSystem; step-controls.cpp:189–194 ORs driver/assistant commands separately, 259–261 ORs sand buttons; step-pneumo-supply.cpp:29–30 includes their FL flow. VL80S is section-based; do not copy two-cab topology or bypass N014. Class initialization/config, pressure/flow and adhesion interface must be verified before implementing. No runtime claim. Next locate EP1M init/step actuator code and pinned core APIs; treat missing physical subsystem as separate implementation package, not merely migration of existing input.

<!-- Источник: NEXT_TASK.md -->
## I02 — TrainHorn integration IMPLEMENTED / CI_PENDING
Per-section TrainHorn (parent this), default train-horn config, lockManualControl(true) as EP1M. Independent N178/E57 from shields225/228 ORed, FL pressure and flow integrated in stepPneumoSupply, sound IDs 201/202 uncommented. SHA 4c522ed. No audio files supplied yet; user will source VL80T ZDS_New recordings. SandingSystem remains pending: pinned core sanding-system.cpp stepKeysControl unconditionally overwrites is_sand from keyboard, Device::step calls it before ODE; EP1M uses external setSandDeliveryOn but no lock in this API. Need verify and use explicit native adapter or upstream fix, not silently bypass physics. 241 remains commented. Full build/live NOT_RUN. Next verify CI and audio resource layout, integrate sand safely.

<!-- Источник: NEXT_TASK.md -->
## I02 — EP1M sanding port, IMPLEMENTED / CI_PENDING
149ec51: per-section SandingSystem, default config, provisional full bunker, E36 shield228/229 OR, FL pressure/flow, sound 241 restored. Thin subclass overrides only stepKeysControl to prevent pinned RRS keyboard overwrite; physical ODE unchanged. EP1M friction and payload integration not yet ported pending verification of VL80S psi lifecycle and payload configuration; no claim of adhesion support. Full build/live/audio NOT_RUN. Audio assets to be supplied later from ZDS_New. Next verify CI, add routing regression, integrate friction and mass safely.
