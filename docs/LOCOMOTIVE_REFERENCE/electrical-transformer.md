# ОДЦЭ-5000/25Б

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

Статус: SOURCE_REVIEWED (API и XML; реализация формул и заводские первоисточники OPEN). База: `abdfe235bdfbee63bd34b6e05487a55162e31fe2`.

Две тяговые ветви, ОСН, потери, тепловые узлы обмоток, магнитопровода и масла. Входы: первичное напряжение, ЭДС от ЭКГ, токи предыдущего шага, нагрузка ОСН, признаки КЗ, подача масла и обдув. Выходы: напряжения ветвей, первичный ток, потери, КПД, температуры, расход масла. Тепловой шаг отдельно после вспомогательных машин.

[Заголовок класса](../../vl80-equipment/include/vl80-trac-transformer.h) · [Конфигурация](../../cfg/vehicles/vl80s/trac-transformer-vl80s.xml)

## Параметры текущей модели

| XML | Значение |
|---|---:|
| `NominalPrimaryVoltage` | 25000.0 |
| `RatedPrimaryPowerKVA` | 4485.0 |
| `RatedPrimaryCurrent` | 179.4 |
| `TractionFullVoltage` | 1218.0 |
| `TractionBaseVoltage` | 638.0 |
| `RegulationSectionVoltage` | 145.0 |
| `RatedTractionCurrent` | 1750.0 |
| `HourlyTractionCurrent` | 1840.0 |
| `OwnNeedsVoltage` | 406.0 |
| `RatedOwnNeedsCurrent` | 550.0 |
| `ReserveOwnNeedsCurrent` | 1000.0 |
| `PrimaryResistanceOhm` | 0.73000 |
| `TractionBaseResistanceOhm` | 0.00175 |
| `RegulationResistance1Ohm` | 0.00075 |
| `RegulationResistance2Ohm` | 0.00140 |
| `RegulationResistance3Ohm` | 0.00205 |
| `RegulationResistance4Ohm` | 0.00260 |
| `OwnNeedsResistanceOhm` | 0.00340 |
| `TractionUk203Percent` | 49.3 |
| `TractionUk348Percent` | 22.4 |
| `TractionUk493Percent` | 12.6 |
| `TractionUk638Percent` | 8.3 |
| `TractionUk783Percent` | 6.9 |
| `TractionUk928Percent` | 7.2 |
| `TractionUk1073Percent` | 7.8 |
| `TractionUk1218Percent` | 8.7 |
| `OwnNeedsUkPercent` | 2.7 |
| `CoreLossNominalW` | 7000.0 |
| `CoreLoss29kVW` | 11000.0 |
| `NoLoadCurrentPercent25kV` | 2.6 |
| `NoLoadCurrentPercent29kV` | 4.0 |
| `TotalLossNominalW` | 83000.0 |
| `TractionPowerFactor` | 0.90 |
| `OwnNeedsPowerFactor` | 0.79 |
| `MinLivePrimaryVoltage` | 1000.0 |
| `OilMassKg` | 1300.0 |
| `ActivePartMassKg` | 5100.0 |
| `TotalTransformerMassKg` | 8000.0 |
| `NominalOilFlowM3h` | 63.0 |
| `NominalRadiatorAirflowM3Min` | 330.0 |
| `WindingResistanceReferenceC` | 15.0 |
| `CopperAlphaPerK` | 0.00393 |
| `OilContinuousLimitC` | 85.0 |
| `OilShorttimeLimitC` | 95.0 |
| `InitialTransformerTemperatureC` | 20.0 |
| `AmbientTemperatureC` | 20.0 |
| `OilDensityKgM3` | 850.0 |
| `OilCpJkgK` | 1900.0 |
| `PrimaryWindingHeatCapacityJPerK` | 420000.0 |
| `TractionLeftHeatCapacityJPerK` | 360000.0 |
| `TractionRightHeatCapacityJPerK` | 360000.0 |
| `OwnNeedsHeatCapacityJPerK` | 120000.0 |
| `CoreHeatCapacityJPerK` | 1450000.0 |
| `OilBulkFraction` | 0.65 |
| `OilTopFraction` | 0.20 |
| `OilRadiatorFraction` | 0.15 |
| `PrimaryToOilConductanceWPerK` | 950.0 |
| `TractionToOilConductanceWPerK` | 800.0 |
| `OwnNeedsToOilConductanceWPerK` | 240.0 |
| `CoreToOilConductanceWPerK` | 520.0 |
| `BulkTopNaturalConductanceWPerK` | 450.0 |
| `TankNaturalUAWPerK` | 120.0 |
| `RadiatorNaturalUAWPerK` | 70.0 |
| `RadiatorForcedUAWPerK` | 1750.0 |
| `StrayToWindingsFraction` | 0.50 |
| `ThermalMaxSubstepS` | 0.50 |

Числа извлечены из XML; маркировка SOURCE в конфигурации не заменяет проверку первичного руководства. MODEL/CALIBRATION — инженерные параметры, не паспортные. Полная сборка и испытания аппарата OPEN.
