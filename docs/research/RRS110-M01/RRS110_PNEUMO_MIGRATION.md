# RRS110-M01 — независимое исследование

Снимок ВЛ80С: `1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88`. Единственная целевая база RRS: `894087875ce9277236f5fa391154b148a6758da1` (v1.10.0-devel). ЭП1М: `471ff31e087970f61b6f76b828763c627ea53248` (devel-for-1.10.0). Дата 2026-12-20. STATIC = доказано чтением этих исходников; SYNTHETIC = проверен автономный формат; UNIT/LIVE/BUILD не присваиваются без соответствующего запуска. Результат не меняет производственный код, R5, master, WT32, физику, полномочия КЛУБ.

## 1. Инвентарь фактических портов

| Контур | Порт | ControlID кран / рукав | Старые клавиши кран / рукав | Файлы |
|---|---|---|---|---|
| ТМ BP | fwd | 141 / 149 | F2 / F1 | init/step-brakes-equipment |
| ТМ BP | bwd | 142 / 150 | F3 / F4 | тот же |
| ПМ FL | fwd | 143 / 151 | F6 / F5 | init/step-pneumo-supply |
| ПМ FL | bwd | 144 / 152 | F7 / F8 | тот же |
| ТЦ BC | fwd | 145 / 153 | F10 / F9 | init/step-brakes-control |
| ТЦ BC | bwd | 146 / 154 | F11 / F12 | тот же |
| ИМ IL | bwd ONLY | новый ID, решение OPEN | 9 / 0 | init/step-brakes-control |

