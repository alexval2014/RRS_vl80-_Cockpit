# Испытания и сборка ВЛ80С

[← Справочник](README.md) · [Тематический журнал](CHANGE_HISTORY.md) · [Тесты в репозитории](../../tests/README.md) · [Журнал миграции](../RRS110_PROGRESS.md)

## Что уже подтверждено

| Проверка | Доказательство | Чего она не доказывает |
|---|---|---|
| Штатный контейнер входов и COMMON M01-I04 | [CI 50679362560](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362560): 5 859 проверок рукавов / 128 начальных комбинаций; также рычаги и краны. Использован контейнер upstream, исполнительные устройства заменены тестовыми двойниками. | Динамику Joint, поведение реальных рукавов и давление. |
| Базовые тесты | [CI 50679362518](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362518): 6/6 CTest в автономном наборе. | Полную сборку RRS с ВЛ80С и запуск локомотива. |
| СМЕ и РТ | [CI 50679362583](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362583): изолированные transport/RT проверки. История: [50549613015](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549613015), [50549874197](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549874197). | Поведение состава в живом расписании SDK, сроки и динамику замещения. |
| Карта сигналов и ресурсы | [Пульт](cockpit-address-map.md), [звуки](13-sound.md): сверка источников и табличных снимков. | Корректность каждого звука и анимации в установленной сборке. |

Привязка первых трёх строк: [реализация M01-I04](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae). Не считать предыдущий зелёный запуск проверкой более позднего SHA.

## Историческая база миграции: чего не повторять

| Рубеж | Доказательство | Граница |
|---|---|---|
| 00.3 — исходный standalone | [50624890393](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50624890393) SUCCESS, SHA [ecebd1f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ecebd1fcccce0180de555de0259f3be0e3cba3c9): 5/5 CTest и 5 автономных C++ проверок | Не полный RRS; RT characterization сохранял известный старый дефект. [Отчёт](../RRS110_REGRESSION_BASELINE.md). |
| 00.4 — исходная сборка | [50625122095](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50625122095) FAIL на [99d8dd9](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/99d8dd9db51c2b970c7df1e2eca1731d2c84c410): configure PASS, 48 compiler diagnostics | Старые API Vehicle/Device и геометрии, не текущий результат. [Диагностика](../RRS110_UPSTREAM_BUILD_BASELINE.md). |
| 02.1 — native accessor | [50627939495](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50627939495), [50627939447](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50627939447) SUCCESS на [e5001fe](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e5001fefcd73a13642f27f7df786249aa6e176ae) | Фрагменты с настоящим upstream контейнером и тестовые двойники; не lifecycle Vehicle. |
| 02.2 — preflight | [50628142765](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50628142765) FAIL из-за Qt slots macro; [50628365244](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50628365244), [50628365245](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50628365245) SUCCESS на [4e22561](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/4e225619ccae5bfd2d2b51c503d39e17012f47a5) | Исправлен тест, не production, два XML профиля. |
| I01 — 60 CAB1 | [50637185810](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50637185810) FAIL при устаревшем 57; [50638456813](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50638456813) SUCCESS на [5d00eba](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5d00eba521db153761692eaf2118e6a0bdd1bdf5), [50638913565](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50638913565) SUCCESS на [319206c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/319206c8da8bb572bee37b81c47a232694eb4733) | Изменялись тестовый контракт/фильтр workflow, не физика. Это два SHA, не один общий run. |

