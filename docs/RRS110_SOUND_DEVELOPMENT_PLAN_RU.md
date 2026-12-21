# SOUND — развитие звуковой системы ВЛ80С (RRS 1.10.0)

Дата: 2026-12-21. База: `6a598455494845937610c97415e2c86c2640f6c1`. Ветка: `RRS_vl80_Cockpit`.
Статус: PLAN / SOURCE_REVIEWED (частично); реализация новых пакетов, WAV, полная сборка и прослушивание ещё не приняты.

## 1. Цель и границы

Нативная архитектура RRS, собственное звучание ВЛ80С, два секционных источника в двухсекционном составе, одинаковая реакция на мышь, клавиатуру и TCP-пульт. Звуки отражают работу фактических устройств, а не попытки передать команду. Не влияют на физику, электрические цепи, пневматику, торможение, СМЕ, АЛСН/КЛУБ и приоритет управления. Не менять схему 615, 60 CAB1 + 20 COMMON (текущая база), существующие legacy/OUT ID, семантику 166/167, архив R5, master, WT32-ETH01, исходные ресурсы ВЛ60/ЭП1м и ядро RRS. Новые физические аппараты и завершение пескоподачи — отдельный технический пакет I02, не маскировать звуками. Не воспроизводить несуществующее оборудование.