Все старые краны Shift=open, Ctrl=close; рукава Shift=connect, Ctrl=disconnect. У VL80S **нет IL fwd**: не добавлять по симметрии. Три разобщительных крана — shutoff_pant (Backslash), shutoff_ad_bp и shutoff_ad_il (оба Period); локальный класс LegacyKeyDevice со своими уравнениями, не заменять на одноимённый класс SDK. Сохранить связанное управление КН8/КН20 до отдельного решения о разделении. Источники [brakes init](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-init-brakes-control.cpp#L40), [BP init](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-init-brakes-equipment.cpp#L50), [FL init](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80s/src/vl80s-init-pneumo-supply.cpp#L53), [local shutoff](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/vl80-equipment/include/pneumo-shutoff-valve.h).

## 2. Входы — штатный API, а не эмуляция клавиш
Реализация RRS [Vehicle::initControlInputs](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/vehicle/src/vehicle.cpp#L1027) создаёт CabinesNum+1. CAB1=0, shared=1. Предлагается сохранять 60 кабинетных value1, добавлять внешние органы в общий value (как [VL60 XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/vehicles/vl60k/vl60k-iocontroller.xml) и [stepControls](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60k/src/vl60k-step-controls.cpp#L253)). Обновить preflight отдельно для каждого слота, тесты active/inactive, спецификацию, probe (--cab сейчас принимает только 0). Не переносить 60 ID в shared. Инициализировать так:
- Краны Toggle 0/1 из реального isOpened(), применить open()/close(). Сохранить finite и >0.5 (getBool SDK !=0).
- Рукава Switcher 0=disconnect/fix, 1=neutral, 2=unfix/connect согласно [PneumoHose](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-hose.cpp#L126). Инициализация **1**, возвращение в 1; не зеркалить isConnected в команду, отдельный feedback. Не применять 0 при отсутствии ID. setControl(nullptr) лишь после native mapping; не вызывать оба пути.
- Кран/рукав IL, разобщители и СМЕ требуют новых ID; предложенный свободный блок 188–194 (188 IL cock, 189 IL hose, 190 pant shutoff, 191 AD paired shutoff, 192/193 SME fwd/bwd, 194 reserved) — **проект, не утверждённый контракт**. До проверки всех таблиц, XML, исторических клиентов, кнопок и согласования не публиковать в производственный enum. Внешним органам не присваивать фальшивые ObjectName.
- Для reverse щитков/кранов ориентироваться на локальный порт, а не на направление движения состава.

## 3. Геометрия RRS 1.10

```cpp
// fwd: локальный базис секции из профиля пути
hose_fwd->setVehiclePosition(profile_point_data.position,
    profile_point_data.right, profile_point_data.orth, profile_point_data.up);
// bwd: поворот базиса вокруг вертикали на 180°
hose_bwd->setVehiclePosition(profile_point_data.position,
    -profile_point_data.right, -profile_point_data.orth, profile_point_data.up);
```

Подтверждение EP1M: [FL](https://github.com/maisvendoo/ep1m/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-step-pneumo-supply.cpp#L56), [BP](https://github.com/maisvendoo/ep1m/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-step-brakes-equipment.cpp#L77). Формула ядра [PneumoHose::setVehiclePosition](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-hose.cpp#L271): global = position + right*x + orth*y + up*z. Не умножать базис дополнительно на dir без подтверждения источника профиля; тестировать оба направления и оба взаимных разворота. Для синтетического теста position=(10,20,30), right=(1,0,0), orth=(0,1,0), up=(0,0,1), root=(0.3,2,0.4): fwd=(10.3,22,30.4), bwd=(9.7,18,30.4).

Старый IL: [длина 0.71](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/cfg/vehicles/vl80s/pneumo-hose-IL.xml), [ShiftSide=-0.3, ShiftCoord=0.4](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88/cfg/vehicles/vl80s/pneumo-anglecock-IL.xml); новый loader [600–688](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-hose.cpp#L600) читает RootPosition, MiddleLength, HeadLength, Existing/Free/FixedSideAngle, SideGap, Existing/Free/FixedDownAngle, Existing/Free/FixedHeadUpAngle, ReadyToConnectHeadUpAngle, SideSlope, скорости/затухание. Углы XML в градусах. Старые Length, ShiftSide, ShiftCoord не преобразуются автоматически. Legacy геометрия не задаёт высоту z, разделение средней/головной части, углы. При Length=21, старый IL bwd train coordinate = center - dir*(10.5-0.4); кандидат y=10.1 в заднем локальном базисе — только продольная проекция текущего surrogate, НЕ утверждённая реальная геометрия. x требует проверки знака; z, HeadLength, углы OPEN. Нельзя копировать размеры ЭП1М; у ЭП1М BP369a модуль EPB, у ВЛ80С обычный PneumoHose.

BP/FL/BC отсутствуют в cfg/vehicles/vl80s как hose XML. Проверить фактический load: [Device::read_config](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/device.cpp#L164) сначала явный dir_path, затем custom_cfg_dir, далее общий cfg/devices. Создавать локальные конфиги с измеренной геометрией либо документированный стендовый surrogate текущей VL60k модели (не заводские данные). По журналу загрузки убедиться, что именно нужная XML найдена. Сохранять имя Name=BP/FL/BC/IL, isOpened, SwitchTime, volume, kPipe, kAtm, K_sound. IL Order=0 проверить отдельно: новый рукав имеет динамические состояния; взять Order/solver из соответствующего штатного типа, не переносить старый Order=0 без проверки actual state vectors. Не менять 21.0 м и профили массы как побочный эффект.

## 4. Связь и физика
```mermaid
flowchart LR
  R[Резервуар/магистраль] --> C[Концевой кран]
  C -->|pressure, coeff| H[Рукав]
  H --> J[JointPneumoHose]
  J --> P[Рукав соседней ПЕ]
  H -->|flow| C
  C -->|flow to pipe| R
```
Joint [stepConnectionCheck](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/joint-pneumo-hose/src/joint-pneumo-hose.cpp#L40) проверяет обе команды, геометрию и расстояние; соединение не должно форсироваться. InitConnectionState=1 не гарантирует пригодную геометрию. Не складывать давление и поток, не менять порядок шагов: stepSME→stepCouplings→stepPowerControlCircuit→stepPneumoSupply→stepBrakesControl→stepBrakesEquipment→stepSafetyDevices→stepPowerCircuit→output. Проверить straight и curve, head-to-head/rear-to-rear, section flipped, изоляцию закрытым краном, разрыв при чрезмерном расстоянии; сравнить потоки и давление при равных/разных давлениях, зарядку и разрядку; проверить звуковые/визуальные сигналы. Все тесты давления пока NOT_RUN.

## 5. Расцепные рычаги
164/165, 166/167 уже объявлены, но отсутствуют в XML. [OperatingRod::setExternalState](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/coupling-operating-rod.cpp#L65) clamp 0..2: 0 reset, 1 neutral, 2 uncouple (удержание ведёт к фиксации/игнорированию усилия). Метод getOperatingState возвращает -1..0 для сцепки — **не** диапазон пользовательской команды. В upstream VL60 fix=true передаёт -1, что clamp превращает в reset; не копировать. Сохранить физическую проверку силы и существующие preStep setCoord/setVelocity как у [EP1M](https://github.com/maisvendoo/ep1m/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/src/ep1m-step-couplings.cpp#L6). Фиксацию 166/167 держать OPEN до отдельного теста/решения, не подменять uncoupleFix без анализа силы. Для 164/165 нейтраль 1, обратная связь фактическая getRodState/isFixedUncoupled. Не назначать -1 в таблицу новой команды.
