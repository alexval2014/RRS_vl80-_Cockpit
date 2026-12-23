# ОДЦЭ-5000/25Б

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

![Тепловой контур](diagrams/electrical/transformer-oil.svg)

![Сопротивление КЗ](charts/electrical/transformer-impedance.svg)

![Теплоотвод радиатора](charts/electrical/transformer-radiator.svg)

График радиатора показывает только UA·ΔT, без динамики восьми узлов и бака.

Статус: SOURCE_REVIEWED (API, XML и алгоритм по следующим подразделам; заводская сверка и динамические испытания OPEN). База: `abdfe235bdfbee63bd34b6e05487a55162e31fe2`.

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

## Электрический алгоритм — SOURCE_REVIEWED

[Реализация C++](../../vl80-equipment/src/vl80-trac-transformer.cpp), база 48903d8d5f5cb82d1a8195d40ad4fc4b5f786ca8.

1. preStep сбрасывает электрические состояния, берёт abs(U_primary); ниже MinLivePrimaryVoltage расчёт прекращается, звук выключен. Температуры сохраняются.
2. k = abs(U_primary)/NominalPrimaryVoltage; Uoc = Unom*k. Токи нагрузки ограничиваются снизу нулём.
3. Rreg определяется линейной интерполяцией по abs(Unom−638)/145 с ограничением 0..4 секции. Rsec = Rbase + Rreg; Rprim_ref = Rprim*(Unom/Uprim_nom)^2.
4. Z опорных точек = uk/100 * U / I_rated. Интерполируется абсолютное Z, а не процент uk. Ниже 203 В (кроме нуля) используется Z точки 203 В, выше 1218 В — последняя точка. X = sqrt(max(0,max(Z,Rref)^2−Rref^2)).
5. Температурный множитель меди m(T)=clamp(1+alpha*(T−Tref),0.5,2.5). R_eq = Rsec*m(Tsec)+Rprim_ref*m(Tprim); X не зависит от температуры. Z_eq=sqrt(R_eq²+X²).
6. Uload=max(0,Uoc−k*I*(R_eq*cosφ+X*sinφ)); P=Uload*I*cosφ; Q=Uload*I*sinφ; Qleak=I²X. cosφ ограничен 0..1. Это приближённая статическая модель, не расчёт мгновенной формы тока выпрямителя.
7. ОСН: нормальный ток ограничен ReserveOwnNeedsCurrent; при КЗ берётся максимум нормального и заданного аварийного тока, Uload/P/Qout=0, Qleak сохраняется. Это функциональная модель, не решение сети КЗ.

## Потери и первичный ток

Pcore=Pcore_nom*k^a; I0=I0_nom*k^b. Показатели a,b подбираются по двум точкам 25/29 кВ при загрузке конфигурации. Qmag=U*sqrt(max(0,I0²−(Pcore/U)²)). Медные потери каждой обмотки I²R(T), без повторного учёта приведённого первичного сопротивления. Pstray_nom=max(0,Ptotal_nom−Pcore_nom−Pcu_nom); Pstray=Pstray_nom*(sum(Uoc*I)/Snom)^2. Первичный ток вычисляется как sqrt(Pin²+Qin²)/U с тремя итерациями уточнения первичных медных потерь и заданным аварийным минимумом. КПД=Pout/(Pout+Ploss) при положительном знаменателе.

## Тепловой контур — SOURCE_REVIEWED

Восемь узлов: четыре обмотки, магнитопровод, нижний/объёмный слой масла, верхний слой, радиатор. Cмасла=масса*cp, распределяется по нормированным долям. Поток масла ограничен 0..120% номинала (верхняя граница не менее 1 м³/ч); массовый расход = объёмный*плотность/3600. МВ3/МВ4 дают по 0.5 номинального обдува при разрешённом воздушном тракте. UA радиатора=UAест+UAприн*доля обдува.

```mermaid
flowchart TD
 W[Четыре обмотки] --> T[Верхнее масло]
 C[Магнитопровод] --> T
 B[Объемное масло] --> T
 T --> R[Радиатор]
 R --> B
 T -->|Естественный теплообмен| B
 P[Тепло двигателя 4ТТ] --> B
 R --> A[Окружающая среда]
 B --> A
 T --> A
 F[МВ3 и МВ4] --> R
```

Qпровод=G*(T1−T2); Qперенос=mass_flow*cp*(Tupstream−Tnode). Три адвективных члена в сумме равны нулю. Добавочные потери распределяются между обмотками и сердечником; доли обмоток пропорциональны медным потерям (при нуле по 1/4). Тепло бака распределено 70% нижнему и 30% верхнему маслу. Интегратор явный Эйлер: T+=dt*(P−Q)/max(1,C); число подшагов ceil(dt/max(0.05,ThermalMaxSubstepS)). Температуры ограничиваются ambient−80..250 °C как численная защита, не уставка аппарата. Ограничение может нарушать энергетический баланс. Устойчивость интегратора, физика при нулевой позиции с ненулевым входным током, зависимость падения напряжения от k и действие температурных защит требуют проверки. Заводская сверка и runtime OPEN.
