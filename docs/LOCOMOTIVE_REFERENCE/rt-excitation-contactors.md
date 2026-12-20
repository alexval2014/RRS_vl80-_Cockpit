# Контакторы возбуждения 46/47
[← Реостатное торможение](07-rheostatic.md) · [ВУВ](rt-vuv60.md) · [49/50](rt-brake-switch.md)
DOC-01b6d — SOURCE_REVIEWED, база 177da6b8cbff1e66f0b052a7951a05965788482b.
[Класс](../../vl80-equipment/src/vl80-line-contactor.cpp), [H](../../vl80-equipment/include/vl80-line-contactor.h), [init](../../vl80s/src/vl80s-init-rheostatic-brake.cpp), [step](../../vl80s/src/vl80s-step-rheostatic-brake.cpp), [СМЕ](../../vl80s/src/vl80s-step-brake-sme.cpp).
## Наглядная схема

![Логика контакторов возбуждения](diagrams/rheostatic/excitation-contactors.svg)

Схема программной модели, не заводская монтажная схема.

## Модель
Два экземпляра VL80LineContactor, без отдельного XML, request=false, reclose=false, fault=NORMAL. preStep: FAIL_OPEN сбрасывает Trigger; WELDED_CLOSED устанавливает; иначе !request сбрасывает; уже замкнутый сохраняется; открытый замыкается при reclose_allowed. ODE и load_config пусты. Нет времени срабатывания, тока катушки, дуги, отдельных вспомогательных контактов. В РТ setCommand(request,true). Возможность отказов класса не доказывает подключение инъекции отказов 46/47.
## Разрешение
local_master=(role==1 && revers_handle). available=brake_cmd_valid && GV_state && pneumaticInterlockOK && rt_permission. rt_permission=!emergency && (master ? EPK_key && pair_acknowledged : role==2 && !revers_handle && rear_pair_connected && TTL==1). ACK проверяет задний порт, valid, ACK==1 и совпадение session.
request=local_master && available && position>=P && BP>.28 && fan_command[FAN2_IDX] && !RPT1..4 && !RTV1 && !RTV2 && !remote_protection_trip.
Оба контактора получают одинаковую команду. local_closed=K46&&K47. pair_closed=master?local_closed:brake_cmd_excitation_contactors. БУРТ enabled=available&&pair_closed; ВУВ enabled=pair_closed на ведущей, ведомая ВУВ выключена. В П БУРТ задаёт u=0. ТЭД получают If при pair_closed, иначе 0.
```mermaid
graph TD
 A[Разрешение РТ и СМЕ] --> R[Цепь возбуждения]
 B[ТМ больше 0.28 и МВ2] --> R
 C[РПТ РТВ и удалённая защита] --> R
 R --> K46[46]
 R --> K47[47]
 K46 --> AND[Оба замкнуты]
 K47 --> AND
 AND --> V[ВУВ и БУРТ]
 AND --> S[СМЕ ведомой]
 AND --> L[Разрешение ЛК]
```
## ЛК в РТ
common=available && pair_closed && GV_state && BP>.28 && rt_permission && (oil_pump_command||low_oil_temp_bypass) && !rt_protection_trip. ЛК51/52 дополнительно FAN3 command, ЛК53/54 FAN4 command. После расчёта ТЭД защита повторно оценивается; при PT/T и (!rt_permission||!pair_closed||!all_LK_closed||rt_protection_trip||remote_trip) запрашивается замещение. При возврате 49/50 step происходит раньше команды отключения 46/47 в том же вызове.
## OPEN
EXC-01: МВ2/3/4 и насос проверяются по командам, не фактическому охлаждению.
EXC-02: порог BP>.28 отличается от гистерезиса ВУП1 .275/.290; проверить область .275–.290.
EXC-03: 49/50 могут начать возврат до отключения 46/47, ток If не проверяется; VUV-03/BSW-01.
EXC-04: ведомая использует полученный pair_closed; при локальной потере разрешения ЛК открываются, но внешний If определяется pair_closed. Проверить устаревшие данные и разрыв пары.
EXC-05: отсутствие задержек и обратной связи физических контактов; подключение fault injection и заводская схема OPEN.
EXC-06: защита после интеграции влияет на отключение контакторов на следующем шаге; динамическая проверка и BI-01 OPEN.
Код не изменён; сборка и динамические испытания не выполнялись.
