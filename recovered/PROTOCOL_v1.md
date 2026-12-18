# RA3 BLOK Web — Telemetry v1

## Цель

Не передавать видеопоток с Qt-дисплея, а передавать только телеметрию.
Планшет самостоятельно рисует БЛОК через HTML/SVG/JavaScript.

## Частота

Базовая: 10 Гц (100 мс), как штатный `cfg/vehicles/ra3-head/BLOK/main.xml`.

## Поля v1

```json
{
  "type": "blok",
  "version": 1,
  "seq": 1000,

  "displayOn": true,

  "speed": 87.4,
  "acceleration": 0.18,
  "currentLimit": 90,
  "nextLimit": 60,
  "nextLimitDistance": 830.0,

  "pressureTM": 0.51,
  "pressureUR": 0.49,
  "pressureTC": 0.14,

  "reverser": 1,
  "vigilance": false,

  "railwayCoordinate": 125.340,
  "stationIndex": 14,
  "stationName": "ТЕМРЮК",

  "alsnCode": 3,
  "alsnFrequency": 25.0,

  "nextSignalLiter": "Н1",
  "nextSignalDistance": 1250.0
}
```

## Источники в RA3

- `displayOn` -> `blok->isDisplayON()`
- `speed` -> `blok->getVelocityKmh()`
- `acceleration` -> `blok->getAcceleration()`
- `currentLimit` -> `blok->getCurrentSpeedLimit()`
- `nextLimit` -> `blok->getNextSpeedLimit()`
- `nextLimitDistance` -> `speedmap_fwd->getNextLimitDistance()`
- `pressureTM` -> `brakepipe->getPressure()`
- `pressureUR` -> `kru->getERpressure()`
- `pressureTC` -> `brake_mech[TROLLEY_BWD]->getBCpressure()`
- `reverser` -> `hydro_trans->getReversState()`
- `vigilance` -> `blok->isCheckVigilanse()`
- `railwayCoordinate` -> `blok->getRailCoord()`
- `stationIndex` -> `blok->getStationIndex()`
- `alsnCode` -> `coil_ALSN_fwd->getCode()`
- `alsnFrequency` -> `coil_ALSN_fwd->getFrequency()`
- `nextSignalLiter` -> `coil_ALSN_fwd->getNextSignalLiter()`
- `nextSignalDistance` -> `coil_ALSN_fwd->getNextSignalDistance()`

## ALSN code

- 0 = NO_CODE -> белый
- 1 = RED_YELLOW -> КЖ
- 2 = YELLOW -> Ж
- 3 = GREEN -> З

## Не подменяем смысл полей

Пока не выводим как реальные данные:

- `distanceTargetSAUT` — в RA3 v4.0.0 полноценной САУТ-цели для этого дисплея не найдено;
- `signalTSKBM` — полноценная ТСКБМ в RA3 v4.0.0 не найдена;
- `coeffBraking` — в BLOK используется расчётное тормозное замедление 0.7 м/с²,
  но это не стоит автоматически выдавать за штатный «коэффициент торможения» экрана.

Для веб-версии введено отдельное поле `nextLimitDistance`, чтобы не путать
расстояние до ограничения скорости с расстоянием до светофора.
