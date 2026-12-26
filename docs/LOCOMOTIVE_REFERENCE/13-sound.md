# Звуки ВЛ80С

[← Справочник](README.md) · [Адресная карта](cockpit-address-map.md) · [Аудит потребителей](../RRS_STD_04B_CONSUMERS_RU.md)

## Как звук проходит через модель

`VL80s::stepSoundSignalsOutput()` публикует данные устройств в `analogSignal[SignalID]`. Сопоставление номера с WAV, громкостью, циклом и координатой задаёт ресурсный XML. Номер сам по себе не подтверждает, что локомотив воспроизводит звук: должны совпасть активная запись C++, XML и установленный ресурс.

| Группа | Что подтверждает исходник на снимке |
|---|---|
| Управление и пневматика | Активны звуковые публикации КМ, УБТ, кранов №395/254; позиционные щелчки отделены от потоков. |
| Движение | Первый диапазон `1 < |V| ≤ 10` км/ч, далее ступени по 10 км/ч, после 110 км/ч отдельный выход. Первая ступень вызывает `createSoundSignal` со вторым аргументом `V/5` — это громкость (не pitch), согласно закреплённому sound-signal.h. |
| ЭПК, ГВ, трансформатор, ЭКГ | Активные публикации есть; старые закомментированные строки не считать рабочим кодом. Свисток ЭПК отделён от переключения ключа. |
| Вспомогательные машины | МВ1–МВ4, компрессор и фазорасщепитель получают состояние от своих устройств. МВ5/МВ6 принудительно публикуют ноль. |
| Токоприёмник, свисток и тифон | Передняя пара звуков токоприёмника опубликована, задняя — нули. Свисток/тифон 201/202 и пескоподача 241 теперь публикуются от TrainHorn/SandingSystem; правильная привязка и живое воспроизведение не подтверждены. |

Источники: [звуковой шаг](../../vl80s/src/vl80s-sounds.cpp), [вызов в жизненном цикле](../../vl80s/src/vl80s.cpp), [символы](../../vl80s/include/vl80s-signals.h). Статус: `SOURCE_REVIEWED` для источников сигналов, `NOT_RUN` для воспроизведения.

## Карта звуковых диапазонов после расширения до 2400

Снимок исходников [f7be5cc](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/f7be5ccb9e8118b2f348549730193599cb8951e9). Таблица группирует назначения, а не утверждает, что все звуки слышны. Имена отдельных выходов см. в [реестре публикаций](../RRS110_SOUND_PUBLICATIONS.csv) и [заголовке](../../vl80s/include/vl80s-signals.h).

| SignalID | Назначение | Источник доказательства |
|---|---|---|
| 1400–1457 / 1458–1495 | События органов щитков 225–229 / 38 событий автоматов щитков 215–216. | [9bdec93](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/9bdec9371c6fd30c2069ab6670ec71a155a372d9) / [05a93a0](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/05a93a0226560c669b99268720bb47eb040d57f8) |
| 1496–1503 / 1504–1511 | Изменение фактических состояний вспомогательных аппаратов / защёлок тяговых защит. | [721051f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/721051f3a650b4f5c727d1980798d2c6066868aa) / [0b6a9a0](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/0b6a9a082d0747d4ed5aa34485e309245aa41818) |
| 1512 / 1513–1580 | Штатный LOOP маслонасоса / 68 диапазонов ТЭД по подходу ЭП1м, адаптированному к четырём двигателям ВЛ80С. | [ddc71c8](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ddc71c86db84bb148477bfa226313d90ae06b8fd) / [309e6e6](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/309e6e6147cdcdc8724ad8af0af2d727f299c51e) |
| 1581–1637 | 57 штатных пневматических каналов: концевые краны, рукава, клапаны и три разобщительных крана. | [6d4ebe4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/6d4ebe49d409a4cb54d93c027dd0a2cfa05f5550), [b5eaf87](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b5eaf871250525547e067cfc2ff0bbc4f8ff3f34), тест [1983045](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/19830452619977f713f71eb2d2c967d18d3131ba) |
| 1638–1643 | Переходы местных защёлок РПТ1–4 и РТВ1–2. Не повторяют общий или удалённый сигнал защиты. | [50c51ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50c51ee46e09502ae5a4e9b78d818846f38fb4e0) |
| 1644–1645 | КЛУБ: **резерв, выходы принудительно нулевые**, не действующие звуки. | [77edf90](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43) |
| 1646–1657 / 1658–1661 | START/STOP МВ1–4, МК, ФР / свистка и тифона; ранее существовавшие LOOP сохранены. | [5f1f1a3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5f1f1a33b646899ac4cfed42d8ab435bf241fcb2) / [5b98238](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5b982380ce61c3449fe3f69a9b02ce80c31fc7e7) |
| 1662–1675 | Отдельный слой перестука колёс: один активный диапазон с гистерезисом; не имитация реальных стыков. | [927dd3e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/927dd3ead1693eb3a39ee256d5f400c0bddaf94a) |
| 1676–1677 | Маслонасос START/STOP по `isPowered()`, отдельно от скоростного LOOP 1512. | [f7be5cc](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/f7be5ccb9e8118b2f348549730193599cb8951e9); отдельная приёмка этого изменения не подтверждена |
| 1678–2399 | Хвостовой резерв на этом снимке. | [Заголовок сигналов](../../vl80s/include/vl80s-signals.h) |

