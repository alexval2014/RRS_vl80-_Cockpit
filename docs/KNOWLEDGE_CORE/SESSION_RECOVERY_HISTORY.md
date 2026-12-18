# Историческая политика сессии и восстановления (6.15N.5–7)
Источник: Library RRS_VL80C-часть2(1).pdf. Исторические результаты, не повторная проверка текущего RRS.

- SessionCore: 10 Hz, один запрос в ожидании ответа, stale/lost policy.
- vehicle_idx относится к сессии; при restart сервера прежний индекс инвалидируется.
- InputSnapshot: dirty/reconnect resync; повторная передача только собственных физических органов.
- FeedbackStore: хранение обратной связи отдельно от команд; lamp/gauge outputs и fail modes.
- Digital: debounce/resync; Axis: calibration/deadband; Switcher: absolute validation.
- Physical map не хранит vehicle_idx и RRS wire ABI.
- NORMAL EXIT: исторически whole PE FULL → disconnect; NETWORK LOSS: STALE/LOST → reconnect → resync своих органов при действительной сессии; HARD POWER LOSS: отдельное explicit recovery при необходимости. Семантику PE FULL и приоритетов обязательно сверить с текущим upstream перед применением.
- Исторически подготовлены 10 recovery-тестов, включая Ethernet loss, power loss, reconnect, server restart, двухсекционный ВЛ80С.
- Не считать исторические тесты подтверждением актуальной прошивки. Не выдавать stale за текущие измерения; при перезапуске сервера заново определить адресат, не переиспользовать слепо старый индекс.
