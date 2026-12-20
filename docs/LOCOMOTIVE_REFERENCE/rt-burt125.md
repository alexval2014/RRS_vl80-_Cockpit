# БУРТ-125
[← Реостатное торможение](07-rheostatic.md)
DOC-01b6a — SOURCE_REVIEWED. База 4b76fdbf579a9827de96360373b6301faa00f19d.
[CPP](../../vl80-equipment/src/vl80-burt125.cpp) · [H](../../vl80-equipment/include/vl80-burt125.h) · [XML](../../cfg/vehicles/vl80s/BURT-125.xml) · [Интеграция](../../vl80s/src/vl80s-step-rheostatic-brake.cpp).
## Наглядная схема

![Регулирование тормозной силы](diagrams/rheostatic/burt125.svg)

Схема программной модели, не заводская монтажная схема.

![Расчётная характеристика](charts/rheostatic/burt-current-limit.svg)

[Расчётный стенд (HTML, скачать и открыть локально)](interactive/index.html#burt)

## Параметры
XML совпадает с defaults: Vmax110 км/ч, ПТ12 тс, ramp1.5 с; шунт on<35, off>40 км/ч, delay1 с, derate .65; Ia830→300 А линейно 85→95 км/ч, If1100 А; Kp14000 Н/(км/ч), Ki1800 Н/(км/ч)/с, force rate6e-6, Ia rate .006, If rate .004. PI параметры не паспортные.
## Алгоритм
n=clamp(selector,0,11); Fmax=(20+30*n/11)*9806.65 Н. Промежуточные положения — интерполяция.
dt=max(0,dt). Если disabled или pos<=0: reset u,Frequest, интеграл, таймеры, шунт, флаги; target110. П (pos1): u=0,Frequest=0, PT timer/ramp=0; остальные состояния не сбрасываются.
ПТ (pos2): elapsed+=dt, ramp=clamp(elapsed/max(1.5,1e-6),0,1), Frequest=12*9806.65*ramp; target110, speed integral/error=0.
Т (прочие pos>2): target=110*(1-Tlevel), e=v-target; I=clamp(I+1800*e*dt,0,Fmax); Frequest=clamp(14000*e+I,0,Fmax).
u+=6e-6*(Frequest-Factual)*dt. При переходе шунта u=min(u,.65). Если Ia>limit, u-=.006*(Ia-limit)*dt; если If>1100, u-=.004*(If-1100)*dt. Итог u=clamp(u,0,1). Токи не обрезаются. Ia limit=830 при v<=85, 300 при v>=95, иначе 830-53*(v-85). HighSpeedLimitActive при v>=85, не означает фактическое превышение тока.
Шунт: если не включён и v<35, таймер+=dt, transition=true; при >=1 с включить шунт, transition=false. Если включён и v>40, выключить и сбросить таймер. Если не включён и v>=35, сброс таймера. На границах строгое сравнение.
```mermaid
graph LR
 KM[КМ84] --> SP[Уставка скорости]
 SEL[Селектор силы] --> PI[PI скорости]
 SP --> PI
 V[Скорость] --> PI
 PI --> F[Регулятор силы]
 PT[ПТ ramp] --> F
 FB[Фактическая сила пары] --> F
 F --> LIM[Ограничения Ia If и шунт]
 LIM --> VUV[ВУВ60]
```
## Интеграция
БУРТ enabled=rheostatic_brake_available && pair_excitation_contactors; получает позицию, Tlevel, селектор, скорость, brake_force_est_total_n, max_ia, текущий If ВУВ. Затем step БУРТ, u в ВУВ, step ВУВ. Ведомая секция использует команды СМЕ; точная последовательность силовых контакторов следующий этап.
## Контрольные точки
ПТ 0.5/1/1.5 с: 4/8/12 тс (39.2266/78.4532/117.6798 кН). Ia limit 90 км/ч=565 А. Tlevel .5 =>55 км/ч. При e=5 км/ч, Iprev=0, dt=.1, Frequest=70900 Н, если не насыщено. При Factual=0, u_prev=0, без ограничений u=.04254. Арифметика, не тест C++.
## OPEN
BURT-01: заводская калибровка селектора, PI и токовых ограничений.
BURT-02: П сохраняет интеграл, шунт, таймер и флаги предыдущего Т; проверить переход Т→П→Т.
BURT-03: на шаге включения шунта transition уже false, ограничение .65 не действует; проверить бросок тока.
BURT-04: интегратор скорости ограничен Fmax, но не учитывает насыщение ВУВ/токовые ограничения; проверить windup и устойчивость.
BURT-05: невалидные/нечисловые входы и XML, фактический вызов stepDiscrete SDK, запуск пары и задержки. Динамические испытания OPEN. Код не изменён.
