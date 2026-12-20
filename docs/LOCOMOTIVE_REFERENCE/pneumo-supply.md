# Главные резервуары и питательная магистраль
[← Пневматика](05-pneumatics.md) · [Компрессоры](aux-fans-compressors.md)
DOC-01b5a — SOURCE_REVIEWED. База 0c590eb02430382917aab8132ff9c322437ebf36. [Параметры](../../vl80s/include/vl80s.h), [инициализация](../../vl80s/src/vl80s-init-pneumo-supply.cpp), [цикл](../../vl80s/src/vl80s-step-pneumo-supply.cpp).
Ядро: [Reservoir](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/reservoir.cpp), [PressureRegulator](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pressure-regulator.cpp), [XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/pressure-regulator.xml).
## Наглядная модель

![Схема пневмоснабжения](diagrams/pneumatics/supply-overview.svg)

![Пороги управления компрессором](charts/pneumatics/compressor-hysteresis.svg)

Это схематическое изображение порогов, а не временная осциллограмма. Точное граничное поведение `Hysteresis` ещё OPEN. [Интерактивный расчёт утечки](interactive/pneumatics.html).

## Объёмы на секцию
| Резервуар | м³ | k утечки |
|---|---:|---:|
| Главный |.9|1e-6|
| Запасной |.055|1e-6|
| Токоприёмника |.032|1e-6|
| Управления/ГВ |.150|1e-6|
Значения заголовка, не паспортная верификация. Reservoir: dp/dt=(Q-k*p)/V; давление MPa, согласованная размерность Q MPa*m³/s, не объём свободного воздуха. При Q=0 аналитически p=p0*exp(-k*t/V); для ГР постоянная времени 900000 с. В ODE нет явного ограничения p>=0.
## Регулятор
Min_pressure=.75, Max_pressure=.9 MPa, Order=0; Hysteresis(min,max,true), getState инвертирует состояние гистерезиса. Точные сравнения на границах проверить в Hysteresis. Команда МК = valid && master && compressor && местный тумблер 226 && regulator. Ubus предыдущего кадра. QMK=.02*max(0,.0077*omega-pGR). 
## Баланс
```mermaid
graph TD
 MK[МК] --> GR[ГР и ПМ]
 GR --> RU[Резервуар управления]
 GR --- F[Передний кран и рукав]
 GR --- B[Задний кран и рукав]
 GR --> UBT[УБТ]
 GR --> EPK[ЭПК]
 GR --> RD[Реле давления ТЦ]
```
Qpm_aux=.004*max(0,pGR-pRU). QGR=QMK+QUBT+QEPK+QRD+Qfront+Qback-Qpm_aux. Потоки потребителей знаковые, не менять знаки повторно. RU получает тот же Qpm_aux. Краны получают поток рукавов до интегрирования ГР; после интегрирования получают новое давление и обновляются, затем рукава получают давление/коэффициент крана и координату train_coord ± dir*(length/2-shift). Это дискретное сопряжение, не отдельная распределённая модель ПМ.
## OPEN
PN-SUP-01: проверить фактический SDK, начальные давления, уставки и объёмы по документации ВЛ80С.
PN-SUP-02: проверить баланс двух секций, разрыв рукавов, знаки потоков и задержку сопряжения.
PN-SUP-03: проверить неотрицательность давления при больших dt/расходах; не скрывать диагностические значения.
PN-SUP-04: утечка модели и производительность МК требуют калибровки, динамические испытания OPEN.
