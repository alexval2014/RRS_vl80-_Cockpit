# STD-03d1 — проверка публикаций приборов и органов управления

База документации 178554cc2afc92a746c052e8fdf6519d46c1e4c2. Источники: [legacy](../vl80s/src/vl80s-signals.cpp), [OUT](../vl80s/src/vl80s-output.cpp), [ЭП1м process signals, закреплённая ревизия](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-process-signals.cpp). Только статический аудит.

| ВЛ80С legacy | OUT | ЭП1м | Вывод |
|---|---|---|---|
| 21 | 411 | 15 | BP /1.0 в обеих анимациях; OUT raw |
| 22 | 412 | 14 | ER /1.0 в обеих; OUT raw |
| 23 | 410 | 16 | FL /1.6 в обеих; OUT raw, не объединять |
| 24 | 413 | 17 | BC передней тележки: ВЛ80С /1.0, ЭП1м /1.6; требуется адаптация шкалы |
| — | 414 | — | BC задней тележки сохранять отдельно |
| 98 KV2 | — | 19 | main_switch->getU_out()/30000 в обеих; не путать с напряжением на токоприёмнике |
| 99 KV1 | — | — | среднее напряжение двух ВУ /3000 |
| 96 AMP1 | — | 18 | ток ТЭД1 /1500; ЭП1м abs(), ВЛ80С без abs |
| 97 AMP2 | — | 18 | ток ТЭД4 /1500; не объединять с ТЭД1 |
| 42 | 532 | 200 | getKnifePos; кандидат совпадения |
| 40 | 490 | 201 | ВЛ80С getRelativeHeight, ЭП1м getHeight; проверить реализацию и единицы |
| 41 | — | 202 | ВЛ80С постоянный 0; не выдавать за измерение второго токоприёмника |
| 0 | 422 | 32 | legacy getMainHandlePos, OUT getMainPositionIndex, ЭП1м getHandlePosition; проверить шкалы |
| 30 | 421 | 31 | legacy/ЭП1м getReversHandlePos, OUT индекс |
| 20 | 429 | 26 | getHandlePosition, проверить диапазоны моделей |
| 29 | 430 | 27 | getHandlePosition, проверить диапазоны моделей |
| 7,8 | — | — | оба активных writer getShaftPos одного скоростемера; сохранить оба до аудита анимаций |
| 26 | — | — | getArrowPos, не физическая скорость |
| 50,51 | — | — | оба getStatePSS; не удалять потребителей |
| 300 | — | — | постоянный 0 |
| 44,45,46 | — | — | writer отсутствует в stepSignalsOutput; глобальное отсутствие не доказано |

Коррекция предыдущей карты: KV2=98 является кандидатом ЭП1м 19, KV1=99 не является этим сигналом. Legacy 193 отсутствует; прежний перенос не доказывает отсутствие внешних потребителей. КЛУБ ЭП1м публикует давления ТМ/УР непосредственно, без шкалы стрелок. Никаких окончательных ID. Следующий STD-03d2: безопасность, лампы, вспомогательные машины и звуковое кодирование; проверить остальные writers и потребителей. Сборка/runtime NOT_RUN.


## STD-03d2 — safety and lamps (STATIC PARTIAL)

Sources: [safety output](../vl80s/src/vl80s-safety-output.cpp), [legacy output](../vl80s/src/vl80s-signals.cpp), pinned EP1m process signals above. Active code only.

| Legacy VL80S | OUT | EP1m | Finding |
|---|---|---|---|
| 62,61,64,63,60 | 504..508 | KLUB 182 related only | same respective lamp getters in VL80S; KLUB getLampNum is not five lamp flags |
| 50,51 | 509 | — | same getStatePSS |
| — | 510,511 | 28,29 | same isKey/isKeyOn getters, EP1m per cab |
| — | 512..516 | — | preserve power, whistle flag, emergency contact and two flows independently |
| 4,5,6 | 517,518,519 | 101,103,102 | VL80S same rb_state/rbp_state/rbs_state; EP1m tumbler states per cab, input processing equivalence OPEN |
| 43 | — | 124 | VL80S getLampState vs EP1m SM_GV; polarity not proved |
| 48 FR | — | — | active phase_splitter->isReady, NOT old commented isNotReady |
| 57 TR | — | — | inverse transformer_cooling_interlock_ok |
| 53 RP | — | — | OR of four RP trips |
| 55 RZ_RKZ | — | — | isGroundTrip |
| 58,59 VU | — | — | BRD trips, NOT fan readiness from commented code |
| 56 TD | — | 136..141 related only | any LK open OR any RP trip; not individual EP1m fast-switch lamps |

