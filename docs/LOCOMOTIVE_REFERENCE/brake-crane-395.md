# Кран машиниста №395
[← Тормоза](06-brakes.md) · [Пневматика](05-pneumatics.md)
DOC-01b5c — SOURCE_REVIEWED. База 683ebcb0fe0ea54d84769b42c40285a1ec8d6fb0. [Init](../../vl80s/src/vl80s-init-brakes-control.cpp), [Step](../../vl80s/src/vl80s-step-brakes-control.cpp).
[RRS source](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/krm395/src/krm395.cpp), [XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/krm395.xml).
## Наглядный расчёт

![Сравнение Va, V, VI по разрядке УР](charts/pneumatics/crane395-equalizing-reservoir.svg)

График показывает отдельные значения скорости разрядки УР при `e = 0,5 МПа`; это не кривая давления ТМ во времени. [Изменить давление в стенде](interactive/pneumatics.html).

## Положения
| Индекс | Положение | Действие | Alt+ |
|---:|---|---|---:|
|0|I|Зарядка|1|
|1|II|Поездное|2|
|2|III|Перекрыша без питания|3|
|3|IV|Перекрыша с питанием|4|
|4|Va|Замедленное торможение|5|
|5|V|Служебное|6|
|6|VI|Экстренное|7|
Модуль krm395, конфигурация krm395. Начальное значение заголовка VL80s=6, init передаёт 6-1=5 (V), фактические переопределения проверить. Конструктор модуля II. Setter отклоняет индексы вне диапазона. Semicolon уменьшает, Quote увеличивает с таймером .3 с. is_hold=III||IV, is_brake=Va||V||VI.
## Параметры XML
Ver=.02 м³; k_leak=1e-6; k_charge=.0009; k_stab=3.3e-6; k_Va=.0001; k_V=.001; k_VI=.0015; A=.8; K_charge=.1; K_pulse_II=2; K_feed=.04; K_atm=.015; K_VI=.08; Kv_in=Kv_out=3; Kv_2=300000; Kv_5=2. Order1, SubStepNum1, Euler. Зарядное p0 задаётся базовым классом/инициализацией, не этим XML.
## Уравнения
Обозначения: e=pER, f=pFL, b=pBP, x_j=1 для выбранного положения, иначе 0; pf=max(0,x), hs_p — функция ядра.
Qleak=-k_leak*e; QchargeER=xI*k_charge*(f-e); QtrainER=xII*clamp(p0-e,0,k_charge)*(f-e); Qstab=-xII*clamp(e,0,k_stab); QbrakeER=-(xVa*k_Va+xV*k_V+xVI*k_VI)*e.
add=hs_p(f-p0)*xII*pf(p0-e)*K_pulse_II; s1=A*(e+add-b); z=xII+xIV+xVa+xV.
QchargeBP=xI*K_charge*(f-b); QtrainBP=z*clamp(s1,0,K_feed)*(f-b); QbrakeBP=z*clamp(s1,-K_atm,0)*b; QemergBP=-K_VI*b*xVI.
QFL=-QchargeER-QtrainER-QchargeBP-QtrainBP; QBP=QchargeBP+QtrainBP+QbrakeBP+QemergBP; QER=Qleak+QchargeER+QtrainER+Qstab+QbrakeER. Передаётся базовому BrakeCrane. При III QBP=0, при IV работает уравнительный поршень. Стабилизатор действует во II и ниже p0, компенсируется подпиткой. При e=.5 МПа начальная скорость разрядки УР Va=.002525, V=.025025, VI=.037525 МПа/с при dp=QER/Ver. Не темп разрядки всей ТМ.
```mermaid
graph TD
 GR[ГР] --> UBT[УБТ367]
 UBT --> K[Кран395]
 K --> ER[УР20л]
 ER --> P[Уравнительный поршень]
 P --> K
 K --> UBT
 UBT --> BP[ТМ]
 K --> ATM[Атмосфера]
```
## Интеграция
УБТ получает давления ГР/ТМ/ТЦ и потоки кранов предыдущего шага, затем step. 395 получает давления со стороны УБТ. При IOControl клавиатура отключена; иначе активный CS_BRAKE_CRANE приводится к int и передаётся setter, иначе клавиатура. Потоки 395 используются УБТ на следующем шаге. Звук стабилизатора Kv_2*nf(Qstab), разрядки УР Kv_5*cbrt(nf(QbrakeER)), ТМ Kv_in/out*cbrt(pf/nf(QBP)); звук зарядки УР отключён.
## OPEN
BR395-01: проверить фактический SDK, базовый BrakeCrane, p0 и init.
BR395-02: проверить конечность/диапазон аналогового входа до преобразования double→int; дробные значения сейчас усекаются.
BR395-03: проверить задержку сопряжения УБТ, ЭПК и ТМ, устойчивость и баланс.
BR395-04: заводские темпы зарядки, сверхзарядки, разрядки и точность стабилизатора требуют испытаний.
BR395-05: обратный поток при f<e или f<b не ограничен в соответствующих формулах; проверить физическую схему.
Код не изменён; динамические испытания OPEN.
