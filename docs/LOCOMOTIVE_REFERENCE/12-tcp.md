# Штатный TCP RRS

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для закреплённых сетевых контрактов и старого probe. Полный обмен с текущим сервером, Viewer и внешним пультом NOT_RUN.

## Схема обмена с физическим пультом

![Команда, модель и обратная связь через штатный сервер RRS](diagrams/control/tcp-cockpit-flow.svg)

### Контракт 1.10.0-devel (SOURCE_REVIEWED, runtime NOT_RUN)

Сверен upstream `894087875ce9277236f5fa391154b148a6758da1`. [Полная актуализированная спецификация с примерами](../Сетевой-протокол-взаимодействия.md). В отличие от R3, Type 30 содержит обязательный uint32 params_count после value (длина 33+8N, а не 29); init — Type **39**, payload 20, кадр 30; Type 41 — 18+8count (для 2400: 19218 байт). C++ float в QDataStream передаётся binary64; см. [Qt](https://doc.qt.io/qt-6.8/qdatastream.html#setFloatingPointPrecision). Type 40: в [исходнике 1.10.0](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L399-L418) подтверждено инвертированное условие: 1 — несжатый ответ, 0 — разрешение попытки LZ4. Не распространять это на другие ревизии.

В старом Python-кодеке и C++ TCP probe отсутствует поле params_count. Это статическое несовпадение формата, живой обмен не проверен. Не считать старые контрольные векторы подтверждением 1.10.0. Существующий контракт R3 ниже сохраняется только как история.

### Контракт R3 (историческая проверенная ревизия)

База upstream: `maisvendoo/RRS@12bcc7490eab0010a8eb8355dcb4a839cf3b167b`. [Исследование R3](../KNOWLEDGE_CORE/RRS_TCP_R3_RESEARCH.md) · [Кодек и контрольные векторы](../../tools/rrs-wire-reference/README.md) · [Реестры ВЛ80С](cockpit-address-map.md).

Несжатая оболочка Big Endian: total_packet_length:uint32 (включает себя), StructureType:uint8, compression:uint8, payload_length:uint32, затем payload. Все многобайтовые поля Big Endian; значения float модели передаются binary64 в проверенной ревизии QDataStream. Округление float32 перед расширением существенно.

| Type | Payload | Полная длина без сжатия |
|---:|---|---:|
| 30 | vehicle:int32, cab:int32, ControlID:uint16, value:binary64, priority:int8 | 29 байт |
| 40 | vehicle:int32, compression_allowed:int8 | 15 байт |
| 41 | vehicle:int32, count:uint32, count × binary64 | 18 + 8×count байт |
| 42 | vehicle:int32, priority:int8 | 15 байт |

При count=1400 ответ 11218 байт; при 10 Гц — 112180 байт/с полезных RRS-кадров (без TCP/IP overhead). Это аналитический расчёт, не измеренный трафик. Запросы по одному в полёте, разбирать TCP по длине, не по границам recv. Проверять vehicle, count, пределы длины и финитность значений. Нельзя считать нулевой или устаревший сигнал достоверным состоянием.

**Существенное ограничение:** R3 обнаружил инверсию compression_allowed в сервере (`net_data.serialize(compression_allowed == 0)`); запрос без сжатия мог получить сжатый ответ. Условие также статически перепроверено в закреплённом 1.10.0-devel, см. выше. Не обходить дефект без проверки ревизии, не заявлять поддержку LZ4. Тесты кодека не являются live-проверкой.

### Владение и адресат

- Для ВЛ80С выбирать ведущую секцию (vehicle_idx с F9 после запуска, действует только в текущем сеансе). CAB1=0; общий слот 1 не является второй кабиной.
- По политике существующего [TCP probe](../../tools/rrs-vl80-tcp-probe/README.md) не присваивать всей секции HARDWARE при подключении; команды несут HARDWARE=1 для затронутых органов, при штатном завершении — сброс к FULL=2 через Type 42. Политика при аварийном обрыве, нескольких клиентах и смене ведущей секции OPEN.
- ControlID не совпадает с SignalID: фактические показания читать из feedback. Нативный ввод, СМЕ и защита остаются в модели RRS, новый сервер не нужен.

## Навигация по исходникам

- [docs/KNOWLEDGE_CORE/RRS_TCP_R3_RESEARCH.md](../../docs/KNOWLEDGE_CORE/RRS_TCP_R3_RESEARCH.md)
- [docs/KNOWLEDGE_CORE/VL80S_IO_CONTRACT_HISTORY.md](../../docs/KNOWLEDGE_CORE/VL80S_IO_CONTRACT_HISTORY.md)
- [tools/rrs-vl80-tcp-probe/CMakeLists.txt](../../tools/rrs-vl80-tcp-probe/CMakeLists.txt)
- [tools/rrs-vl80-tcp-probe/README.md](../../tools/rrs-vl80-tcp-probe/README.md)
- [tools/rrs-vl80-tcp-probe/feedback.h](../../tools/rrs-vl80-tcp-probe/feedback.h)
- [tools/rrs-vl80-tcp-probe/main.cpp](../../tools/rrs-vl80-tcp-probe/main.cpp)
- [tools/rrs-wire-reference/.gitkeep](../../tools/rrs-wire-reference/.gitkeep)
- [tools/rrs-wire-reference/README.md](../../tools/rrs-wire-reference/README.md)
- [tools/rrs-wire-reference/golden_vectors.json](../../tools/rrs-wire-reference/golden_vectors.json)
- [tools/rrs-wire-reference/rrs_uncompressed_codec.py](../../tools/rrs-wire-reference/rrs_uncompressed_codec.py)
- [tools/rrs-wire-reference/tests/.gitkeep](../../tools/rrs-wire-reference/tests/.gitkeep)
- [tools/rrs-wire-reference/tests/test_codec.py](../../tools/rrs-wire-reference/tests/test_codec.py)

## Карточки оборудования и алгоритмов

Старые инструменты R3 сохранены без изменения: [сверка пяти blob и 37 test_*](history/recovery-r1-r4.md#восстановление-исходных-интерфейсов-и-инструментов-перед-r1r4). Probe сигнализирует stale через 500 мс, lost через 2000 мс; это константы диагностического клиента, не гарантии доставки или фактический интервал модели. Полная динамика и совместимость 1.10.0 остаются OPEN.

[← Содержание](README.md)

## История технических решений

- [Нативные органы управления и I02 — этапы, результаты и прежние задачи](history/inputs.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Историческая проверка R3/R4 — контракты и журналы без live TCP](history/recovery-r1-r4.md). Историческая проверка не расширяет текущую приёмку.


[Раннее восстановление R5 и инженерной памяти](history/recovery-r5-import.md): сохранённые документы WT32/SessionCore, 75 исторических ControlID и октябрьский Type30 отделены от текущего контракта; 10 recovery cases не подтверждают новый runtime, копии R3 отличаются лишь финальным LF.

[Точная проверка feedback.h R5](history/recovery-r5-shield-headers.md#старый-tcp-probe-feedbackh): байты архивной и текущей копий совпадают; header 8 Б, count 1..65536, 8 Б/float Qt DoublePrecision, проверка expected vehicle, длины и finite. Это прежний диагностический клиент, не приёмка TCP 1.10.0.
