# Звуки: вспомогательные машины, ТЭД, пневматика и защиты — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-05A — auxiliary machines

Previous baseline 50836710793 and inventory 50836710154 SUCCESS. EP1M uses MotorFan LOW_FREQ/HIGH_FREQ, VL80S uses ACMotorFan single sound channel; pinned ACMotorFan ignores idx, supports RegulateSoundByOnOff/Pitch. Do not copy dual-speed channels blindly. Existing VL80OilPump getSoundSignal published at1512 in ddc71c86db84bb148477bfa226313d90ae06b8fd, no physics change. 206 discovered source assignments, reserve1513–2399. New CI/full compile/WAV pending. Next audit actual fan config and auxiliary compressor, oil pump pitch range and resource binding. Formal 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-05B — fan sound configuration audit

Previous baseline 50837044872 and inventory 50837045492 SUCCESS. Existing motor-fan-vl80s.xml and initAuxMachines already set RegulateSoundByOnOff=false and RegulateSoundByPitch=true. Pinned ACMotorFan sound state threshold 0.5*omega0, pitch omega/omega0. No physics or fan config change needed. Static regression test c7c66e171643604d68538fd94ad66a32d3d2f83d added for four fan publishers and oil pump. Auxiliary compressor KB-1V/P11M is physically modeled and stepped; exact native Compressor sound API not located at attempted pinned path, nominal sound reference speed not established, deferred rather than inventing. 206 sources unchanged, formal9/63. Next SOUND-06A or resolve auxiliary compressor SDK source. New test CI pending.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-06A — штатные скоростные диапазоны ТЭД

Предыдущий CI: baseline 50837570733, control 50837570774 SUCCESS. Перенесены 68 публикаций ЭП1м (донор 471ff31e), ID1513–1580, условие любого из четырех traction_motor с abs(getAncorCurrent()) >=100 A, скорость abs(velocity)*Physics::kmh. Первый диапазон (0.5;6], далее шаг 2 км/ч до138, последний >138. Сохранены формулы первого диапазона до акустической калибровки. Код 309e6e6, совместимость getter 438981b, статический тест c88d039. 274 обнаруженных публикации, резерв1581–2399. Новые WAV, полная сборка, воспроизведение, проверка РТ и новый CI пока не подтверждены. CROSSFADE отложен. Формальная приемка 9/63. Далее проверка CI и SOUND-07.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07A — пневматические аппараты

CI предыдущего SOUND-06A: baseline 50838521134, control 50838521224 SUCCESS. По штатным интерфейсам RRS (8940878) добавлено 48 публикаций: семь концевых кранов (открытие, закрытие, выпуск из рукава), семь рукавов (соединение, разъединение, выпуск из магистрали), два вентиля ВЗ104/КЭП6 (открытие, закрытие, выпуск). ID1581–1628, код 6d4ebe49d409a4cb54d93c027dd0a2cfa05f5550. CHANGE_SOUND не дублируется с OPEN/CLOSE. 322 обнаруженные публикации, резерв1629–2399. Новый CI, полная сборка, WAV и акустика не проверены. Далее SOUND-07B: РТ и остальные приборы, статический тест пневматики. Формальная приемка 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07B — разобщительные краны

Предыдущий CI baseline 50839862961, inventory 50839863026 SUCCESS. Добавлены девять штатных публикаций PneumoShutoffValve для shutoff_pant, shutoff_ad_bp, shutoff_ad_il, ID1629–1637, код b5eaf871250525547e067cfc2ff0bbc4f8ff3f34. Статический тест всех 57 новых пневматических каналов 8f2720adcaae2d1a1c4cf8d8300ff949f078ab18. 331 обнаруженная публикация, резерв1638–2399. Воздухораспределитель: точный SDK заголовок пока не найден; РТ: отдельный алгоритм не добавлен, существующие контакторы и вентиляторы уже озвучены, требуется аудит генераторного тока. Новый CI и полная сборка не подтверждены. Далее SOUND-07C, РТ. Формальная приемка 9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07B — разобщительные краны и проверка РТ

Предыдущий CI 50839862961/50839863026 SUCCESS. В рабочей ветке обнаружены уже добавленные девять штатных публикаций PneumoShutoffValve 1629–1637; повторно не записывались. Добавлен статический тест всех 57 пневматических каналов 19830452619977f713f71eb2d2c967d18d3131ba. В stepRheostaticBrake фактический ток якоря traction_motor используется для brake_resistor[i]->setCurrent(std::abs(...)); существующий SOUND-06A уже использует абсолютный ток этих же двигателей, поэтому отдельный дублирующий канал ТЭД не нужен. Акустическое отличие РТ, охлаждение резисторов и воздухораспределитель остаются OPEN. 331 обнаруженная публикация, резерв1638–2399. Новый CI и полная сборка не подтверждены. Формальная приемка9/63.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07C — защиты реостатного тормоза (2026-12-21)

