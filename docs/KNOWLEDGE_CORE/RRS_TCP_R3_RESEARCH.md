# RRS TCP — октябрьское исследование R3 (исторический эталон)

**Источник:** Library `RRS_VL80S_R3_REPORT.md`, 2026-10-12, 217 строк. Историческая проверка upstream `maisvendoo/RRS@12bcc7490eab0010a8eb8355dcb4a839cf3b167b`. Это не гарантия совместимости с более новыми коммитами RRS/ЭП1М.

## Подтверждено октябрьским исследованием
- Существующий Python-кодек R3: `37/37 unittest PASS`; 8 литеральных векторов, self-test; происхождение пяти upstream-файлов проверено Git blob SHA-1.
- Протокол: Big Endian, `uint32 total_packet_length` (полная длина, включая само поле), `uint8 StructureType`, `uint8 is_compression`, `uint32 payload_length`, далее payload. Несжатая оболочка 10 байт.
- `Type=30` CONTROL: `int32 vehicle, int32 cab, uint16 ControlID, binary64 value, int8 priority`; payload 19, полный пакет 29 байт.
- `Type=40` GET SIGNALS: `int32 vehicle, int8 compression_allowed`; payload 5, полный пакет 15 байт.
- `Type=41` FEEDBACK: `int32 vehicle, uint32 count, count × binary64`; payload 8+8N, полный пакет 18+8N байт.
- `Type=42` PRIORITY: `int32 vehicle, int8 priority`; payload 5, полный пакет 15 байт.
- Хотя значение модели C++ `float`, Qt QDataStream в исследованной ревизии пишет его как 8-байтовое double (DoublePrecision). При кодировании float32 → binary64 важно воспроизводить округление float32 до расширения.

## Примеры из отчёта R3, НЕ дампы реального Qt/RRS
```text
GET vehicle=7, compression_allowed=0:
0000000f2800000000050000000700
CONTROL vehicle=7, cab=0, ID=129, value=3.0, priority=1:
0000001d1e000000001300000007000000000081400800000000000001
CONTROL vehicle=7, cab=1, ID=187, float(0.1), priority=1:
0000001d1e0000000013000000070000000100bb3fb99999a000000001
FEEDBACK vehicle=7, count=3, values=1.0/2.0/3.5:
0000002a29000000002000000007000000033ff00000000000004000000000000000400c000000000000
```

## Исторически обнаруженное ограничение / потенциальная серверная ошибка
В изученном `network/src/tcp-server.cpp` сервер использовал `net_data.serialize(compression_allowed == 0)`, тогда как аргумент serialize означал разрешение сжатия. Это потенциально инвертирует смысл запроса; для payload >250 байт ответ мог сжиматься при запросе без сжатия. **Это результат анализа старой ревизии, а не доказательство дефекта сегодняшнего сервера**. Требуется новая проверка исходников и runtime. Кодек R3 сжатые кадры отклонял.

## Что НЕ проверено
- Настоящий Qt-производитель и сравнение его байтов с golden vectors: NOT RUN.
- Сборка C++ приложения/WT32: NOT RUN.
- Рабочий сервер RRS и натурное взаимодействие: NOT RUN.
- Миграция кабин, ControlID 187 и лампы ТД: runtime NOT RUN.
- TCP assembly/reconnect/timeout в кодеке: вне его ответственности.

## Следующий воспроизводимый эксперимент
Сравнить бинарные байты на Qt QDataStream с октябрьскими векторами (float(0.1), feedback 1/2/3.5). Проверить серверный флаг сжатия на актуальной ревизии, затем отдельно запустить настоящий TCP обмен с ЭП1М и WT32.

## Источники upstream ревизии R3
- [network-data-types.h](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/network/include/network-data-types.h)
- [network-data-types.cpp](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/network/src/network-data-types.cpp)
- [tcp-server.cpp](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/network/src/tcp-server.cpp)
- [model.cpp](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/simulator/model/src/model.cpp)
- [control-priority.h](https://github.com/maisvendoo/RRS/blob/12bcc7490eab0010a8eb8355dcb4a839cf3b167b/common-headers/control-priority.h)

**Сохранить инвариант:** команды управления ≠ подтверждённое физическое состояние; некорректные/устаревшие измерения отображать с состоянием качества и возрастом, не подменять нулём.