Проверены четыре задания CI для снимка перестука [927dd3e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/927dd3ead1693eb3a39ee256d5f400c0bddaf94a): [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50878655598), [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50878655575), [SME](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50878655589), [inventory](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50878655631). Эти результаты не распространяются автоматически на более поздние события насоса.

[Вспомогательные машины](../sound-drafts/auxiliary-sounds.xml), [свисток/тифон](../sound-drafts/horn-sounds.xml) и [перестук](../sound-drafts/wheel-clatter-sounds.xml): 38 записей в трёх **черновых** XML, не активный банк. Позиции и громкость не откалиброваны. Подбор WAV не блокирует код; рабочий `SoundDir` и общий SoundManager не менять. Сборка полного SDK и прослушивание не подтверждены.

## Дополнение к карте: 1678–1700 и заморозка расширения

| SignalID | Назначение в исходниках |
|---|---|
| 1678–1680 | START/LOOP/STOP вспомогательного компрессора КБ‑1В ([3b3104b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/3b3104b0ff2365c4a1272e03724d1928e66d5f36)). |
| 1681–1686 | Трение тормозов, юз и боксование, по отдельному выходу на тележку ([06e0043](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/06e0043b93b11e90ea434c4c60cfb4b9887209ce), [74cbbf0](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/74cbbf059bdca88a95c1e327034aafe3977ba7e9), [025f80a](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/025f80af3e3d1e1cb8485cd0a9650958fd93255e)). |
| 1687–1694 | Сцепление, расцепление, растяжение и сжатие СА‑3 по концам секции ([4124fba](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/4124fba11a1d7dbfce9c2266b961ac1b8c581454)). |
| 1695–1700 | Контакторы 129/130/133, реле 247, привод ЭКГ и атмосферный выпуск РД ([32246ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/32246ee327bde0ed065e90ef28f29609fc8249c7), [ed75a44](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ed75a4483df34579658ede4f8545fb5c3d8c1f2b), [72730a7](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/72730a7f7f7aeace3f06f2044f551d5e3c867141)). В черновом XML эти шесть привязок отключены. |

Резерв после 1700 не заполнять без отдельного разрешения. `Enabled` в авторском XML обрабатывается [офлайн-фильтром](../../tools/generate_sound_xml.py), а не штатным SoundManager. Сырой черновик не развёртывать. [CI утилит](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50888575279) зелёный, но активный банк, RAM/CPU и прослушивание ещё не проверены. См. [протокол измерения](../SOUND_RESOURCE_TEST_RU.md).

## Что брать из ВЛ60 и ЭП1м

| Источник | Инвентаризация | Применение |
|---|---|---|
| [ВЛ60](../RRS_STD_04B_VL60_SOUND_BINDINGS.csv) | 223 записи / 222 уникальных ID | Временные общие ресурсы не менять. У ID 420 два пространственных источника пескоподачи. |
| [ЭП1м](../RRS_STD_04B_EP1M_SOUND_BINDINGS.csv) | 312 записей / 311 уникальных ID | Пример назначения, цикличности и раздельных низких/нормальных оборотов МВ1–МВ3; не готовая адресация ВЛ80С. |
| [Пересечения ЭП1м ↔ ВЛ80С](../RRS_STD_04B_EP1M_VL80S_SOUND_OVERLAPS.csv) | 222 совпадающих номера в снимке OUT | Если взять номер ЭП1м напрямую, 401 совпадёт со скоростью ВЛ80С, а 596 — с командой маслонасоса. Это риск при переносе, не доказательство текущей поломки. |

