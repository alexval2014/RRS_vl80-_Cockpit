# Тематическая история разработки

[К инженерному справочнику](../README.md) · [Текущий контекст](../../../CURRENT_CONTEXT.md) · [Следующая задача](../../../NEXT_TASK.md)

Открывайте лишь интересующий раздел. Исторические записи сохраняют исходные результаты, ограничения и бывшие очереди. Не принимать прежние NEXT/OPEN/PASS за актуальное состояние без проверки SHA. Текущие сведения — в основных главах справочника; контрольные точки — в [CHANGE_HISTORY](../CHANGE_HISTORY.md).

| Тема | История | Основные главы |
| --- | --- | --- |
| R1–R4: ранние контрольные точки, восстановленные журналы | [Проверка архивов](recovery-r1-r4.md) | [01-architecture.md](../01-architecture.md), [16-validation.md](../16-validation.md) |
| R5: интерфейсы, инициализация и границы текущей реализации | [30 коммитов / 30 файлов](recovery-r5-device-interfaces.md) | [02-electrical.md](../02-electrical.md), [09-safety.md](../09-safety.md), [15-faults.md](../15-faults.md) |
| R5: щитки, управление, пневматика и базовые устройства | [30 коммитов / 29 путей](recovery-r5-control-pneumo.md) | [03-control.md](../03-control.md), [05-pneumatics.md](../05-pneumatics.md), [06-brakes.md](../06-brakes.md) |
| R5: выходы, СМЕ и панели | [30 коммитов / 35 путей / 406 OUT](recovery-r5-signals.md) | [08-sme.md](../08-sme.md), [11-cockpit.md](../11-cockpit.md) |
| R5: ранние устройства и тестовый контур | [30 коммитов / 31 файл](recovery-r5-equipment.md) | [03-control.md](../03-control.md), [04-traction.md](../04-traction.md), [16-validation.md](../16-validation.md) |
| R5: перенос исходников, инженерной памяти и WT32 исторических документов | [Проверка 30 коммитов](recovery-r5-import.md) | [01-architecture.md](../01-architecture.md), [11-cockpit.md](../11-cockpit.md), [12-tcp.md](../12-tcp.md) |
| Архитектура и ранняя инвентаризация | [2 записей](overview.md) | [01-architecture.md](../01-architecture.md) |
| Электрические аппараты и силовые цепи | [8 записей](electrical.md) | [02-electrical.md](../02-electrical.md) |
| Цепи управления и щитки | [6 записей](control.md) | [03-control.md](../03-control.md) |
| ТЭД, тепловые модели и вспомогательные машины | [8 записей](traction.md) | [04-traction.md](../04-traction.md) |
| Пневматика и тормоза: исследование устройств | [11 записей](brakes.md) | [05-pneumatics.md](../05-pneumatics.md), [06-brakes.md](../06-brakes.md) |
| Реостатное торможение и замещение | [22 записей](rt.md) | [07-rheostatic.md](../07-rheostatic.md), [08-sme.md](../08-sme.md) |
| КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт | [2 записей](klub.md) | [10-klub.md](../10-klub.md), [09-safety.md](../09-safety.md), [08-sme.md](../08-sme.md) |
| Миграция 1.10.0: SDK, API, базовые сборки | [32 записей](migration.md) | [01-architecture.md](../01-architecture.md), [16-validation.md](../16-validation.md) |
| Нативные органы управления и I02 | [10 записей](inputs.md) | [11-cockpit.md](../11-cockpit.md), [12-tcp.md](../12-tcp.md) |
| Межсекционные рукава и краны I03–I05 | [19 записей](hoses.md) | [pneumo-intersection.md](../pneumo-intersection.md), [14-config.md](../14-config.md) |
| Межсекционные связи I06 и сопутствующие защиты | [2 записей](sme.md) | [08-sme.md](../08-sme.md), [15-faults.md](../15-faults.md) |
| КМ-84: I07, контакты, блокировки и источники | [11 записей](km84.md) | [control-km84.md](../control-km84.md) |
| Инвентаризация адресов, XML и ресурсов STD | [19 записей](addresses.md) | [cockpit-address-map.md](../cockpit-address-map.md), [14-config.md](../14-config.md) |
| Звуки: инвентаризация, адреса и штатные источники | [7 записей](sound-inventory.md) | [13-sound.md](../13-sound.md) |
| Звуки: управление и релейные аппараты | [9 записей](sound-control.md) | [13-sound.md](../13-sound.md) |
| Звуки: вспомогательные машины, ТЭД, пневматика и защиты | [9 записей](sound-equipment.md) | [13-sound.md](../13-sound.md) |
| Звуки: START/STOP, перестук, маслонасос и механика | [17 записей](sound-events.md) | [13-sound.md](../13-sound.md) |
| Звуки: электрические аппараты и пневматика SOUND-08A.9 | [7 записей](sound-electrical.md) | [13-sound.md](../13-sound.md) |
| Звуки: отключение, фильтр, ресурсы, тесты и заморозка | [10 записей](sound-opt.md) | [13-sound.md](../13-sound.md) |
| Контрольные точки предрелиза и старые очереди | [8 записей](prerelease.md) | [16-validation.md](../16-validation.md) |

Полные исходные снимки: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Перенос не меняет реализацию и приёмку.

[Начальный проект, КМ-84 и закрытие истории 940 коммитов](pre-r5-root-and-coverage.md) · [Контакты и питание до R5](pre-r5-brakes-control-origin.md) · [Щитки и КМ до R5](pre-r5-supply-km84.md). Исторический backlog закрыт, приёмка отдельно.
