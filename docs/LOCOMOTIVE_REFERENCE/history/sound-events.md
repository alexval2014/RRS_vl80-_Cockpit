# Звуки: START/STOP, перестук, маслонасос и механика — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.4a — локальный детектор START/STOP

IMPLEMENTED_CI_PENDING: AuxiliaryPowerSound в vl80-apparatus-sound.h хранит два независимых native sound_state_t счётчика; первый sample без события, фронты питания, удержание, wrap и повторная доступность. Trigger::ON_SOUND/OFF_SOUND являются уровнем, не отдельными счётчиками, поэтому для раздельных событий используется штатный sound_state_t::play(). Расширен существующий CI-тест apparatus_sound_behavior.cpp для шести машин. Публикация SignalID ещё не подключена, LOOP не изменён. Далее проверить CI и интегрировать в VL80s. Полная сборка/звук NOT_RUN; приёмка 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.4b — интеграция START/STOP в ВЛ80С

IMPLEMENTED_CI_PENDING: шесть независимых детекторов на секцию; 1646–1657 (МВ1–4, МК, ФР, пары START/STOP), питание из isPowered(), существующие LOOP 244–249 без изменений. Массив 2400, хвост 1658–2399 (742). XML/WAV ещё не подключены. Предыдущий 08A.4a: baseline 50872150478 и legacy 50872150603 SUCCESS, control access 50872150437 на момент проверки IN_PROGRESS. Далее CI и проверка XML/публикаций. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро и R5 не изменены.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.4c — CI и проект XML вспомогательных машин

Коммит 5f1f1a33b646899ac4cfed42d8ab435bf241fcb2: baseline 50872337493, control access 50872337593, legacy 50872337558, SME 50872337552 SUCCESS. Изолированные проверки подтверждены, полная сборка/прослушивание NOT_RUN. Создан docs/sound-drafts/auxiliary-sounds.xml (18 привязок, 12 событий + 6 LOOP), не активный банк. Имена MV/MK по TWS, FR-start/loop/stop предложены (FR-pusk/stop из TWS требуют согласования); координаты 0 0 0 и gain 1 временные, не физическая калибровка. SoundDir и активный sounds.xml не изменены. Карта дополнена 12 публикациями. Далее SOUND-08A.5a — проверить звуковые переходы свистка/тифона штатного TrainHorn и реализовать локальные события при необходимости. Приёмка 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.5a — свисток и тифон START/STOP

IMPLEMENTED_CI_PENDING: TrainHorn штатно публикует уровень команды и volume=clamp(pFL/p_nom,0,1), два LOOP 201/202 сохранены. Добавлены локальные независимые события 1658–1661, фронты native state при положительной громкости, громкость события фиксируется при переходе. При нулевом давлении STOP может быть неслышимым; акустическая настройка OPEN. Тест расширен на громкость события. Хвост 1662–2399 (738). XML не активирован. Далее CI и черновые привязки. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро не изменено.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.5b — черновой XML свистка и тифона

Создан docs/sound-drafts/horn-sounds.xml: 6 уникальных привязок, 201/202 LOOP и 1658–1661 START/STOP. Имена по TWS, координаты и gain предварительные. Активный SoundDir не изменён. Карта публикаций дополнена четырьмя событиями. CI 5b98238: SME 50878135809 и legacy 50878135813 SUCCESS; control access 50878135911 и baseline 50878135953 IN_PROGRESS на момент проверки. Далее SOUND-08A.6a — отдельный слой перестука колёс; существующий шум движения и ТЭД не дублировать. Полная сборка/прослушивание NOT_RUN; приёмка 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.6a — независимый перестук колёс

IMPLEMENTED_CI_PENDING: WheelClatterBand, 14 ID 1662–1675, абсолютная скорость, один активный диапазон, старт 5 км/ч, выключение ниже 4.5, гистерезис ±0.5 на границах, последний диапазон насыщается выше 140, нечисловая скорость выключает слой. Тесты границ, обратного движения, остановки, всех диапазонов. Штатные ТЭД и шум движения сохранены. Параметры предварительные; не моделирует реальные стыки пути. Horn 5b98238: все четыре CI SUCCESS. Хвост 1676–2399 (724). Далее CI и XML перестука. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.6b — XML перестука и актуализация плана

