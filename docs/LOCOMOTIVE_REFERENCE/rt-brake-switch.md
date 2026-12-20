# Тормозные переключатели 49/50
[← Реостатное торможение](07-rheostatic.md)
DOC-01b6c — SOURCE_REVIEWED, база ff33c35c190ad55e43197551853597ca62631e16.
[CPP](../../vl80-equipment/src/vl80-brake-switch.cpp), [H](../../vl80-equipment/include/vl80-brake-switch.h), [XML](../../cfg/vehicles/vl80s/brake-switch-49-50.xml), [инициализация](../../vl80s/src/vl80s-init-rheostatic-brake.cpp), [интеграция](../../vl80s/src/vl80s-step-rheostatic-brake.cpp).
## Наглядная схема

![Автомат тормозных переключателей](diagrams/rheostatic/brake-switch.svg)

Схема программной модели, не заводская монтажная схема.

## Автомат
Один объект для 49/50, начально TRACTION=0, brake_request=false, power_circuit_deenergized=false, elapsed=0. SwitchTime=.40 с, численная задержка, не паспорт. preStep/ODE пустые.
| Состояние | Условие | Следующее |
|---|---|---|
| TRACTION 0 | request && deenergized | TRANSITION_TO_BRAKE 1, elapsed=0 |
| BRAKE 2 | !request && deenergized | TRANSITION_TO_TRACTION 3, elapsed=0 |
| TRANSITION 1/3 | !deenergized | пауза без сброса elapsed |
| TRANSITION 1/3 | deenergized | elapsed+=max(0,dt); при elapsed>=SwitchTime завершить в BRAKE/TRACTION, elapsed=0 |
Вход в переход возвращается без накопления dt. Изменение команды во время перехода не разворачивает автомат: завершение старого направления, затем обратный переход на следующем вызове. isBrakePosition/isTractionPosition взаимоисключающие, обе false в переходе. getTransitionProgress=elapsed/SwitchTime в обоих направлениях; в стабильном BRAKE 1, TRACTION 0. При SwitchTime<=1e-9 возвращает 0 в переходе. Это прогресс времени, не абсолютное положение механизма; при обратном ходе значение растёт и затем падает до 0.
```mermaid
stateDiagram-v2
 TRACTION --> TRANSITION_TO_BRAKE: request and deenergized
 TRANSITION_TO_BRAKE --> BRAKE: elapsed >= SwitchTime
 BRAKE --> TRANSITION_TO_TRACTION: not request and deenergized
 TRANSITION_TO_TRACTION --> TRACTION: elapsed >= SwitchTime
```
## Интеграция
stepRheostaticBrake владеет силовой цепью при brake_requested || !isTractionPosition || rheostatic_motor_mode, иначе возвращает false. КМ main принудительно POS_0 и step. Если не BRAKE или нет запроса, всем ЛК51..54 command(false,true), step. deenergized=all_lk_off && main_controller->isZeroPosition(); токи не проверяются. Затем requestBrake, setPowerCircuitDeenergized, step. При отсутствии запроса ВУВ отключается, ТЭД step, Q_a=0; после TRACTION переключение режима ТЭД обратно. Пока запрос есть, но не BRAKE, тормозной силовой расчёт не выполняется. Проверить полную последовательность возврата и возбуждения в DOC-01b6g.
## Контрольные сценарии (аналитические, не C++ тест)
При dt=.1: первый вызов запускает переход без накопления; четыре последующих разрешённых шага дают .4 с (с учётом округления double). При снятии разрешения после .2 с elapsed остаётся .2; после возврата ещё .2 с. При снятии request в середине перехода завершить BRAKE, следующий вызов запускает обратный ход. Сваренный ЛК препятствует deenergized.
## OPEN
BSW-01: deenergized не проверяет Ia/If, фактическую энергию, состояние контакторов возбуждения; проверить остаточный ток при возврате.
BSW-02: один автомат 49/50, нет отдельных контактов, рассогласования и отказов; заводская схема OPEN.
BSW-03: пауза перехода без сброса и завершение старой команды; проверить отмену РТ, потерю СМЕ, восстановление разрешения.
BSW-04: SwitchTime без явной валидации, progress не абсолютное положение, фактический stepDiscrete SDK OPEN.
BSW-05: взаимодействие с преждевременным замещением KLUB-05.6d4c3c и полной последовательностью РТ; динамические испытания OPEN.
Код не изменён.
