# Питание цепей управления — SOURCE_REVIEWED

[Цепи управления](03-control.md) · [Оглавление](README.md)

База 703ea79e865f3ead6cf3d1bdd07191bf24173a22. [Щиток 210 CPP](../../vl80-equipment/src/shield-210.cpp) · [XML](../../cfg/vehicles/vl80s/shield-210.xml) · [АКБ XML](../../cfg/vehicles/vl80s/battery.xml).

АКБ: Emax=58 В, Emin=42 В, r=0.03, Rd=0.4, Capacity=125 (единицы и внутренний алгоритм класса АКБ требуют сверки ядра). Euler, Order=1, SubStepNum=1.

Щиток 210: 2Р включён, 3Р нормальное положение. Uref=60 В, Ku=1000, Trect=0.1 с, r=0.2 Ом, Krect XML=0.18. В load_config K_rect не читается: в проверенном текущем заголовке K_rect=.18 (соответствует штатному XML); изменение этого поля XML не меняет K_rect.

Eref=clamp(Ku*(Uref−Urect_previous),0,Krect*Uac); I=pf(Iload)+I_K; Urect=pf(Y[0]−r*I); dY[0]/dt=(Eref−Y[0])/Trect. N116=Urect*2Р; Ibat=pf(Iload)*K31_32; E61=max(Urect,Ubat*K31_32). N0=E61*(1−3Р)+SME_E62*3Р. N49,N401,N402,N66=N0. N119=Urect*(1−3Р)+SME_E66*3Р. E65=Urect. Контактор K (mk-69) шагает после ElectricModule; начальные контакты K9_21,K31_32,K16_17 замкнуты.

OPEN: входы SME_E62/E66 принудительно нулевые в stepPowerControlCircuit, аварийное питание от соседней секции не реализовано этим трактом. stepKeysControl пуст. Проверить устойчивость регулятора и фактическую динамику АКБ; заводская сверка OPEN.

[Историческое происхождение питания, тормозов и сигналов](history/pre-r5-brakes-control-origin.md) — K_rect фиксирован, 210/АКБ и 2Р по исходным формулам. 2Р управляет N116, но не путём Ubat×K31_32; при альтернативном 2Р=0, 3Р=0, Urect=0, K31_32=true батарея продолжает питать N0 по формуле. Штатный 2Р=1; сценарий отключения и заводская схема OPEN, runtime NOT_RUN.