DRAFT: docs/sound-drafts/wheel-clatter-sounds.xml, 14 уникальных LOOP 1662–1675; Perestuk/5-10.wav ... 130-140.wav. Координаты и gain предварительные. Активный банк не изменён. Всего 38 черновых привязок (18 auxiliary + 6 horn + 14 clatter). Реестр дополнен 14 индексными публикациями. 927dd3e: SME 50878655589 и legacy 50878655631 SUCCESS; baseline 50878655598 и control access 50878655575 IN_PROGRESS при проверке. SOUND-08A.4b и 08A.5a четыре CI SUCCESS каждый; полный SDK и прослушивание NOT_RUN. Хвост 1676–2399 (724), приёмка 9/63. Далее SOUND-08A.7a — аудит оставшихся пневматических и электрических звуков, без дублирования существующих writers; приоритет коду, ядро/R5 не менять.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.7a — аудит аппаратов и масляный насос

927dd3e: baseline 50878655598, control 50878655575, SME 50878655589, legacy 50878655631 SUCCESS. Краны 395 (6), 254 (3), блокировка (5), токоприёмник и ГВ уже публикуют native sounds; не дублировать. VL80OilPump: публичный isPowered, native LOOP по omega > 0.20 omega_nom, pitch по speed_ratio. Добавлены START/STOP 1676/1677 через проверенный локальный детектор, LOOP сохранён. IMPLEMENTED_CI_PENDING. Хвост 1678–2399 (722). Вспомогательный компрессор: обнаружены aux_compr и aux_compr_motor, но точный upstream compressor.h по первому пути не найден (404); далее уточнить API и фактическую скорость/питание, не использовать тумблер как звук мотора. Полный SDK/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.7b — КБ-1В / П11М

IMPLEMENTED_CI_PENDING: local compressor.h getOmega() returns input shaft speed getY(0)*ip; P11M Unom=50 V, KB-1V ip=6.2. Mirror actual U_aux_compr before motor input, no physics writes. START/LOOP/STOP 1678–1680. Acoustic provisional thresholds U>1 V, omega>5 rad/s, reference 100 rad/s, pitch 0.5–1.5; not claimed nominal RPM. Invalid values silence/reset. Existing tumbler sounds preserved. Tail 1681–2399 (719). Next verify CI and XML/register oil pump + KB-1V; full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.7c — XML масляного насоса и КБ-1В

DRAFT: docs/sound-drafts/oil-pump-aux-compressor-sounds.xml, 6 unique bindings 1512,1676–1680. 44 draft bindings total; 33 new IDs and 11 legacy IDs. Register appended 5 publications. Oil pump f7be5cc all four CI SUCCESS (SME 50879131102, legacy 50879125758, baseline 50879125760, control 50879125852). KB-1V 3b3104b legacy 50879923345 SUCCESS; SME 50879923398, baseline 50879923391, control 50879923412 IN_PROGRESS at check. Active SoundDir unchanged; provisional gain/position/filenames. Tail 1681–2399 (719). Next SOUND-08A.8a audit actual wheel slip/brake friction and coupling state APIs; no synthetic events from command alone. Full SDK/listening NOT_RUN; acceptance 9/63. Core/R5 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8a — трение тормозных колодок

IMPLEMENTED_CI_PENDING: native BrakeMech getBrakeTorque(0/1), wheel_omega[0..3], independent bogie LOOP 1681/1682. Acoustic proxy sum abs(M*omega), mute <=100 W, gain sqrt(P/100000) clamped to 1, fixed pitch. Provisional calibration, not measured acoustics. No physics feedback, pure RT without shoe torque silent, stationary wheels silent. Tests zero torque/speed, reverse, saturation. Tail 1683–2399 (717). Next verify native codec parameter order, CI and XML; then wheel slip audit. Full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8b.1 — исправление native codec

