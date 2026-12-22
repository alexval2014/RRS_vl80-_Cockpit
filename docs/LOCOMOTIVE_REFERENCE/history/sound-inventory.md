# Звуки: инвентаризация, адреса и штатные источники — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND — дорожная карта (2026-12-21)

[План звуковой системы](../../../docs/RRS110_SOUND_DEVELOPMENT_PLAN_RU.md): SOUND-01A/STD-04c NEXT, 01B–10 OPEN. Сохранять 615, 60 CAB1 + 20 COMMON, существующие OUT и физику. На базе `6a598455494845937610c97415e2c86c2640f6c1` оба vehicle XML используют vl60; собственный sounds.xml пуст. Проверены порядок volume/pitch и счётчики RRS, архитектура событий ЭП1м и идеи TWS. Предложение по отдельной области звуков >=1400 не утверждено до аудита и проверки beta. I02 сохраняется отдельной задачей, базовый CI для 149ec51 SUCCESS (50814837989), inventory SUCCESS (50814841030); routing/build/live/audio не подтверждены. Никаких новых технических статусов приёмки. Сначала реестр и карта, затем нативные события, органы управления, реле/контакторы, вспомогательные машины, гибридный ТЭД, WAV/геометрия и живой тест.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-01A.1 — legacy sound inventory (2026-12-21)

[Реестр](../../../docs/RRS110_SOUND_LEGACY_REGISTER.csv), commit 0957dec50e6e23fda4822dcbf9064ae45ab29847: 92 declared sound IDs, 46 active writers, 4 forced zero, 42 without active writer; no duplicate IDs in this enum. Lexical extraction excludes comments. VL60 binding CSV: active 297–299 unbound; 201/202/203/205/221 semantic mismatches. Binding semantics and live audio not verified. Native SoundManager unchanged; prioritize existing EP1M algorithms, STANDARD TED first; extended smoothing/crossfade deferred to separate optional task. Next SOUND-01A.2 inventory future apparatus and allocate collision-free IDs after capacity audit. No production changes, no new formal acceptance.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-01A.2 — preliminary apparatus register

Candidate CSV: docs/RRS110_SOUND_CANDIDATES.csv (547f8451fcda68ebaeb85e440114627927fb275b). 119 rows: 42 control-state candidates, 6 native contactors, 1 K135 relay, 30 other state candidates, 34 EKG contacts deferred to avoid duplicate audio, 6 handle/key events. These are candidates, not 119 verified independent functions; shield215/216/228/229 and non-OUT devices still require audit. Current declared vector capacity 1400, 974 distinct numeric IDs in two headers including count constants, 426 numerical holes within vector (count constant excluded from hole calculation); 301–399 explicitly reserved, 1380–1399 numerically vacant. Holes are not approved allocations. No new sound IDs assigned, no vector expansion. Next SOUND-01A.3: verify actual XML consumers and native handle/contactors APIs, propose small first allocation within existing capacity. Native engine only; no code or runtime tests in this package. Formal acceptance 9/63 unchanged.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.2 — карта публикаций

309 прямых именованных публикаций извлечены из текущего C++; динамические адреса отдельно. docs/RRS110_SOUND_PUBLICATIONS.csv содержит предлагаемые имена WAV, не подтверждённые ресурсы. ЭП1М (312 XML-привязок) — программный образец, TWS/ZDS — источники ресурсов; WAV подбирает пользователь. Далее SOUND-08A.3 — XML-контракт и штатные алгоритмы оборудования, без переключения SoundDir.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.3a — аудит штатных звуковых интерфейсов

Закреплённый RRS 894087875ce9277236f5fa391154b148a6758da1: ACMotorFan и ACMotorCompressor имеют один sound_state, состояние по питанию либо порогу 0.5 omega0, pitch=Y[0]/omega0; локальный VL80PhaseSplitter имеет порог 0.35 omega0 и pitch clamp 0..1.2. TrainHorn имеет штатные сигналы. SoundManager читает Filename, LocalPosition, PlayOnStart и применяет volume/pitch. Не изменять ядро. Следующий шаг SOUND-08A.3b: проверить публичные getters оборотов/питания и контракт событий, затем реализовать локальные START/STOP без дублирования LOOP. WAV не блокируют код. Статический аудит, сборка/акустика NOT_RUN; формальная приёмка 9/63 без изменений.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.3b — публичный контракт вспомогательных машин

STATIC_AUDITED: ACMotorFan/ACMotorCompressor публично предоставляют isPowered(), getSoundState(), getSoundSignal(); вентилятор также isReady(). Отдельного getOmega() в этих классах нет. VL80PhaseSplitter предоставляет isPowered(), isReady(), getOmega(), getSoundState(), getSoundSignal(). Для локальных START/STOP использовать фронты фактического isPowered(), а не команды щитков; первоначальное состояние синхронизировать без ложного события. Существующие LOOP 244–249 сохранить; 12 дополнительных каналов пока не выделены. Отключение питания не равно остановке ротора; STOP означает начало выбега. Далее SOUND-08A.4a — локальный детектор переходов и изолированные тесты, проверить штатное кодирование событий перед публикацией. Ядро RRS не менять. Сборка и прослушивание NOT_RUN; приёмка 9/63 без изменений.

<!-- Источник: CURRENT_CONTEXT.md -->
## DOC upkeep — audio signal map

Reviewed 114 individual diffs through `f7be5ccb9e8118b2f348549730193599cb8951e9`. See [thematic history](../../../docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) and [sound range map](../../../docs/LOCOMOTIVE_REFERENCE/13-sound.md). Distinguishes active publications, silent reserved KLUB slots, drafts and isolated CI from audible runtime. Current implementation pointer remains SOUND-08A.7a above; no change to production files or acceptance.
