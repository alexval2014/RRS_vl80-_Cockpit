# Начальная история ВЛ80С и завершение поштучной сверки

[← Тематическая история](README.md) · [Журнал коммитов](../CHANGE_HISTORY.md) · [Архитектура](../01-architecture.md) · [Контроллер](../control-km84.md)

26.12.2026. **MODEL / SOURCE_REVIEWED**. Корневой коммит [627cf60](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/627cf60c93f4fab36eb789314014500aaf6faafe), parent не найден (422 при запросе ^1); [диапазон](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/627cf60c93f4fab36eb789314014500aaf6faafe...5f01ad53849a0ae2ab5470ccbc498e0d85c512be) +7/−0, вместе с корнем 8 коммитов. Семь individual compare, каждый +1/−0. 26 файловых изменений, +958/−19; 25 patches (24/25 exact, 1 с потерями отображения Unicode), 1 чистое переименование (тот же blob). 31 историческое состояние before/after, все доступны. LICENSE-Russian: patch представил 17505 кириллических символов как U+FFFD, после такой же проекции прочитанного текста оба 304-строчных отображения совпадают. Сами base64 bytes корня и текущего файла декодированы: 38660 B, **полное равенство**, Git blob eba06122aaaa5c9fb118e6b4c0ba639ee1519e29. Не выдавать дефект отображения за изменение лицензии. 14/14 итоговых путей прочитаны на рабочем [64060ff](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/64060ffc3f1180cd02525522b329ea6f6d5f441a), 5 совпадают blob, 9 изменились.

## Реестр начальных коммитов

| SHA | Файлов | +/− | Содержание |
|---|---:|---:|---|
| [5f01ad5](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5f01ad53849a0ae2ab5470ccbc498e0d85c512be) | 2 | +64/−2 | Все три развёртки (10×8, 8×6, 5×4). Тормозная 5 contacts, четыре положения. |
| [1a3a8d0](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/1a3a8d0f7df41bade41af9b17adf8c5dede647c9) | 4 | +123/−16 | Исправлены NUM_POS 7→8, POS_FP/POS_RP разделены, vector<bool>, 8×6 реверсивных контактов; initialization вызывает km->init(). Историческая ошибочная пара итераторов устранена. |
| [e75ece3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e75ece3fdc226963336a22b9e839bdf0605e4a64) | 1 | +4/−0 | Добавлен пустой XML sounds.xml для vl80; активного банка и WAV ещё нет. |
| [e1e0267](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e1e0267f6832834378ea30410ea6c44a61d008ef) | 2 | +40/−1 | Развёртка главного вала дописана; исторический std::fill с begin 57–58 и end 55–56 — разные массивы, исправлен следом. |
| [a775d89](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a775d89e2f1dcdc4673439df9e0cac400b450dc1) | 2 | +67/−0 | Первые 10 контактов главного вала, 7 индексов (ФП/РП оба 5), инициализированы 3 ряда; это не рабочая полная развёртка. |
| [aef0056](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/aef00560e5cd77b7d20afb489d9345e74dc8fc34) | 3 | +83/−0 | ControllerKM84 как Device, stub preStep/ode/load/keys, создан указатель в VL80s. |
| [3bf1763](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/3bf17634fc1092a15de62beea9046ed2d7e7ecee) | 2 | +7/−0 | Перенос vehicle XML без изменения blob; install.sh с жёсткой привязкой к RRS1.6.0. |
| [627cf60](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/627cf60c93f4fab36eb789314014500aaf6faafe) | 10 | +570/−0 | Стартовый проект, CMake3.29, RRS1.6.0/Qt6 Xml, одна пустая Vehicle class, два одинаковых XML-профиля в составе, файлы лицензии GNU GPLv2. |

## КМ-84: происхождение действующих развёрток