EP1m KLUB 181 = isKeyOn(CAB1)+2*isKeyOn(CAB2); representable values 0,1,2,3; 3 is arithmetic possibility, not proven reachable. Do not equate to 511. KLUB 144/145 both Ucc>=49 in checked writer; 182=getLampNum, 183 constant 1. No claim of live integration. EP1m FAN_4_OFF and WHEELSLIP are constant zero in checked writer; FAN1..3_OFF from SM_V1..3, compressor OFF from SM_MK1/2. Actual lamp module polarity and EPK contact semantics still OPEN. EP1m low-frequency lamp uses msud output is_MV_low_freq; follow up in AUX-R01. Preserve all diagnostic channels; no final IDs. Next STD-03d3 auxiliary machines. Runtime NOT_RUN.


## STD-03d3 — auxiliary output (STATIC PARTIAL)

Sources: [aux writer](../vl80s/src/vl80s-aux-output.cpp), [switch writer](../vl80s/src/vl80s-output.cpp), [OUT header](../vl80-equipment/include/vl80-out-signals.h), pinned EP1m process signals above.

| VL80S OUT | EP1m CAB1 candidate | Finding |
|---|---|---|
| 452 | 43 | compressor tumbler, not motor powered |
| 453..455 | 44..46 | fan tumbler states; cab/section semantics and scale OPEN |
| 456 | — | MV4 tumbler |
| 451,480..483,486,565..567 | — | separate shield switches; preserve |
| 570,571 | 42 related only | valid-gated master/start commands; not tumbler aliases |
| 572,573 | — | normal mode requires no bypass and normal switch; bypass has priority |
| 574..578 | — | phase splitter power, readiness, omega, generated voltage, bus voltage |
| 580..595 | — | four channels per fan: command, powered, ready, getY(0) omega per header |
| 596..602 | — | oil pump command, powered, ready, omega, flow m3/h, low-temp bypass, interlock |
| 603..606 | — | compressor command, powered, getY(0) omega, pressure regulator demand |
| 607..610 | — | same readiness getters as 582,586,590,594 respectively; retain semantic aliases |
| 611,612 | — | transformer cooling interlock; aggregate readiness = (FR ready OR bypass) AND all four fans ready AND oil pump interlock |

EP1m publishes per-cab tumbler states and OFF lamps from signal module, not equivalent to actual power or readiness. Low-frequency flag from MSUD is distinct from shaft speed. Full AUX-R01 physics comparison deferred: verify motor-fan getY(0) units, state dynamics, EP1m frequency control, fan count and loop bounds (base=580+i*4; more than four would overlap oil pump). No assertion of overflow or physical defect. AUDIO-01 deferred. No final IDs, no code changes, runtime NOT_RUN. Next STD-03d4 sound encoding.


## STD-03d4 — sound encoding (STATIC PARTIAL)

Sources: [VL80S sounds](../vl80s/src/vl80s-sounds.cpp), [EP1m sounds](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-process-sounds.cpp), [RRS sound contract](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/common-headers/sound-signal.h).

sound_state_t encodes sign, floor(100*pitch), fractional volume clamped 0..0.999, positive retrigger offset 300*(state-1). play() cycles 1..3, off=0. Pitch clamped .49..2; .49 intended to stop playback. Decoder treats zero as state=1, pitch=0, volume=0; zero is not canonical negative off. Actual player behavior OPEN. Preserve packed float, never substitute boolean or raw omega. Two-argument createSoundSignal(bool, V/5) resolves to char state, volume, default pitch, not pitch control.

Active VL80S writers: reversor/controller, brake lock and cranes 208..219, rolling 221..232, forward pant sounds, speedometer, EPK, GV, transformer, EKG, fans 1..4, compressor, phase splitter. Horn, sand and traction motor legacy writers commented in this function; global writer search OPEN. Rear pant and fans 5/6 explicitly zero. EP1m cab sound offset +100, KLUB sounds use shared klub_BEL; brightness switcher writer lacks +d in loop (static observation, not confirmed defect). EP1m low/high fan channels 493..498, fan4 499, compressor 492; VL80S single channels 247,246,245,244,248. Reserve EP1m low/high pairs; no fabricated modes. Rolling bands identical through 110 km/h (including first >1..10); EP1m splits >110 into four, VL80S one. EP1m TED sounds additionally gated by any abs(anchor current)>=100 A; do not copy threshold into VL80S without physics review. Sound resource bindings and SDK player not checked. AUX-R01/AUDIO-01 deferred. No final IDs, no code changes. Next STD-03d5 reconcile CSV and evidence; runtime NOT_RUN.