До миграции STD-05 сначала утвердить карту STD-04c: проверить текущие C++/XML, зарезервировать отдельные адреса, затем проверить WAV и воспроизведение штатным RRS. Громкость, pitch, цикличность и пространственные источники сохранять явно; общие файлы ВЛ60 и архив R5 не менять.

## План развития SOUND

[Подробная дорожная карта](../RRS110_SOUND_DEVELOPMENT_PLAN_RU.md): подтверждено, что оба vehicle XML выбирают `SoundDir=vl60`, локальный `data/sounds/vl80/sounds.xml` пуст. Звуки публикуются через native RRS, но текущие семантические пересечения с ВЛ60 требуют отдельной карты. Этапы: инвентаризация и STD-04c, вставка/извлечение ручек и ключа, все органы управления, фактические реле и контакторы, вспомогательные машины, гибрид ТЭД (ЭП1м + идеи TWS), РТ, разрешённые WAV, пространство, тесты. Профиль ещё не переключён, физика и адресная карта не изменены. Полная сборка/прослушивание NOT_RUN.


## Что публикуется сейчас

| SignalID | Источник события |
|---|---|
| 201/202/241 | Штатные TrainHorn (свисток/тифон) и SandingSystem. Публикация восстановлена, соответствие текущему ресурсу ВЛ60 проверяется отдельно. |
| 1380–1381 | Вставка/извлечение реверсивной рукоятки КМ-84. |
| 1382–1385 | Вставка/извлечение ручки УБТ и ключа ЭПК. |
| 1386–1392 | Изменение состояния ЛК51–54, контакторов 46/47 и реле К135; не звук по команде включения. |

Это реестр выходов C++, не список уже слышимых звуков. Раздел SOUND-01A.2 ниже описывает снимок **до** назначения 1380–1392. Для нового набора ещё нужны привязки WAV, проверка полного набора потребителей и прослушивание; звуковой движок в этих изменениях не менялся.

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


## SOUND-07D.4 — reserved KLUB audio channels

Static audit: EPK 297–299, 1384–1385 already published; upstream BP_DRAIN_FLOW_SOUND returns silence. KLUB ON_SOUND and BUTTON_SOUND exist; shadow calculation has no safety authority. Reserve 1644/1645 and publish explicit silence in all builds until authority and event lifecycle are validated. These are reserved silent slots, not active sound sources; 337 active discovered publications unchanged, tail reserve 1646–2399 (754). Upstream beep timer may continue after power loss; runtime unverified. Next SOUND-07D.5 static regression; full build/audio NOT_RUN.


## SOUND-07D — итог / следующий этап

Статус: STATIC_AUDIT_AND_CI_VERIFIED (резервирование, не активация КЛУБ). Технический коммит `77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43`: baseline 50851181162, control access 50851181091, legacy inventory 50851181137 — SUCCESS. ID 1644/1645 уникальны в vl80s-signals.h и безусловно обнуляются. 337 действующих публикаций, 2 зарезервированных, хвост 1646–2399 (754), массив 2400. ЭПК 297–299/1384–1385 сохранены. Полная сборка SDK, прослушивание и активация КЛУБ NOT_RUN; формальная приёмка не изменена (9/63). Далее SOUND-08A — сначала код. Переиспользовать существующий реестр SignalID: уточнить программный контракт событий и параметров, реализовать недостающую логику через штатный SoundManager и проверить адреса и поведение тестами. Для будущего банка фиксировать ожидаемые имена WAV, режим и позицию без поиска файлов; отсутствующие WAV не блокируют реализацию. Подбор WAV и сверка источников/лицензий отложены до комплектования банка владельцем. Рабочий SoundDir не переключать до готовности минимального банка. Работать в Instant небольшими пакетами. Архив R5 и ядро не менять.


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


## SOUND-OPT — индивидуальное отключение звуков в XML

Решение разработчика: один основной редактируемый XML звукового банка; каждый Sound можно исключить индивидуально до загрузки ресурсов. Приоритет — отсутствие загрузки WAV, создания буфера и источника для отключённой записи, а не нулевая громкость. Не вводить неподдерживаемый Enabled в штатный XML: сначала проверить pinned SoundManager; совместимый базовый способ — исключение/комментирование целого блока Sound, либо локальный генератор XML при необходимости. Сохранять SignalID и алгоритмы, не менять ядро RRS. Не расширять второстепенные звуки до аудита RAM/CPU. SOUND-08A.9g: завершить черновые привязки с индивидуальным отключением, не активировать неполный банк; проверить загрузчик и затем измерить ресурсы. Runtime memory verification OPEN.


