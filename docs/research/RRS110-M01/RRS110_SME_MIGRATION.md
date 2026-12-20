# RRS110-M01 — независимое исследование

Снимок ВЛ80С: `1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88`. Единственная целевая база RRS: `894087875ce9277236f5fa391154b148a6758da1` (v1.10.0-devel). ЭП1М: `471ff31e087970f61b6f76b828763c627ea53248` (devel-for-1.10.0). Дата 2026-12-20. STATIC = доказано чтением этих исходников; SYNTHETIC = проверен автономный формат; UNIT/LIVE/BUILD не присваиваются без соответствующего запуска. Результат не меняет производственный код, R5, master, WT32, физику, полномочия КЛУБ.

## Контракт
Источник [joint](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/joint-vl80-sme/src/joint-vl80-sme.cpp), [connector](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80-equipment/src/vl80-sme-connector.cpp), [transport](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80-equipment/include/vl80-sme-transport.h), [stepSME](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-step-sme.cpp#L42), [init](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-init-sme.cpp). У каждой секции forward/backward connector, отдельный локальный Joint, а не сетевой протокол. Внешний TCP обращается к отдельной ПЕ; не транслирует SME пакеты.

| Поле | Правило |
|---|---|
| SME_OUTPUT_REF_STATE | connect +1, disconnect -1, иначе 0; импульс сохраняется один step, флаг сбрасывается |
| SME_INPUT_IS_CONNECTED | 1 только в соединённом Joint; isConnected дополнительно проверяет is_linked |
| 32 symmetric fields | двусторонний обмен по одинаковому ID, включая RT pair port/ACK/session |
| E15/E35/E37/E30 | одинаковые линии out→in |
| E16/E17, E27/E28 | перекрёстное соответствие; знак разворота проверять монтажом |
| Disconnected | все входы начиная SME_NUM_SECTIONS до NUM_VL80_SME_SIGNALS очищаются |
| NUM_SECTIONS | local count = opposite connected count +1; joint допускает 0 на startup, целые 0..3 на сторону, sum<=4 |
| TTL | число переходов, не время; reject конфликт двух источников, не отражать принятую команду обратно |
| RT | rear-to-rear pair flag, local command session/ACK; не гарантирует физическую пару, freshness, отсутствие stale frozen |
| Classic EPK | остаётся единственным источником безопасности; КЛУБ только shadow |

## Миграция legacy
sme_fwd/bwd setControl(&pressed_keys,&control_signals) — две строки 93/95. Старые Shift+Minus/Equals connect, Ctrl disconnect. Предложение новый common Switcher 0=disconnect,1=no action,2=connect, default 1; обработка edge/neutral должна обеспечить ровно одну команду до шага connector. Не копировать PneumoHose setExternalState: его 0/2 ещё управляют фиксатором рукава. Для SME только прямые connect/disconnect; удержание не должно переустанавливать связь после противоположной команды/разрыва. Решение о новых ID — M01-I03. Добавить отдельный device/Joint тест команд и neutral. Сохранять stepSME порядок; если планируется перенести команды в stepControls, проверить не сбрасывается ли импульс до фактического шага Joint. Не менять TTL, тракцию, РТ-замещение, session logic в техническом этапе.

## Приёмка schedule
| Сценарий | Требуется |
|---|---|
| 1 / 2 / 3 / 4 секции | число секций стабилизируется, correct port direction; excess count rejected (если поддержан такой состав) |
| rear-rear, rear-front, reversed | тяга/aux через правильный порт; РТ только разрешённая пара; недопустимое соединение не даёт authority |
| connect/disconnect одновременные | disconnect выигрывает; проверить 0 на входе после actual joint step |
| конкуренция реверсных рукояток | conflict → отсутствие маршрута; без захвата по одному TTL |
| задержка одной секции / порядок Joint-Device | логировать t/step, prev/next, direction, packet, source; определить 0/1-step latency, отсутствие отражения |
| disconnect→reconnect, restart и frozen packet | проверить stale session, latch пневмозамещения, no unintended release; не считать ACK физическим торможением |
| РТ и тяга | классические блокировки сохранены; test existing transport, RT substitution; реальные pressure/brake observations отдельно |
 
Standalone transport CI из предыдущих этапов PASS не доказывает расписание ядра. Новый M01 тест натурного scheduler НЕ выполнен. При обнаружении safety-related противоречия — отдельный Medium/High, не давать Instant свободу исправлять алгоритм вслепую.