Pinned RRS common-headers/sound-signal.h: createSoundSignal(char state,float volume,float pitch=1). Исправлены локальные ошибки порядка аргументов: brake friction gain -> volume, pitch=1; KB-1V volume=0.999, ratio -> pitch. Добавлены native codec roundtrip assertions. CI_PENDING; полный SDK/listening NOT_RUN. Vehicle API предоставляет velocity, wheel_omega, rk, Q_a/Q_r; для юза требуется сверить знаки и фактическую формулу slip в ядре read-only, не считать нормальное упругое проскальзывание юзом. Новых ID нет, хвост 1683–2399 (717). Далее SOUND-08A.8b.2 audit wheel-rail slip convention. Core/R5 unchanged; acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8b.2 — звук юза

IMPLEMENTED_CI_PENDING. Pinned Vehicle:: integration slip=w*rk[i]-v, friction reduced psi/(1+tanh(abs_slip)). Local wheelSlideGain uses signed speed deficit in direction of travel, min body speed 0.5 m/s, acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((deficit-deadband)/3,0,1). Provisional acoustic calibration, not adhesion physics. Max of two axles per bogie; IDs 1683/1684, codec state/volume/pitch. Tests rolling, small slip, overspeed, locked wheel both directions, standstill, partial slide, invalid radius. Tail 1685–2399 (715). Next CI and traction slip audio. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8c — звук боксования

IMPLEMENTED_CI_PENDING: wheelSpinGain uses actual Q_a[axle+1] from traction motor torque, requires torque and omega same sign, signed excess omega*r-v in rotation direction, supports standstill spin. Same provisional acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((excess-deadband)/3,0,1). Independent bogie max, IDs 1685/1686. Tests rolling, small slip, both directions, standstill, zero/opposing torque, slide. Opposite-direction wheel rotation may overlap slide audio; runtime calibration OPEN. Previous 74cbbf0 baseline and legacy SUCCESS, control pending at check. Tail 1687–2399 (713). Next coupling native API audit, CI and XML/register. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8d — СА-3

IMPLEMENTED_CI_PENDING: pinned Coupling isCoupled/getCurrentForce/getCurrentShift; JointCouplingSA3 signed shift positive tension, negative compression. Local CouplingSound per end, events connect/disconnect/tension/compression IDs 1687–1694. Initial sync silent, force entry >10 kN, release <5 kN, gain abs(force)/100 kN capped .999; provisional acoustic calibration. Suppress load event on connection transition; uncoupled compression possible. Both vehicles may publish same joint event; spatial duplicate mitigation OPEN, no core changes. Tests initial sync, sustained load, reversal, coupling, loss availability. Tail 1695–2399 (705). Next CI, XML/register, mechanical regression. Full SDK/listening NOT_RUN, acceptance 9/63, R5 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8e — механические XML-привязки

STATIC_DRAFT_VERIFIED: 14 unique header IDs 1681–1694, 6 LOOP + 8 event bindings; all five draft XML files contain 58 distinct IDs (47 new, 11 existing). Register +14. CI 4124fba SME 50882661431 and legacy 50882661408 SUCCESS; baseline 50882661421 and control 50882661394 IN_PROGRESS at check. Active bank unchanged. Next SOUND-08A.8e.2 verify completed CI, inspect actual wheel/radius indexing and codec saturation, resolve failures before further features. Full SDK/listening NOT_RUN; provisional positions/gain, duplicate joint events OPEN. Tail 1695–2399 (705), acceptance 9/63. Core/R5 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.8e.2 — изолированная регрессия механических звуков

ISOLATED_CI_VERIFIED: technical 4124fba all four SUCCESS: SME 50882661431, legacy 50882661408, control 50882661394, baseline 50882661421. Static indexing verified against vl80s-step-brakes-equipment.cpp (FWD wheel_omega[0,1], BWD [2,3], Q_r[1..4]), vl80s-step-traction.cpp Q_a[i+1], pinned Vehicle:: wheel loop rk[i] and incremented Qa/Qr iterators. Native sound-signal.h clamps volume to 0.999 and pitch 0.49..2.0; gain=1 safe. 58 draft IDs unique, 705 tail reserve. Full locomotive SDK build/listening NOT_RUN; opposite rotation overlap, duplicated joint events and acoustic calibration OPEN. Next SOUND-08A.9a audit existing electrical apparatus and pneumatic sound coverage against EP1M/VL60, prioritize missing actual-state publications; no core or R5 changes. Acceptance 9/63.