Поштучная сверка: [история RRS110-00/01/02 → I01](CHANGE_HISTORY.md#историческая-сверка-rrs110-000102--i01-23122026). Не принимать старую ошибку сборки за текущее состояние; PRE-01 ниже более поздний рубеж.

## Предрелизная проверка

[PRE-01: контрольная Linux-сборка](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) прошла с КЛУБ OFF. Артефакт содержит журналы, а не установочный пакет. Для следующего шага см. [чек-лист PRE-02](../RRS110_PRERELEASE_RU.md#pre-02--минимальная-проверка-загрузки); запуск ещё не подтверждён.

## Что проверять при приёмке

1. Собрать ВЛ80С с согласованным SDK, записать ОС, SHA ядра и локомотива, конфигурацию и журнал сборки. Текущая сквозная приёмка `NOT_RUN` / отложена.
2. Запустить две секции: клавиатура и штатный TCP, начальные положения COMMON, нейтраль и возврат, реальные Joint и потоки; отдельно потеря и восстановление связи. `NOT_RUN`.
3. Пройти [сценарии РТ](rt-sequence.md) и проверить в живой сборке анимации, звуки, индикацию и фактические ресурсы. `NOT_RUN`.

Точки входа: [корневой CMake](../../CMakeLists.txt), [CMake тестов](../../tests/CMakeLists.txt), [SME workflow](../../.github/workflows/sme-regression.yml).

## История технических решений

- [Миграция 1.10.0: SDK, API, базовые сборки — этапы, результаты и прежние задачи](history/migration.md)
- [Контрольные точки предрелиза и старые очереди — этапы, результаты и прежние задачи](history/prerelease.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Исторические CI транспорта и защёлки РТ

| SHA | Подтверждённый job | Результат |
|---|---|---|
| [96be893](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/96be893d8280f93e2f8cfa73ee9513b2d77452e7) | [50549613015 / 155975520024](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549613015/job/155975520024) | SUCCESS, SME transport PASS: 567 checks |
| [1884e81](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/1884e81cc73ce4c324ec61571fdcd62265b753cc) | [50549874197 / 155976349811](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549874197/job/155976349811) | SUCCESS, SME transport 567 / Brake latch 12 checks |

Логи обоих jobs сверены. Транспорт использует общий шаблон с тестовыми endpoints и синхронной линейной цепочкой, latch — общий производственный переход без Qt/RRS. Это не испытания actual Vehicle/Joint, давления или КЛУБ ON. [Последующие тесты РТ](rt-preparation.md).

[Историческая матрица R1–R4 — 15/37 Python, 665 C++ проверок](history/recovery-r1-r4.md). Историческая проверка не расширяет текущую приёмку.


[Каноническое восстановление R5: 118/118 подтверждённых архивных blob](history/recovery-r1-r4.md#канонические-пути-r5-проверка-восстановления-118-файлов): проверена идентичность файлов тестов на историческом SHA, не исполнение целей CTest. Disabled при отсутствии Python/Qt не PASS.

[Ранний тестовый контур R4/R5](history/recovery-r5-equipment.md#контур-r4r5-что-действительно-проверяет-каждый-инструмент): исходные 665 проверок и границы standalone, Qt и CTest; архивные и действующие исходники сопоставлены, без нового выполнения.

[Первый build attempt R5 и сохранённые свидетельства R3/R4](history/recovery-r5-build-equipment-config.md): exit127 launcher, CMake отсутствовал; build/CTest NOT_RUN, не современный блокер. Исторический profile 57/57 чисел присутствует в обоих текущих 80-ID XML, тесты не повторялись.

[Восстановленные R3/R4/R5 отчёты и конфигурации](history/recovery-r5-pantograph-origin.md#исторические-отчёты-и-ограничения): исходные отчёты не новая приёмка, 9/63 неизменны.

## Новый P0-кандидат CTRL-216-01 (26.12)
[Отдельная статическая находка](control-breakers.md#ctrl-216-01--выход-за-границы-output_wire): конструктор Shield_216 не делегирует sizes в ElectricModule, output_wire size1 и четыре OOB writes при preStep. PRE-01 compile PASS не опровергает. Предложен minimal fix и smoke/sanitizer test, NOT_IMPLEMENTED/NOT_RUN; приёмка 9/63 сохраняется.

[Начальная история и аудит покрытия 940 коммитов](history/pre-r5-root-and-coverage.md): 940 достижимых коммитов на рабочем 64060ff покрыты по журналу; повторный compare 32 диапазонов без пропусков. Это завершение документационного аудита, не принятие всех функций. PRE-02 NOT_RUN, 9/63 и ограничения П11М/CTRL-216-01 остаются.