## SOUND-08A.9g.1 — XML opt-out and final six draft bindings

Pinned SoundManager loadSounds does not read Enabled. It iterates Sound nodes, resolves Filename, uses loaded_sounds cache or loads resource. Never deploy authoring XML directly. New docs/sound-drafts/apparatus-extra-sounds.xml contains six IDs 1695–1700, Enabled=0 by default; all six excluded until local generator or upstream support exists. CSV updated, 1679 codec expression corrected. Proposal to upstream: optional Enabled integer 0/1 default 1, skip before resource lookup/allocation. No core edits. Next 9g.2 local offline generator and tests, then resource audit; no further secondary sounds. Full SDK/listening/RAM NOT_RUN. Tail 699.


## SOUND-08A.9g.2 — offline XML filter

IMPLEMENTED_TEST_PENDING: tools/generate_sound_xml.py source destination filters Enabled=0, strips Enabled=1, defaults absent to 1, rejects invalid/duplicate flags, atomically writes distinct output. Python 3.9+ standard library. Tests: python tests/test_sound_xml.py. No active bank change, no new IDs, no RRS core changes. Next run tests and resource audit. Do not deploy incomplete draft. Freeze remains active.

## История технических решений

- [Звуки: инвентаризация, адреса и штатные источники — этапы, результаты и прежние задачи](history/sound-inventory.md)
- [Звуки: управление и релейные аппараты — этапы, результаты и прежние задачи](history/sound-control.md)
- [Звуки: вспомогательные машины, ТЭД, пневматика и защиты — этапы, результаты и прежние задачи](history/sound-equipment.md)
- [Звуки: START/STOP, перестук, маслонасос и механика — этапы, результаты и прежние задачи](history/sound-events.md)
- [Звуки: электрические аппараты и пневматика SOUND-08A.9 — этапы, результаты и прежние задачи](history/sound-electrical.md)
- [Звуки: отключение, фильтр, ресурсы, тесты и заморозка — этапы, результаты и прежние задачи](history/sound-opt.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Источник четырёх WAV КЛУБ (исторический импорт)

[74d47f3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/74d47f3de04b142ea46216194be289d7b4a83d80): проверены Git blob SHA-1 и длина `epk.wav` (1 587 026 Б), `epk_vkl.wav` (13 154 Б), `klub_On.wav` (52 060 Б), `klub_buttons.wav` (7 976 Б) на SHA добавления, исходном ЭП1м cb0c151 и рабочем 64060ff. [Манифест](../../third_party/ep1m-klub/IMPORT.md) · [ресурсный импорт](10-klub.md). Все четыре совпадают, но находятся в донорском каталоге; SoundDir по-прежнему vl60, 1644/1645 остаются нулевым резервом. Не назначать donor SignalID или WAV в действующий банк автоматически. CI, установка, прослушивание и право использования отдельно.

## SOURCE_REVIEWED — девять щитков, 130 событий органов управления

На 64060ff проверены 130/130 уникальных Sound ID публикаций 223/224 и 215/216/225–229. 34 legacy (251–289 с пропусками), 96 через accessor (1400–1495), 65 XML-органов, один объявленный reserve6 щитка 223 отсутствует в XML. [Сверка writers, ID и различий header R5](history/recovery-r5-shield-headers.md#текущие-заголовкисигналы-на-64060ff-source_reviewed). Это события Trigger, не подтверждение акустической работы, наличия WAV или состояния аппарата под напряжением. SoundDir vl60 неизменён; freeze и runtime NOT_RUN.

[Происхождение legacy writers 223/224](history/pre-r5-aux-compressor.md#model-текущие-цепи-и-наследие): события ON/OFF и анимация перенесены в щитки в 291a06c; нулевые RADIO, сдвинутые имена MV и GV обусловлены старой картой ВЛ60К. Не расширение реальных МВ или новый sound ID. Не прослушивались.

[Историческое происхождение питания, тормозов и сигналов](history/pre-r5-brakes-control-origin.md) — 26 ранних фактических звуковых writers (не закомментированные строки), 12 старых скоростных полос сохраняют границы, не прослушивались.

[Начальная история и аудит покрытия 940 коммитов](history/pre-r5-root-and-coverage.md): исходный пустой data/sounds/vl80/sounds.xml по-прежнему тот же blob, но текущий SoundDir=vl60, не активный звук. WAV и реальное прослушивание OPEN.
