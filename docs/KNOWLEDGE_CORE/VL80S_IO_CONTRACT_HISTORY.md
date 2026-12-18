# ВЛ80С — исторический контракт I/O (6.15F–6.15N.8)
Источник: Library, RRS_VL80C-часть2(1).pdf и RRS_VL80C-часть2.pdf, октябрь 2026. Результаты ниже сообщены в исторических отчётах, не повторно испытаны.

## Единый источник
6.15F: vl80-io-contract.json → vl80-controls.generated.h, vl80s-iocontroller.generated.xml, vl80_protocol_ids.h (WT32), vl80_pc_contract.json, CONTROL_FEEDBACK_MAP.md.
Исторически: 75 уникальных ControlID, 39 Viewer-configured controls, 29 low-ID feedback aliases, per-command HARDWARE policy, 10 Hz feedback, leading-section-only, session-scoped vehicle_idx.
SHA256 архива 6.15F: defd6f82aa6e403d85fc4c5157fc1660342d267776a4e0d262280f9231601f37.

## CabinBus (6.15N.8)
WT32 master → Driver Desk, Shield 223/224/225, Safety Node, Indicators, Service Node.
Исторические проверки: 75 уникальных controls распределены; 29 feedback entries классифицированы; физические выходы ограничены подтверждённой обратной связью; кодек input/output, heartbeat/snapshot, бюджет 8 байт Classical CAN; CabinBus не содержит session vehicle_idx и RRS wire ABI.
SHA256 архива: 895b31037327c1e7f2b49bfc7965ecc7abe4b6d69ff639482813831c46e763de.
Инвентаризация VL80_STAGE6_15N_8_CABIN_IO_INVENTORY.xlsx, SHA256 4cbcde13f1db905535d15df68ba69120b5fd63929381425227d63c7c71580ddc.
Архив и XLSX пока не извлечены; индивидуальные строки ID не реконструировать из агрегатов.

## Требования к следующей сверке
ControlID: уникальность, тип, диапазон, initial state, cab index, mechanical interlocks, ObjectName, consumer, feedback.
SignalID: symbol, name, unit, range, source, consumers, status. Проверить дубли, выходы за массив, инициализацию, magic indexes, command echoes. Не перенумеровывать исторические high-range OUT/fault/thermal без обоснования.
R1: ID187 добавлен в активную конфигурацию; R2: удалено лишнее присваивание SIG_LIGHT_TD из старого комментария, действующая формула ЛК/РП сохранена (см. history/RRS_VL80S_R3_REPORT.md). Это не доказательство работы в текущей ветке.