Источники по приоритету:
- [RRS, закреплённый SDK](https://github.com/maisvendoo/RRS/tree/894087875ce9277236f5fa391154b148a6758da1): контракт сериализации, sound_state_t, Trigger, SoundManager/OpenAL, координаты. Фактический SDK/DLL из beta ещё сверить.
- [ЭП1м, пример звуков](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-process-sounds.cpp) и [XML](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/data/sounds/ep1m/sounds.xml): события устройств, ручки, ключ, тумблеры, реле, диапазоны ТЭД. Не переносить двухкабинную адресацию и звуковую геометрию.
- [ВЛ60К современной ревизии](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60k/src/vl60k-process-sounds.cpp): конструктивные аналоги; R5 — индивидуальная физика ВЛ80С.
- [TWS 2.9, UnitMain.pas](https://github.com/DimaGov/TWS/blob/dev-beta-2-9/src/main/UnitMain.pas#L1024-L1155), проверенный blob `1b27a75f862500bab3f9897a90dd96a0e7f6a982): диапазоны по скорости, токовая модуляция, переход между дорожками и вариант динамического pitch. Использовать идеи и собственный C++/RRS алгоритм, не переносить BASS/Pascal или чужие записи. При прямом заимствовании кода отдельно проверить лицензию и указать авторство. WAV — собственные записи или ресурсы с подтверждённым правом использования; ZDS_New — кандидат, не подтверждение прав на каждый файл.

## 2. Фактическое состояние и риски

| Узел | Проверено на базе | Следствие |
|---|---|---|
| Публикация | vl80s/src/vl80s-sounds.cpp, вызов stepSoundSignalsOutput в vl80s.cpp | Сохранить реальный шаг, проверить момент обновления относительно всех аппаратов и process/viewer |
| Ресурсы | оба vehicle XML имеют SoundDir=vl60; data/sounds/vl80/sounds.xml пуст | Сейчас используется общий набор ВЛ60; не утверждать, что ВЛ80С без звука. Нужен собственный согласованный пакет; не переключать до готовности |
| Адреса | legacy до 300, OUT 400–1399, размер 1400 | Сохранить существующие ID; число пересечений ЭП1м/OUT — 222 по STD-04b, прямой перенос номеров опасен |
| Реальные активные writer | КМ84, УБТ, 395/254, движение, один ТП секции, ЭПК, ГВ, трансформатор, ЭКГ, МВ1–4, МК, ФР, свисток/тифон 201/202, песок 241 | Публикация не равна правильному WAV или слышимости. Старый закомментированный код не считать работающим |
| Отсутствующие или не подтверждённые | отдельные вставка/извлечение трёх ручек/ключей, массовая озвучка органов управления, реле и контакторов; шесть старых строк ТЭД закомментированы | Новые источники по фактическим четырём ТЭД секции; МВ5/6 не добавлять |
| I02 | TrainHorn/SandingSystem интегрированы, актуальные базовая регрессия и inventory для 149ec51 SUCCESS; отдельная проверка маршрутизации, полный SDK/живое испытание, бункер и сцепление OPEN | Звуковая задача не закрывает I02 |

См. [STD-04a](RRS_STD_04A_SDK_CAPACITY_RU.md), [STD-04b](RRS_STD_04B_CONSUMERS_RU.md), [реестр ВЛ60](RRS_STD_04B_VL60_SOUND_BINDINGS.csv), [реестр ЭП1м](RRS_STD_04B_EP1M_SOUND_BINDINGS.csv). Не повторять подтверждённые исследования.

## 3. Архитектура и норматив звукового интерфейса

```mermaid
flowchart LR
 A[Мышь / клавиатура / TCP] --> B[Штатное управление RRS]
 B --> C[Фактическое состояние аппаратов ВЛ80С]
 C --> D[События и расчет громкости/pitch]
 D --> E[Выделенные analogSignal SignalID]
 E --> F[Штатный viewer / SoundManager RRS]
 G[VL80 sounds.xml + WAV] --> F
 F --> H[OpenAL / пространственный звук]
```

- По первоисточнику [sound-signal.h](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/common-headers/sound-signal.h) порядок `createSoundSignal(state, volume, pitch)`: volume 0…0.999, pitch 0.5…2.0 (меньше 0.5 кодируется остановом), pitch дискретен 1%, знак — выключение, прибавка 300 за повтор. Не передавать простой bool/амперы/скорость напрямую в звуковое поле. Прослеживать конечность и физический смысл до упаковки; отсутствующие данные — диагностика, а не подставная физика.
- [SoundManager](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/sound-manager/src/sound-manager.cpp) непосредственно устанавливает gain/pitch, запускает при изменении счётчика, останавливает при нулевой громкости, выключении или pitch ниже 0.5. Сам не делает плавный переход диапазонов. Однократное событие не гасить на следующем шаге, если это обрежет WAV; проверить native Trigger counters и реальную дискретность обмена. Счётчик 1→2→3→1; возможна потеря серии быстрых событий между пакетами. Не обещать гарантированную доставку каждого щелчка без теста.
- Loop=0 для механических событий, Loop=1 для непрерывного процесса; PlayOnStart=0 для событий, стартовые состояния/счетчики синхронизировать с оборудованием без ложного щелчка. Проверить, не запускает ли initial OFF_SOUND ложный звук при первом кадре. Если штатного метода недостаточно, тонкий адаптер только звука на наблюдаемое изменение, без обратной записи в устройство.
- Набор registry: стабильный SoundKey, отдельный SignalID, класс события/цикла, источник/method, условия, секция/место, WAV+происхождение, Loop, gain/pitch, состояние реализации/теста/документации/приёмки; один writer на ID, допустимые несколько spatial consumer записей явно отмечать. Приоритет — реальные getSoundSignal, затем адаптер фактического состояния для bool/enum устройств. Не выводить звук из одной лишь команды/напряжения катушки, если положение контактов известно.
- Предложение для STD-04c: сохранять 0…1399; оценить адресное расширение под новые звуки после полного реестра. Кандидат — отдельная область начиная с 1400, верхняя граница после расчёта числа источников, допустимый ранее исследованный вариант 2400, **не утверждённый контракт**. Не занимать 301…399 до аудита резерва, не переиспользовать 251…289 без проверки смысла. Ядро использует vector и uint32 count, viewer проверяет границы, но проверить клиенты, оба профиля, TCP, ограничения размера/частоты, OpenAL и реальную beta до увеличения. При 1400→2400 +4000 байт RAM на секцию и ориентировочно +8000 байт на сериализованный массив без сжатия при DoublePrecision (не измерено). Если расширение неприемлемо, пересмотреть карту и количественный бюджет отдельно с пользователем, не терять независимые источники молча.

## 4. Поэтапная программа

| Пакет | Работа и проверяемый результат | Приоритет / режим |
|---|---|---|
| SOUND-01A (STD-04c) | Полный реестр действующих и будущих звуков: C++ writers, фактические API, 2 XML профиля, XML/ресурсы beta, адреса, схема секции. Переиспользовать существующие CSV и scanner. Учесть расхождения SoundDir, неизвестные потребители, резерв. Выход: карта и отчёт конфликтов, список недостающего, утверждённый контракт размера. | P0 Medium |
| SOUND-01B | Минимальный стенд нативного sound_state_t/Trigger, события и циклы, тест звукового декодирования и повторения, старт/переподключение. Проверить полный build SDK и transport/viewer, compile signatures. | P0 Medium; High только если выявлена проблема ядра |
| SOUND-02 | Вставка/извлечение реверсивной рукоятки KM84, ручки 367 и ключа ЭПК — 6 раздельных событий; поворот/позиция отдельно. Сверить реальные классы, включая local KM84 и EPK150; при отсутствии штатного метода — адаптер наблюдаемого состояния. Отказ блокировки, удержание, повтор, смена кабины, начальное состояние. | P0 Medium |
| SOUND-03a | Щитки 215/216/223/224/225/226/227/228/229 и прочие тумблеры/автоматы. Каждому реальному органу — свои события ON/OFF либо переход позиции; фиксируемые и без фиксации отдельно. Проверить полное покрытие реестра, включая невыведенные на TCP; не добавлять новые ControlID ради звука. | P1 Instant пакетами после шаблона |
| SOUND-03b | Кнопки нажать/отпустить при физическом наличии звука, многопозиционные переключатели, самовозврат, краны/рукава/СМЕ/сцепка. Аналоговый ход — звук при подтверждённой механической дискретности/потоке, не каждое значение оси. Независимость объектов и однократность событий. | P1 Instant/Medium |
| SOUND-04a | Реле/контакторы с готовым API: ЛК51–54, 46/47 и K135 — кандидаты первичного пакета, подтвердить фактическое состояние и сигнатуры; по отдельности включение/отключение либо общий CHANGE, если различия записи нет. | P1 Medium |
| SOUND-04b | Аппараты без звукового API: 31–34, 49/50, 129/130, 133/247, защиты РП1–4, БРД61/62, РЗ88, РМТ, РПТ1–4, РТВ1/2, ТРТ153/155, КЭБ/ЭПВ1 и коммутация ЭКГ — кандидаты, не подтверждённое число звучащих аппаратов. Инвентаризировать фактическое наличие, не озвучивать программные логические флаги как отдельную механику. Групповые звуки/ЭКГ не дублировать. | P1 Medium |
| SOUND-05 | МВ1–4, МК, ФР, маслонасос, трансформатор. Сохранять фактические частоты/состояния; старт/переход/установившийся режим/выбег где есть записи и модель подтверждает состояние. Не переносить искусственные режимы ЭП1м. | P1 Medium |
| SOUND-06a | ТЭД — отдельно чистая C++ модель расчёта микса, три режима ниже, тесты скорости/тока/границ/переходов, параметры XML. | P1 Medium |
| SOUND-06b | Интеграция фактических четырёх NB-418K6 секции, тяга/выбег/РТ, источники, регистр, ресурсный профиль; проверка шумов и нагрузки на viewer. | P1 Medium |
| SOUND-07 | РТ, контакторная коммутация при РТ, вентиляторы/резисторы/ТЭД в РТ, пневматические потоки, ЭПК/КЛУБ и предупреждения. Только наблюдение реального состояния; различить свист ЭПК, тифон/свисток и тормозные звуки. | P1 Medium |
| SOUND-08a | Банк WAV и manifest: импорт только разрешённых записей, параметры, CRC/SHA, прослушивание, петли, отсутствие клиппинга, no missing files; XML генерируется/проверяется из реестра. | P0 параллельно после 01A, Instant |
| SOUND-08b | Установка собственного набора: проверить install/layout и отдельный SoundDir, 2 vehicle XML, сохранить возможность сравнения legacy. До наличия полного минимального набора существующие профили не переключать. | P0 Medium |
| SOUND-09 | Пространство: кабина, ВВК/машинное, тележки, крышевые и торцевые источники, местные координаты и ориентация по модели ВЛ80С; секции rear-to-rear, внешний/внутренний вид, дистанция, Doppler ядра, лимиты источников. Проверить активная/неактивная секция не равно молчаливая секция. | P1 Medium |
| SOUND-10 | Полная сборка SDK, автоматическая регрессия, две секции, аппаратные сценарии, реальная beta и повтор на релизе 1.10.0, настройка по прослушиванию. | P0 Medium; отдельные дефекты High по необходимости |

Порядок: I02 закрыть независимым пакетом в пределах согласованной физики; SOUND-01A→01B→02→03/04 малыми пакетами →05→06→07. SOUND-08a можно вести одновременно с инвентаризацией, SOUND-08b после согласования реестра и минимального набора; 09/10 обязательны для принятия. Номер пакета не обещает конкретный объём одного коммита. Не ждать WAV для чистых расчётов/тестов, но не объявлять звуковую готовность без них.

## 5. SOUND-06: гибридная звуковая модель ТЭД (проект)

ЭП1м: |v| >0.5 км/ч, первый диапазон до 6, далее по 2 км/ч до 138, последняя дорожка выше 138, хотя бы один |I якоря| ≥100 А. Первый диапазон volume=v/4, pitch=0.5+v/10 (именно в таком порядке). Далее один диапазон с полной громкостью. Это референс алгоритма, не норматив NB-418K6. TWS: широкие/настраиваемые интервалы из имён WAV, переход между двумя дорожками, громкость по тяговому/тормозному току, альтернативная однофайловая модель. Время перехода TWS зависит от его тика; не повторять эту зависимость.

| Режим | Метод | Плюсы / ограничения |
|---|---|---|
| STANDARD | один диапазон скорости + токовая активность в стиле ЭП1м | простой baseline, слышимые границы, пригоден для сравнения |
| CROSSFADE (рекомендуемый после испытаний) | соседние диапазоны, плавный вес и громкость по нагрузке, умеренный pitch | естественнее, требуется комплект петель и tuning |
| DYNAMIC_PITCH | один/несколько базовых сэмплов с pitch по скорости и gain по току | мало WAV; RRS меняет скорость воспроизведения, не независимый BASS tempo pitch, ограничение 0.5…2.0 |

Приоритет CROSSFADE как цель, STANDARD временный эталон; режимы — локальная звуковая конфигурация, не ControlID и не изменение физики. Число полос определяют записи, не копировать 68 полос ЭП1м вслепую. Вариант с одним звучанием тележки предпочтителен для производительности, если набор WAV записан на уровне тележки/секции; четыре независимых источника включать только при подтверждении смысла записи и бюджета OpenAL. Не дублировать одну запись секции четыре раза. Ток агрегировать из четырёх реальных токов, например нормированный средний модуль относительно проверенного номинала, отдельно выявлять недействительные данные и учитывать отключённый мотор; не брать max вместо мощности без обоснования. На нулевой нагрузке электрический слой уходит в тишину, колесный/редукторный/осевой механический слой остаётся по своему состоянию. При РТ учитывать реальные токи/состояния, не направление тока как единственный признак.

Для соседних полос задать настраиваемые границы перекрытия a,b, t=clamp((v-a)/(b-a),0,1). Начальный вариант веса w0=cos(pi*t/2), w1=sin(pi*t/2) для несильно коррелированных записей; для коррелированных — линейные веса или нормализация по измерениям. Gain_k=0.999*G_load*G_mix*w_k, где коэффициенты 0…1, отсутствие клиппинга проверяется на сумме слоёв. Плавное изменение огибающей по реальному dt: alpha=1-exp(-dt/tau), y+=alpha*(target-y). Tau, окно, токовый порог/гистерезис и базовые pitch измерить на WAV и машине, не объявлять заводскими. Удержание непрерывной дорожки без перезапуска до конца fade, отсечка ниже измеренного порога (RRS volume=0 останавливает источник). На скачке через несколько диапазонов плавно погасить предыдущую дорожку; ограничить число одновременно активных звуков и сохранить непрерывность, не играть пропущенные полосы. На reset/reload исключить зависшие слои.

Альтернатива динамической кривой TWS VL_TED: до 65 км/ч sqrt(18.8*v)-35 полутонов, выше (v-65)/8. Для RRS отношение частот 2^(s/12) с отдельной опорной скоростью записи и проверкой диапазона 0.5…2.0. Не переносить кривую без проверки, включая низкие скорости и границу 65. Гистерезис нагрузки и отдельная механическая дорожка позволяют избежать щелчков от дребезга около порога.

Автотесты: v=0, очень малые скорости, точные границы ±epsilon, обратное движение, ускорение/торможение, скачок через полосы, дрожание v/I, токи четырёх ТЭД (в т.ч. один отключён), тяга→выбег→РТ→останов, NaN/Inf, разные dt (по одинаковой длительности), start/stop/restart; конечные gain/pitch, неотрицательные веса, правильный packed signal, ограниченное число дорожек, независимость секций, отсутствие записи в физические параметры. Отдельное прослушивание с исходными WAV, сравнение 3 режимов на одинаковом маршруте.

## 6. Ресурсы и приёмка

- Manifest на каждый WAV: имя и назначение, автор/источник/разрешение, оригинал/обработка, PCM формат под реальный ASound, mono для пространственного звука (проверить), частота/разрядность, длительность, peak/RMS, петли и SHA256. Сохранять оригиналы отдельно, не увеличивать репозиторий шумом дубликатов. Не синтезировать отсутствующий звук с выдачей за реальный.
- Статический C++/XML audit всех фактических writers, unique semantic ID, исключение дублирования, корректные профили, bounds и ресурсы. Сканер не должен засчитывать комментарии. C++17 тесты алгоритмов/переходов, native codec, реальный SDK compile/link. Существующие 6/6 baseline, M01 routing и регрессии безопасности/СМЕ/РТ должны остаться без ухудшений.
- Живой стенд beta: холодный старт без пачки щелчков; активная/неактивная секция, переключение ведущей, штатная последовательность включения, тормоза, работа с клавиатуры/мыши/TCP, быстрые переключения и блокировка, движение/выбег/РТ, внешняя и внутренняя камера; диагностика пропуска WAV, неизвестных ID, OpenAL, бюджет CPU/RAM/сеть и фактическая частота пакетов. Сравнить штатную и расширенную конфигурацию без потери физической обратной связи. Статический CI не равен слышимому результату.
- После релиза 1.10.0 сверить заголовки/ресурсный парсер/клик-зоны/версию SDK и повторить smoke/regression. Не заменять beta API гипотезами.
- Четыре независимых счётчика по общему утверждённому реестру функций звука: реализовано, автоматизировано, документировано, принято (последнее — по критериям SOUND gate). До SOUND-01A знаменатель неизвестен, не вычислять проценты. На каждый пакет: обновить реестр, этот план (статусы), NEXT_TASK.md, CURRENT_CONTEXT.md, RRS110_PROGRESS.md, RRS110_STATUS_TREE.md и [глава 13](LOCOMOTIVE_REFERENCE/13-sound.md); коммит и CI, SHA и точная область доказательства.
- Вопросы автору (не считать багами без runtime): допустимый размер/частота signal vector и пределы реального SDK beta; поведение Trigger при начальном кадре/частых переключениях/потере пакетов; готовность клик-зон вставки/извлечения; ожидаемая схема позиционирования звука и ограничения OpenAL. Технические неопределённости фиксировать в RRS_UPSTREAM_ISSUES.md с источником, а локальные дефекты — в реестре SOUND.

## 7. Статус и ближайшие действия

SOUND-01A NEXT, 01B–10 OPEN. Подтверждена только исходная статическая оценка, без изменения C++, XML, WAV или физики. I02 и STD-04c сохраняют свои незакрытые обязательства. Сначала получить актуальный реестр и сверить фактический SDK/ресурсный архив beta (если доступен), затем предложить точную карту ID и тестовый шаблон. Мелкие однотипные интеграции выполнять экономно на Instant после подтверждения шаблона; сложные границы SDK, архитектура и алгоритм ТЭД — Medium.


## SOUND-01A.1 — legacy sound inventory (2026-12-21)

[Реестр](RRS110_SOUND_LEGACY_REGISTER.csv), commit 0957dec50e6e23fda4822dcbf9064ae45ab29847: 92 declared sound IDs, 46 active writers, 4 forced zero, 42 without active writer; no duplicate IDs in this enum. Lexical extraction excludes comments. VL60 binding CSV: active 297–299 unbound; 201/202/203/205/221 semantic mismatches. Binding semantics and live audio not verified. Native SoundManager unchanged; prioritize existing EP1M algorithms, STANDARD TED first; extended smoothing/crossfade deferred to separate optional task. Next SOUND-01A.2 inventory future apparatus and allocate collision-free IDs after capacity audit. No production changes, no new formal acceptance.


## SOUND-01A.2 — preliminary apparatus register

Candidate CSV: docs/RRS110_SOUND_CANDIDATES.csv (547f8451fcda68ebaeb85e440114627927fb275b). 119 rows: 42 control-state candidates, 6 native contactors, 1 K135 relay, 30 other state candidates, 34 EKG contacts deferred to avoid duplicate audio, 6 handle/key events. These are candidates, not 119 verified independent functions; shield215/216/228/229 and non-OUT devices still require audit. Current declared vector capacity 1400, 974 distinct numeric IDs in two headers including count constants, 426 numerical holes within vector (count constant excluded from hole calculation); 301–399 explicitly reserved, 1380–1399 numerically vacant. Holes are not approved allocations. No new sound IDs assigned, no vector expansion. Next SOUND-01A.3: verify actual XML consumers and native handle/contactors APIs, propose small first allocation within existing capacity. Native engine only; no code or runtime tests in this package. Formal acceptance 9/63 unchanged.


## SOUND-03C — approved capacity extension

User approved 2400 signals. Implementation 9bdec9371c6fd30c2069ab6670ec71a155a372d9; test 37a01748f02fe5c82c4b04f8ac9705e683877883. Capacity 1400->2400, 987 previous numeric declarations below 1400 compared against pre-change headers, zero changes. 58 unique new IDs 1400–1457, one writer each; 942 tail reserve. Shield225 1400–1429, 226 1430–1435, 227 1436–1449, 228 1450–1455, 229 1456–1457. 151 discovered real source assignments across central and shield publishers, not full inventory. Static SDK compatibility partial per STD-04a/b; beta build, network capture, external clients, WAV and CI pending. No RRS core changes. Formal 9/63. Next CI and capacity regression, then shields215/216.


## SOUND-07C — защиты реостатного тормоза (2026-12-21)

База `cbce7ee8b8de9518f7b925ff5dd68925a5179fd1`. SOUND-07B: тестовый коммит 19830452619977f713f71eb2d2c967d18d3131ba, [baseline 50841561480](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561480) и [control access 50841561541](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561541) SUCCESS.

Добавлены шесть локальных звуковых зеркал фактических защёлок защиты РТ: РПТ1–4 (1638–1641), РТВ1 (1642), РТВ2 (1643), без записи в физику, команды и СМЕ. Это события изменения модельных флагов, а не отдельно испытанная механика реле. Суммарный rt_protection_trip и удалённая защита не озвучиваются повторно. 337 обнаруженных публикаций, резерв 1644–2399 (756 адресов); 2400 сигналов, 60 CAB1 + 20 COMMON и прежние ID сохранены. Общий helper `vl80-apparatus-sound.h` сбрасывает звуковой Trigger при повторной доступности: upstream setInitState не сбрасывает старый счетчик. Штатный SoundManager и физика не изменены.

Точный API ВР483 найден в RRS 8940878: simulator/device/include/airdistributor.h и simulator/vr483/{include/vr483.h,src/vr483.cpp}; специализированного звукового интерфейса нет. QBC = Q_kdr_bc + Q_sr_bc_fast + Q_sr_bc_slow − Q_bc_atm; нет публичного независимого расхода атмосферного выпуска. Не имитировать весь выпуск из QBC или QBP без отдельной проверки. БТР171 не имеет звукового API, отдельный звук резистора/охлаждения требует подтверждения реального источника. МК основной уже использует ACMotorCompressor::getSoundSignal, локальный вспомогательный Compressor KB-1V не имеет собственного звукового API. ТЭД, ЛК/46–47 и вентиляторы не дублировать.

Тесты: статический контракт ID/слотов; изолированный C++17 тест реального upstream Trigger на 22 зеркалах (инициализация, удержание, переходы, циклический счётчик, исчезновение и возврат, независимость) в control-access workflow. CI для [50c51ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50c51ee46e09502ae5a4e9b78d818846f38fb4e0): [baseline 50843605679](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605679), [inventory 50843605622](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605622), [SME 50843605670](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605670), [control access 50843605664](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605664) — SUCCESS. Job 156921925986: реальный upstream Trigger, 22 зеркала, startup/hold/counter/wrap/reconnect/independence PASS; 60 KM84, 166 SME, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions PASS. SOUND-07C ISOLATED_CI_VERIFIED. Изолированная проверка не заменяет полную сборку SDK и прослушивание.  полный SDK/build, WAV, акустика NOT_RUN; формальная приёмка 9/63. Далее: проверить CI; SOUND-07D — сверить оставшиеся штатные ЭПК/КЛУБ сигналы и реестр публикаций, затем SOUND-08A (карта WAV, без переключения SoundDir до минимального полного банка). Рекомендуемый Sol Medium; повышение только для отдельного исследования ядра/неоднозначной акустики.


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