База `cbce7ee8b8de9518f7b925ff5dd68925a5179fd1`. SOUND-07B: тестовый коммит 19830452619977f713f71eb2d2c967d18d3131ba, [baseline 50841561480](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561480) и [control access 50841561541](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561541) SUCCESS.

Добавлены шесть локальных звуковых зеркал фактических защёлок защиты РТ: РПТ1–4 (1638–1641), РТВ1 (1642), РТВ2 (1643), без записи в физику, команды и СМЕ. Это события изменения модельных флагов, а не отдельно испытанная механика реле. Суммарный rt_protection_trip и удалённая защита не озвучиваются повторно. 337 обнаруженных публикаций, резерв 1644–2399 (756 адресов); 2400 сигналов, 60 CAB1 + 20 COMMON и прежние ID сохранены. Общий helper `vl80-apparatus-sound.h` сбрасывает звуковой Trigger при повторной доступности: upstream setInitState не сбрасывает старый счетчик. Штатный SoundManager и физика не изменены.

Точный API ВР483 найден в RRS 8940878: simulator/device/include/airdistributor.h и simulator/vr483/{include/vr483.h,src/vr483.cpp}; специализированного звукового интерфейса нет. QBC = Q_kdr_bc + Q_sr_bc_fast + Q_sr_bc_slow − Q_bc_atm; нет публичного независимого расхода атмосферного выпуска. Не имитировать весь выпуск из QBC или QBP без отдельной проверки. БТР171 не имеет звукового API, отдельный звук резистора/охлаждения требует подтверждения реального источника. МК основной уже использует ACMotorCompressor::getSoundSignal, локальный вспомогательный Compressor KB-1V не имеет собственного звукового API. ТЭД, ЛК/46–47 и вентиляторы не дублировать.

Тесты: статический контракт ID/слотов; изолированный C++17 тест реального upstream Trigger на 22 зеркалах (инициализация, удержание, переходы, циклический счётчик, исчезновение и возврат, независимость) в control-access workflow. CI для [50c51ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50c51ee46e09502ae5a4e9b78d818846f38fb4e0): [baseline 50843605679](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605679), [inventory 50843605622](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605622), [SME 50843605670](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605670), [control access 50843605664](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605664) — SUCCESS. Job 156921925986: реальный upstream Trigger, 22 зеркала, startup/hold/counter/wrap/reconnect/independence PASS; 60 KM84, 166 SME, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions PASS. SOUND-07C ISOLATED_CI_VERIFIED. Изолированная проверка не заменяет полную сборку SDK и прослушивание.  полный SDK/build, WAV, акустика NOT_RUN; формальная приёмка 9/63. Далее: проверить CI; SOUND-07D — сверить оставшиеся штатные ЭПК/КЛУБ сигналы и реестр публикаций, затем SOUND-08A (карта WAV, без переключения SoundDir до минимального полного банка). Рекомендуемый Sol Medium; повышение только для отдельного исследования ядра/неоднозначной акустики.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07D.4 — reserved KLUB audio channels

Static audit: EPK 297–299, 1384–1385 already published; upstream BP_DRAIN_FLOW_SOUND returns silence. KLUB ON_SOUND and BUTTON_SOUND exist; shadow calculation has no safety authority. Reserve 1644/1645 and publish explicit silence in all builds until authority and event lifecycle are validated. These are reserved silent slots, not active sound sources; 337 active discovered publications unchanged, tail reserve 1646–2399 (754). Upstream beep timer may continue after power loss; runtime unverified. Next SOUND-07D.5 static regression; full build/audio NOT_RUN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-07D — итог / следующий этап

Статус: STATIC_AUDIT_AND_CI_VERIFIED (резервирование, не активация КЛУБ). Технический коммит `77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43`: baseline 50851181162, control access 50851181091, legacy inventory 50851181137 — SUCCESS. ID 1644/1645 уникальны в vl80s-signals.h и безусловно обнуляются. 337 действующих публикаций, 2 зарезервированных, хвост 1646–2399 (754), массив 2400. ЭПК 297–299/1384–1385 сохранены. Полная сборка SDK, прослушивание и активация КЛУБ NOT_RUN; формальная приёмка не изменена (9/63). Далее SOUND-08A — сначала код. Переиспользовать существующий реестр SignalID: уточнить программный контракт событий и параметров, реализовать недостающую логику через штатный SoundManager и проверить адреса и поведение тестами. Для будущего банка фиксировать ожидаемые имена WAV, режим и позицию без поиска файлов; отсутствующие WAV не блокируют реализацию. Подбор WAV и сверка источников/лицензий отложены до комплектования банка владельцем. Рабочий SoundDir не переключать до готовности минимального банка. Работать в Instant небольшими пакетами. Архив R5 и ядро не менять.
