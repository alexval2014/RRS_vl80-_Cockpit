# Исполнительное тормозное оборудование
[← Тормоза](06-brakes.md)
DOC-01b5f1 — SOURCE_REVIEWED. База 613d1205ceead0df4780dae130730eb13758baba.
[Init](../../vl80s/src/vl80s-init-brakes-equipment.cpp), [Step](../../vl80s/src/vl80s-step-brakes-equipment.cpp), [начальные давления](../../vl80s/src/vl80s-init-brake-devices.cpp), [управление](../../vl80s/src/vl80s-step-brakes-control.cpp).
## Схема
```mermaid
graph TD
 BP[ТМ] --> VR[ВР483]
 ZR[ЗР55л] --- VR
 VR --> IL[ИМ]
 IL --> K254[254]
 K254 --> UBT[367]
 UBT --> SPL[Разветвитель ТЦ]
 SPL --> F[Передняя тележка]
 SPL --> RD[РД304]
 GR[ГР] --> RD
 RD --> B[Задняя тележка]
 F --> Q12[Моменты Q_r 1 и 2]
 B --> Q34[Моменты Q_r 3 и 4]
```
## Рычажная передача
[BrakeMech](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/brake-mech.cpp), [передняя XML](../../cfg/vehicles/vl80s/brake-mech-fwd.xml), [задняя XML](../../cfg/vehicles/vl80s/brake-mech-bwd.xml).
Обе тележки: 2 оси, 2 цилиндра диаметром .254 м, ход .110 м, V0=.001 м³, kLeak=1e-6, pBegin=.02, pEnd=.04, pMax=.38 МПа, Kmax=4.175 тс/колодку, 4 колодки/ось, iron, InitPressure=0, Euler 1 подшаг.
S=pi*d²/4; V=V0+S*stroke*cyl_num=0.0121476 м³ (приблизительно). Объём постоянен даже при движении штока. dp/dt=(Q-kLeak*p)/V. stroke=.110*clamp((p-.02)/.02,0,1).
K=4.175*(p-.04)/(.38-.04) при p-.04>Physics::ZERO, иначе 0; затем max(K,hb_level*K_hb_max). K не ограничено сверху pMax. Vkmh=3.6*abs(omega*wheel_r). phi_iron=.6*(16*K+100)*(Vkmh+100)/((80*K+100)*(5*Vkmh+100)); phi_iron-ph=.5*(16*K+100)*(Vkmh+100)/((52*K+100)*(5*Vkmh+100)); phi_composite=.44*(K+20)*(Vkmh*r+150)/((4*K+20)*(2*Vkmh*r+150)), r=eff_r/wheel_r.
Fshoe=K*phi*g*1000; Maxis=4*Fshoe*eff_r. Радиусы обеих осей тележки задаются по первой оси соответствующей тележки, eff_r=wheel_r. Моменты положительные по величине, знак сопротивления задаёт ядро (OPEN). preStep рассчитывает момент до интегрирования давления. Q_r[1..4] получают моменты четырёх осей.
## Разветвитель и РД304
[Splitter](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-splitter.cpp), [XML](../../cfg/vehicles/vl80s/bc-splitter.xml): V=.01 м³, K1=K2=K3=.01. Q12=K3*(p1-p2); Q1=K1*(p-p1)-Q12; Q2=K2*(p-p2)+Q12; dp/dt=(Qin-Q1-Q2)/V. p1=ТЦ передней, p2=управляющая камера РД. Qin=УБТ+оба рукава ТЦ.
[Relay](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-relay.cpp), [rd304 XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/rd304.xml): V0=.001, eps=.001 МПа, A1=5, K1=.006,K2=.01. s=A1*dead_zone(pcontrol-pBC,-eps,eps); Qfill=clamp(s,0,K1)*(pFL-pBC); Qatm=clamp(-s,0,K2)*pBC; QFL=-Qfill; Qpipe=Qfill-Qatm; dpcontrol/dt=Q2/V0. V0 XML строго >.001 для загрузки, default проверить. Точное dead_zone OPEN.
## ВР и начальные давления
Модуль vr483, конфиг vr483. ТМ и ИМ объём length*pi*.0343²/4; утечка ТМ 3e-6. QBP=поток крана ВР+УБТ+ЭПК+оба рукава. После интегрирования ТМ обновляются оба разобщительных крана ВР (исторически общая клавиша Period; в текущей модели COMMON 191, см. ниже), ВР получает давления за ними и ЗР, затем ЗР интегрирует QSR. ВР подаёт BCflow в ИМ, не непосредственно в ТЦ. initBrakeDevices(p0,pBP,pFL): ГР и РУ=pFL, РП=min(.5,pFL), ТМ и ЗР=pBP, 395 получает p0, ВР и ЭПК init(pBP,pFL). Рукава соединяются и краны открываются при isLinked, иначе краны закрываются. Внутренние уравнения vr483 разобраны в [DOC-01b5f2](brake-air-distributor-483.md).
## OPEN
BRMECH-01: K выше Kmax при p>.38, проверить физический смысл, не обрезать индикацию.
BRMECH-02: постоянный объём при ходе штока, калибровка тормозной силы, заводские данные.
BRMECH-03: задержки preStep, численная устойчивость и баланс РД/разветвителя, обратный поток при pFL<pBC.
BRMECH-04: фактический SDK, знак Q_r, сцепление/юз и ручной тормоз.
BRMECH-05: [внутренняя модель ВР483](brake-air-distributor-483.md) исследована в DOC-01b5f2; статическое описание завершено, динамические испытания OPEN.

## Текущее владение кранами ВР

В [stepBrakesEquipment](../../vl80s/src/vl80s-step-brakes-equipment.cpp) на техническом SHA 29d9c0b для обоих `shutoff_ad_bp/il` передаётся `setControl(nullptr)` с пометкой COMMON 191. [Карта команд и рукавов](pneumo-intersection.md), а не ранний контракт Period, является точкой входа для дальнейшей работы. Порядок расчёта потоков и тормозные моменты не менялись при этой правке справочника.
