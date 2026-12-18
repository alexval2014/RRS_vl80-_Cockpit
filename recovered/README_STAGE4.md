# Этап 4 — нормализованный OUT-слой ВЛ80С

## Архитектура

Сохраняются три независимых пространства данных:

1. `control_inputs[100..149]` — команды В локомотив;
2. legacy `analogSignal[0..300]` — старая 3D-анимация/звук;
3. normalized `analogSignal[400..495]` — данные ИЗ локомотива наружу.

`301..399` оставлены свободными для дальнейшего роста legacy-модели.

## Почему отдельный OUT

Старые сигналы масштабированы под конкретную 3D-анимацию:
например НМ сейчас выдаётся как `pressure / 1.6`, а КМ-84 — через
анимационную нормализацию.

Новый OUT возвращает физические/семантические значения без таких преобразований.

## Единицы

- скорость: signed м/с и отдельная абсолютная км/ч;
- давление: МПа;
- высота: м;
- напряжение: В;
- частота: Гц;
- bool: 0.0/1.0;
- дискретные позиции: integer, переданный как float.

## Что уже доступно

- скорость;
- НМ/ПМ, ТМ, УР, ТЦ обеих тележек;
- дополнительные резервуары и магистрали;
- фактические позиции КМ-84;
- УБТ, комбинированный кран, 395, 254;
- фактические положения тумблеров щитков 223/224/225/227;
- высота, контакт, напряжение, частота и давление привода токоприёмника.

## Важно

Положение тумблера и фактическое состояние механизма — не одно и то же.
Например OUT вентилятора на этом этапе означает положение органа управления.
Фактические обороты/готовность мотор-вентилятора появятся после достройки
самого механизма.

## Что не выдумываем

Пока не добавлены:
- фактическое состояние ГВ;
- реальная готовность ФР;
- обороты мотор-вентиляторов;
- токи/напряжения ТЭД;
- позиция ЭКГ;
- АЛСН/ЭПК/УКБМ.

Эти данные появятся только после восстановления соответствующей физики.

## Транспорт

`stepSignalsOutput()` вызывает `stepNormalizedOutput()`, после чего значения
находятся в стандартном `Vehicle::analogSignal`. RRS уже включает этот массив
в feedback-поток к viewer, поэтому новый сетевой поток внутри модели не нужен.

## Применение

После этапов 2 и 3:

`python apply_stage4_output.py D:\path\to\vl80`

Проверка:

`python check_stage4_output.py D:\path\to\vl80`

## Основные OUT ID

| ID | Имя | Тип | Единица | Диапазон | Смысл |
|---:|---|---|---|---|---|
| 400 | OUT_VL80_SPEED_MPS_SIGNED | float | m/s | signed | Скорость кузова со знаком |
| 401 | OUT_VL80_SPEED_KMH | float | km/h | 0+ | Абсолютная скорость |
| 410 | OUT_VL80_PRESSURE_FL_MPA | float | MPa | 0+ | Главные резервуары / ПМ |
| 411 | OUT_VL80_PRESSURE_BP_MPA | float | MPa | 0+ | Тормозная магистраль |
| 412 | OUT_VL80_PRESSURE_ER_MPA | float | MPa | 0+ | Уравнительный резервуар |
| 413 | OUT_VL80_PRESSURE_BC_FWD_MPA | float | MPa | 0+ | ТЦ передней тележки |
| 414 | OUT_VL80_PRESSURE_BC_BWD_MPA | float | MPa | 0+ | ТЦ задней тележки |
| 415 | OUT_VL80_PRESSURE_SUPPLY_MPA | float | MPa | 0+ | Запасный резервуар |
| 416 | OUT_VL80_PRESSURE_IMPULSE_MPA | float | MPa | 0+ | Импульсная магистраль |
| 417 | OUT_VL80_PRESSURE_PANT_RES_MPA | float | MPa | 0+ | Резервуар токоприёмника |
| 418 | OUT_VL80_PRESSURE_GV_RES_MPA | float | MPa | 0+ | Резервуар ГВ |
| 419 | OUT_VL80_PRESSURE_BC_LINE_MPA | float | MPa | 0+ | Магистраль ТЦ |
| 420 | OUT_VL80_KM_REVERS_HANDLE_INSERTED | bool-as-float | - | 0/1 | Реверсивная рукоятка вставлена |
| 421 | OUT_VL80_KM_REVERS_POSITION | enum-as-float | - | 0..5 | ППН,0,ППВ,ОП1,ОП2,ОП3 |
| 422 | OUT_VL80_KM_MAIN_POSITION | enum-as-float | - | 0..7 | БВ,0,АВ,РВ,ФВ,ФП,РП,АП |
| 423 | OUT_VL80_KM_BRAKE_POSITION | enum-as-float | - | 0..3 | 0,П,ПТ,Т |
| 424 | OUT_VL80_KM_BRAKE_T_LEVEL | float | relative | 0..1 | Положение внутри сектора Т |
| 425 | OUT_VL80_KM_BRAKE_SHAFT_ANGLE_DEG | float | deg | 0+ | Фактический угол тормозного вала |
| 426 | OUT_VL80_BRAKE_LOCK_HANDLE_INSERTED | bool-as-float | - | 0/1 | Рукоятка УБТ установлена |
| 427 | OUT_VL80_BRAKE_LOCK_STATE_ON | bool-as-float | - | 0/1 | УБТ включена |
| 428 | OUT_VL80_COMBINE_CRANE_POSITION | enum-as-float | - | -1/0/1 | Двойная тяга/поездное/экстренное |
| 429 | OUT_VL80_KRM395_POSITION | enum-as-float | - | 0..6 | I,II,III,IV,Va,V,VI |
| 430 | OUT_VL80_KVT254_POSITION | float | relative | 0..1 | Положение 254 |
| 431 | OUT_VL80_KVT254_HANDLE_SHIFT | float | relative | device | Вертикальный ход рукоятки 254 |
| 490 | OUT_VL80_PANT_RELATIVE_HEIGHT | float | relative | 0..1 | Относительная высота токоприёмника |
| 491 | OUT_VL80_PANT_HEIGHT_M | float | m | physical | Высота полоза |
| 492 | OUT_VL80_PANT_CONTACT | bool-as-float | - | 0/1 | Контакт с проводом |
| 493 | OUT_VL80_PANT_LINE_VOLTAGE_V | float | V | 0+ | Напряжение на токоприёмнике |
| 494 | OUT_VL80_PANT_LINE_FREQUENCY_HZ | float | Hz | 0+ | Частота |
| 495 | OUT_VL80_PANT_DRIVE_PRESSURE_MPA | float | MPa | 0+ | Давление пневмопривода |