- a775d89: ошибочное объединение ФП и РП в index5, NUM_POS7. e1e0267 дополнительно смешал iterators разных rows (57–58 begin, 55–56 end), потенциальное UB при вызове той исторической версии. **Оба исправлены 1a3a8d0:** NUM_POS8, FP5/RP6/AP7, std::vector<bool> для разных длин рядов и корректная функция set_shaft_contacts_state. Не являются текущими дефектами.
- На 5f01ad5 три функции init_main_shaft/init_revers_shaft/init_brake_shaft сформированы. **Все три тела побайтово совпадают с текущим CPP** (выделение по границам фигурных скобок). Enum исходных и текущих заголовков одинаков по позициям. Независимо вычислены 148/148 значений: главный 10×8=80 (46 замкнуто), реверсивный 8×6=48 (21 замкнуто), тормозной 5×4=20 (11 замкнуто). Все 23/23 строки действующей [таблицы КМ](../control-km84.md#развёртки-валов) также совпадают с обоими исходниками. Это доказательство происхождения таблиц, не физический паспорт и не проверка электрического вывода/runtime. В частности 7–8 всё время разомкнут, а 65–66 только в 0 в текущей развёртке; интерпретировать в контексте выпуска, не переписывать по реальной схеме без согласования.
- Сохранённые подписи тормозного сектора задают только четыре дискретных контакта, не физический угол. Поздние таймеры, анимация и цепи описаны [здесь](pre-r5-brakes-control-origin.md), физические блокировки и native input — в основной главе.

## Исходный проект и текущая сборка

- 627cf60: cmake_minimum_required3.29, модуль vl80s с включённым glob оборудования, SDK1.6.0, Qt6 Xml. Корневой `VL80s::VL80s` и destructor пусты, GET_VEHICLE. Это только scaffold, нет CI/реального запуска.
- Сейчас корень CMake3.23/C++17/PIC/AUTOMOC, `project(VL80_RRS110 VERSION 1.9.4)`, Qt6 Core Xml Network, RRS_SOURCE_DIR под v1.10.0-devel или installed SDK package1.9.4, отдельные vl80-equipment/vl80s/joint-vl80-sme/vl80-iocontroller, KLUB optional OFF, CTest и install. Не путать номер CMake package/project с фактической приёмкой ABI RRS 1.10.0. Текущий `scripts/install.sh` удалил hardcoded export и рассчитывает на заданный RRS_DEV_ROOT; старую копию скрипта не выполнять. PRE-01 Linux configure/compile (KLUB OFF) PASS ранее, PRE-02 NOT_RUN.
- Первоначальный train XML: 2 одинаковых ModuleConfig vl80s, ChargingPressure .5, GR .9, NoAir0. Current .52/0/1 и активная/неактивная ориентация. Vehicle 96000 empty, payload0→800, Length17→16.42→21.0, WheelDiameter1.25, NumAxis4, WheelInertia2→100.0. Текущий кузов ВЛ60К временный; не использовать как реальные размеры ВЛ80С.
- 3bf1763 перенос исходного XML (blob45465ee460a3f87828bd7be9cd90414b209a09b1). e75ece3 пустой `data/sounds/vl80/sounds.xml` тот же blob в current, **не активный банк**; профили SoundDir=vl60, actual audio NOT_RUN.

## Реестр 14 путей

| Файл | blob на 5f01ad5 | blob на рабочем 64060ff |
|---|---|---|
| [.gitattributes](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/.gitattributes) | 3d54b31aad300ac05b178384cc942bd04d7d4644 | = 3d54b31aad300ac05b178384cc942bd04d7d4644 |
| [.gitignore](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/.gitignore) | 921604c0697d011379ee6dca6309140e2627bfe8 | = 921604c0697d011379ee6dca6309140e2627bfe8 |
| [CMakeLists.txt](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/CMakeLists.txt) | ed1aecc6fce38d64cbca307ac9c3e4c55b19407a | c016b7c7d122e2f6481997e08a53a5379b074e7f |
| [LICENSE](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/LICENSE) | 1ffbfae82684c7d114dc0a6b27da439d0cdf083c | = 1ffbfae82684c7d114dc0a6b27da439d0cdf083c |
| [LICENSE-Russian](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/LICENSE-Russian) | eba06122aaaa5c9fb118e6b4c0ba639ee1519e29 | = eba06122aaaa5c9fb118e6b4c0ba639ee1519e29 |
| [cfg/trains/vl80s.xml](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/cfg/trains/vl80s.xml) | c062586c50ae59aa9bf6002f551fbba701bd760d | eefa5e1b0a52cb9ee7a7432e82dcfb777f9a43e2 |
| [cfg/vehicles/vl80s/vl80s.xml](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/cfg/vehicles/vl80s/vl80s.xml) | 45465ee460a3f87828bd7be9cd90414b209a09b1 | c7bc4c461fa6f921864f05bd2a52411965d12c0f |
| [vl80s/CMakeLists.txt](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/vl80s/CMakeLists.txt) | b0d5b10eb34198b039258ddb79d2fc5361e1c395 | da7faeef1bc3abf8837554747f3e63134a0b05eb |
| [vl80s/include/vl80s.h](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/vl80s/include/vl80s.h) | 38db55899d20dbca5fad4ec7706344efd46b6058 | f7dfedb85d7f5c1ca1db14b1247e816516664571 |
| [vl80s/src/vl80s.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/vl80s/src/vl80s.cpp) | 955fa73d93716d5aaa39bfb92717c6261aeb2421 | 6ca3b877e73faf6c3972e21f6d96c520a348d207 |
| [data/sounds/vl80/sounds.xml](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/data/sounds/vl80/sounds.xml) | 9e9583f9e5553eec8ca9708aef342ff80486cafa | = 9e9583f9e5553eec8ca9708aef342ff80486cafa |
| [scripts/install.sh](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/scripts/install.sh) | b0b99c81efd93fed7f200c2395a1abe3b660181e | fe22bd9df7e7bd03bc225e800e2bafb40567bcc9 |
| [vl80-equipment/include/km-84.h](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/vl80-equipment/include/km-84.h) | b260515ab9f382e288f3c9b4718fcbe7d98e72ee | 1e06a5ca1cc20cb5a06b8cecd179e344fe6fb7e8 |
| [vl80-equipment/src/km-84.cpp](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/5f01ad53849a0ae2ab5470ccbc498e0d85c512be/vl80-equipment/src/km-84.cpp) | 8476131364c8d0380fe5cd0889f067615a3f8a94 | 4e9e1df4be543638a29f307724fe10e78c2d3f12 |

## Закрытие исторического backlog

На [рабочем SHA](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/64060ffc3f1180cd02525522b329ea6f6d5f441a) проверена **непрерывная цепочка 32 непересекающихся диапазонов от корня до HEAD**. Повторно запросили каждый compare: все +N/−0, сумма 939 совпала с общим [compare корень→HEAD](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/627cf60c93f4fab36eb789314014500aaf6faafe...64060ffc3f1180cd02525522b329ea6f6d5f441a) +939/−0. Плюс корневой коммит = **940 достижимых коммитов**. Это сверка покрытия по существующему журналу и individual diff, не повторная проверка каждого из 940 в этом запуске. Чисто документационные разрывы 7ccf582→f17574e (1) и 29d9c0b→64060ff (8) проверены отдельно: 9/9 individual diff, только MD/CSV. 2 отсутствующих patch корневых стартовых файлов у 8bf46ca — перенос в тематические журналы уже доказан (219 фрагментов, 147 точных повторов). Не включать свои исследовательские коммиты в счёт, не включать отдельные невошедшие ветки.

| Диапазон (нижняя граница исключена) | +N |
|---|---:|
| [627cf60 → 5f01ad5](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/627cf60c93f4fab36eb789314014500aaf6faafe...5f01ad53849a0ae2ab5470ccbc498e0d85c512be) | 7 |
| [5f01ad5 → 8de3dae](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/5f01ad53849a0ae2ab5470ccbc498e0d85c512be...8de3daea73d8eb8e229fdc8c7c9bed97c89e397f) | 28 |
| [8de3dae → 7ee1808](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/8de3daea73d8eb8e229fdc8c7c9bed97c89e397f...7ee18088086df56cdaef2090b62f7c268f19cfed) | 24 |
| [7ee1808 → d343a0e](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/7ee18088086df56cdaef2090b62f7c268f19cfed...d343a0ed7224400ab9dc7bc746264a1874f4d95d) | 13 |
| [d343a0e → fc003aa](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/d343a0ed7224400ab9dc7bc746264a1874f4d95d...fc003aa272b7f8833c1c63b500669020eaac9996) | 11 |
| [fc003aa → fe01a80](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/fc003aa272b7f8833c1c63b500669020eaac9996...fe01a8091b40a19b54f1b4248790fe12f1347b81) | 14 |
| [fe01a80 → 73dbc2f](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/fe01a8091b40a19b54f1b4248790fe12f1347b81...73dbc2ffcd282c5f25f4858bf70e8927deb5a47e) | 30 |
| [73dbc2f → 6f6c707](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/73dbc2ffcd282c5f25f4858bf70e8927deb5a47e...6f6c707b396e030760bb4672261b1494445a01da) | 30 |
| [6f6c707 → b79d1f5](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/6f6c707b396e030760bb4672261b1494445a01da...b79d1f5a84320c234b574f769bcef77edacdc68a) | 30 |
| [b79d1f5 → 45ccca9](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/b79d1f5a84320c234b574f769bcef77edacdc68a...45ccca9631041177e70ed4622784a2d275d9c772) | 30 |
| [45ccca9 → 68c48ad](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/45ccca9631041177e70ed4622784a2d275d9c772...68c48adfbf7a56c36b49350f39ddce4f1fa577f8) | 30 |
| [68c48ad → eef0b5e](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/68c48adfbf7a56c36b49350f39ddce4f1fa577f8...eef0b5e62b4d199fb63264f1977b8258f0218cca) | 30 |
| [eef0b5e → 7a37f2f](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/eef0b5e62b4d199fb63264f1977b8258f0218cca...7a37f2faa80f7e36bb2577068e0ff7ee4febfe46) | 30 |
| [7a37f2f → 4d5245e](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/7a37f2faa80f7e36bb2577068e0ff7ee4febfe46...4d5245eb80a49000e1a15dd84f2940411bbfc6ee) | 30 |
| [4d5245e → eb1d7b2](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/4d5245eb80a49000e1a15dd84f2940411bbfc6ee...eb1d7b2640907f5fc581a9517a78f9c50f1259d4) | 30 |
| [eb1d7b2 → 0b95a6b](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/eb1d7b2640907f5fc581a9517a78f9c50f1259d4...0b95a6b90cb94826afc4a2aa78415a3bf621b1fa) | 1 |
| [0b95a6b → 07291da](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa...07291da77ab6b101d04a00f33e878655913733eb) | 8 |
| [07291da → 3fd9946](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/07291da77ab6b101d04a00f33e878655913733eb...3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350) | 15 |
| [3fd9946 → 2b86b3a](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350...2b86b3aa5d1030475954fa93727572d75896ac71) | 15 |
| [2b86b3a → ba3d2b7](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/2b86b3aa5d1030475954fa93727572d75896ac71...ba3d2b78a3e13e344cf2cd60970d171ee0d38338) | 24 |
| [ba3d2b7 → 4b76fdb](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/ba3d2b78a3e13e344cf2cd60970d171ee0d38338...4b76fdbf579a9827de96360373b6301faa00f19d) | 27 |
| [4b76fdb → f024012](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/4b76fdbf579a9827de96360373b6301faa00f19d...f024012d3113e2cc41df969e59b9904ddb4e5988) | 19 |
| [f024012 → 319206c](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/f024012d3113e2cc41df969e59b9904ddb4e5988...319206c8da8bb572bee37b81c47a232694eb4733) | 29 |
| [319206c → e113f88](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/319206c8da8bb572bee37b81c47a232694eb4733...e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae) | 24 |
| [e113f88 → 7ccf582](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae...7ccf58265ebe2ccbf14821ec79c2ff32fe30504b) | 80 |
| [7ccf582 → f17574e](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/7ccf58265ebe2ccbf14821ec79c2ff32fe30504b...f17574e332552d987fc719f8d73216d72ed8317b) | 1 |
| [f17574e → e771adc](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/f17574e332552d987fc719f8d73216d72ed8317b...e771adc92e34198992a7f24a13e280c3f955776f) | 10 |
| [e771adc → 68e5568](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/e771adc92e34198992a7f24a13e280c3f955776f...68e5568e0dccc5dbcce66cfb37a36407de839609) | 11 |
| [68e5568 → d883052](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/68e5568e0dccc5dbcce66cfb37a36407de839609...d8830527ec6805d8589db6b920be611e08d8e12d) | 145 |
| [d883052 → f7be5cc](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/d8830527ec6805d8589db6b920be611e08d8e12d...f7be5ccb9e8118b2f348549730193599cb8951e9) | 114 |
| [f7be5cc → 29d9c0b](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/f7be5ccb9e8118b2f348549730193599cb8951e9...29d9c0b087e23728b67ff4f31d83354a255c71d4) | 41 |
| [29d9c0b → 64060ff](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/29d9c0b087e23728b67ff4f31d83354a255c71d4...64060ffc3f1180cd02525522b329ea6f6d5f441a) | 8 |
| Итого без корня | 939 |

Исторический проход **завершён**, техническая точка 29d9c0b сохранена отдельно от фактического рабочего HEAD 64060ff. Далее периодически проверять новые рабочие коммиты; при отсутствии изменений не создавать пустые коммиты. Продолжающиеся инженерные ограничения см. [испытания](../16-validation.md), [CTRL-216-01](../control-breakers.md#ctrl-216-01--выход-за-границы-output_wire), [П11М](recovery-r5-pantograph-origin.md). Реальное оборудование и поздние варианты — отдельная справочная ветвь, не реализация. Приёмка 9/63, runtime NOT_RUN. Рабочий код, XML, R5, ветки других разработчиков не изменялись.
