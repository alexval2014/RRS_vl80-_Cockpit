# CURRENT_CONTEXT — ВЛ80С / RRS 1.10.0

Репозиторий `alexval2014/RRS_vl80-_Cockpit`, ветка `RRS_vl80_Cockpit`. Перед работой проверить фактический HEAD; последний проверенный технический SHA `29d9c0b087e23728b67ff4f31d83354a255c71d4`. RRS `894087875ce9277236f5fa391154b148a6758da1`, EP1m `471ff31e087970f61b6f76b828763c627ea53248`.

## Приоритет

Рабочий предрелиз P0/P1. Instant по умолчанию, повышение только с явного разрешения владельца. [Правила](AGENTS.md) · [следующий шаг](NEXT_TASK.md) · [план предрелиза](docs/RRS110_PRERELEASE_RU.md) · [дерево готовности](docs/RRS110_STATUS_TREE.md).

| Область | Проверенное состояние и границы |
| --- | --- |
| PRE-01 | Linux Release, КЛУБ OFF: configure/compile PASS в [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129), job 157137421413; артефакт — логи, не пакет. FAIL 50904892153 устранён b670298/b5abd02. Windows SDK и КЛУБ ON не проверены. |
| PRE-02 | NOT_RUN. Загрузка двух секций и обеих кабин в симуляторе — ближайший рубеж; не считать CI запуском. |
| Пульт / СМЕ | Native schema 615, 60 CAB1 + 20 COMMON; I04–I06 isolated/static CI, live TCP/Joint/клавиатура и свежесть команд отдельно; I02 partial. |
| КМ-84 | M01-I07.16: порядок N414 до N415/E115 исправлен 8529ae0, standalone [50889463101](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50889463101) и inventory [50889462912](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50889462912) SUCCESS. Механика и Н32/N302 — OPEN, не блокеры по умолчанию. |
| КЛУБ/РТ | Shadow, классическая безопасность сохраняет полномочия; isolated CI не подтверждает динамику торможения и СМЕ. |
| Звук | Вектор 2400; новые ID до 1700, резерв 1644/1645 = 0. Расширение заморожено. SOUND-OPT-01e [50888575279](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50888575279) standalone PASS на 006d7f3. WAV/RAM/CPU/прослушивание OPEN; активный SoundDir не менять. |
| Приёмка | 9/63 без повышения. Не смешивать реализацию, тестирование, документирование и формальную приёмку. |

## Где читать только нужный контекст

[Инженерный справочник](docs/LOCOMOTIVE_REFERENCE/README.md) — актуальные карточки; [тематические журналы](docs/LOCOMOTIVE_REFERENCE/history/README.md) — исторические результаты и доказательства по разделам. Выбирать нужную тему, не читать все журналы подряд.

- [Миграция SDK/API и сборки](docs/LOCOMOTIVE_REFERENCE/history/migration.md), [испытания](docs/LOCOMOTIVE_REFERENCE/16-validation.md).
- [Электрическая часть](docs/LOCOMOTIVE_REFERENCE/02-electrical.md), [цепи управления](docs/LOCOMOTIVE_REFERENCE/03-control.md), [КМ-84](docs/LOCOMOTIVE_REFERENCE/control-km84.md), [тяга](docs/LOCOMOTIVE_REFERENCE/04-traction.md).
- [Пневматика](docs/LOCOMOTIVE_REFERENCE/05-pneumatics.md), [тормоза](docs/LOCOMOTIVE_REFERENCE/06-brakes.md), [рукава](docs/LOCOMOTIVE_REFERENCE/pneumo-intersection.md), [РТ](docs/LOCOMOTIVE_REFERENCE/07-rheostatic.md), [СМЕ](docs/LOCOMOTIVE_REFERENCE/08-sme.md), [безопасность](docs/LOCOMOTIVE_REFERENCE/09-safety.md), [КЛУБ](docs/LOCOMOTIVE_REFERENCE/10-klub.md).
- [Пульт и адреса](docs/LOCOMOTIVE_REFERENCE/cockpit-address-map.md), [TCP](docs/LOCOMOTIVE_REFERENCE/12-tcp.md), [XML](docs/LOCOMOTIVE_REFERENCE/14-config.md), [защиты](docs/LOCOMOTIVE_REFERENCE/15-faults.md), [звук](docs/LOCOMOTIVE_REFERENCE/13-sound.md).
- [Журнал коммитов по темам](docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md), [вопросы upstream](docs/RRS_UPSTREAM_ISSUES.md), [база знаний](docs/KNOWLEDGE_CORE/INDEX.md), [миграционный план](docs/RRS110_VL80S_MIGRATION_PLAN_RU.md).

Не менять ядро RRS, master, R5, WT32, классическую безопасность; не открывать P2/P3 вместо блокеров предрелиза. Исторические результаты и детальные очереди перенесены в тематические журналы; [полный исходный снимок](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md) сохранён в Git. При обновлении контекста переносить долговечные технические сведения в тематические документы, не наращивать стартовый файл.
