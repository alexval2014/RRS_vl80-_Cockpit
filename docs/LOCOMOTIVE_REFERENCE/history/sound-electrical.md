# Звуки: электрические аппараты и пневматика SOUND-08A.9 — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9a — аудит электрических аппаратов

STATIC_AUDITED: 35 existing publications across LK51–54 (4), excitation 46–47 (2), contactors 31–34 (4), K135 (1), brake switch (2), TRT153/155 (2), RMT (1), RP1–4 (4), BRD61/62 (2), RZ88 (1), RPT1–4 (4), RTV1/2 (2), VZ104 (3), KEP6 (3). Native Trigger/Relay/valve or actual-state mirrors. EKG one/auto, reversor, pantograph and GV also already published; no duplicate implementation. This is source coverage, not WAV/runtime acceptance. Next SOUND-08A.9b inspect remaining actual apparatus state fields and native API; compare EP1M/VL60 semantics before assigning IDs. Draft bindings 58 = 49 new IDs 1646–1694 + 9 existing (corrects earlier 47/11 count). Tail 1695–2399 (705). No code changes, core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9b — контакторы охлаждения

IMPLEMENTED_CI_PENDING: actual VL80TransformerCoolingControl getters 129/130/133/247 -> independent native Trigger mirrors 22–25, IDs 1695–1698. Existing 22 mirrors preserved, test arrays expanded to 26. No command-derived synthetic relay states, no motor audio replacement. Tail 1699–2399 (701). Next verify CI and audit EKG/reversor. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9c — привод ЭКГ

IMPLEMENTED_CI_PENDING: existing native ONE/AUTO events on completed mechanical commutation preserved. New ID 1699 LOOP uses local isDriveMoving(): dir != 0, timer started, no stuck fault. Discrete movement proxy, not measured RPM; no physics changes. Reversor KM handle and brake switch publications preserved; physical reversor audit remains open. Tail 1700–2399 (700). Next verify CI and pneumatic coverage. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9d — пневматические аппараты

IMPLEMENTED_CI_PENDING: 71 existing publications (7 cocks and 7 hoses x3, 2 electrovalves x3, 3 shutoffs x3, 395 x6, 254 x3, brake lock x5). Pinned PneumoRelay::preStep QFL=-Qfill, QPIPE=Qfill-Qatm; local relayExhaustGain recovers Qatm=-QFL-QPIPE, ID1700 LOOP, provisional reference .005 native flow units, deadband 1e-6. Tests fill, reverse transfer, zero, exhaust, saturation. AirDistributor exhaust not inferred until concrete module balance audited. Tail 1701–2399 (699). Next donor comparison and AD audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9e.1 — исправление контракта регрессии

Baseline 50883998216 on 72730a7 FAILED: test_rt_protection_sound_contract hardcoded 22 observers after 9b expanded to 26. Updated active tests/test_project_contracts.py to require 26 slots and verify all four cooling IDs, unique publications and actual getters, preserving old RT assertions. No production changes. EP1M donor relay.wav and revers*.wav, VL60 ekg-8g_rp.wav / ekg-8g_auto.wav are resource candidates only; no numeric ID copying. Next verify CI before 9e.2 semantic comparison / VR483 audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9e.2 — VR483 atmospheric exhaust audit

STATIC_AUDITED: pinned AirDist483 preStep computes local Q_kdr_atm, Q_kdr_atm_dop, Q_bc_atm. External AirDistributor API exposes only BP/BC/SR flows. Summing QBP+QBC+QSR+Q[RK]+Q[ZK]+Q[KDR] cancels internal transfers and equals negative total atmospheric exhaust; internal storage flows are private, so external balance alone is insufficient. No synthetic exhaust publication, no new ID. Upstream proposal (not defect): expose actual total atmospheric exhaust or native sound signal in AirDist483; author owns core. Baseline 50884266269 SUCCESS on 90cbbae; control 50884266378 pending at audit. Next 9f inspect physical reversor and remaining actual-state gaps; 9g XML/regression. Tail 1701–2399 (699), full SDK/listening NOT_RUN, acceptance 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9f — physical reversor boundary

STATIC_AUDITED: tractionDirection() maps traction_cmd_revers_pos directly to -1/0/+1; tractionFieldBeta() maps OP1/2/3 to field ratios. No independent physical reversor state in VL80s owner or active reversor model in tree. KM84 handle sounds are not physical power reversor events. Brake switch actual position mirrors slots 4/5 already exist. Do not synthesize physical reversor sound from command; future separate locomotive equipment modeling task (not upstream defect), including actual position, transition and interlocks, requires electrical design review. No new ID or production change. Baseline 50884266269 and control 50884266378 SUCCESS on 90cbbae. Next 9g consolidate six new IDs 1695–1700 XML and publication register, verify codec and CI. Tail 1701–2399 (699); full SDK/listening NOT_RUN, acceptance 9/63.
