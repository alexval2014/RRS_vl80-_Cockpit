# RRS-STD-02c–f — накопительная сверка общих сигналов

Статус: DRAFT / HEADER_REVIEWED. Числа ниже — существующие SignalID, не новая утверждённая карта. ControlID отдельно. Физика и код не изменены.

Источники: [ВЛ60К/ПК](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/addons/vl60/vl60-equipment/include/vl60-signals.h), [ЭП1м](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m/include/ep1m-signals.h), [ВЛ80С legacy](../vl80s/include/vl80s-signals.h), [OUT](../vl80-equipment/include/vl80-out-signals.h). Сверка объявления не доказывает совпадение единиц, полярности, физической функции или активной публикации. Прочерк — прямой аналог не установлен.

| Смысловой ключ (кандидат) | ЭП1м | ВЛ60К/ПК | ВЛ80С legacy | ВЛ80С OUT |
|---|---:|---:|---:|---:|
| MAIN_SWITCH_POS | 200 | 100 | 42 | 532 |
| PANT1_POS | 201 | 101 | 40 | 490 (один токоприёмник секции) |
| PANT2_POS | 202 | 102 | 41 | — |
| CAB1_TUMBLER_PANT1 | 38 | 65 | 32 | 441 |
| CAB1_TUMBLER_PANT2 | 39 | 66 | 33 | 442 |
| CAB1_TUMBLER_PANTS | — | 67 | 31 | 440 |
| CAB1_RETURN_MAIN_SWITCH | — | 68 | 35 | 444 |
| CAB1_TUMBLER_MAIN_SWITCH | 41 | 69 | 36 | 443/444 (семантика требует сверки) |
| CAB1_TUMBLER_AUX_DEVICES | 42 | — | — | 450 |
| CAB1_TUMBLER_COMPRESSOR | 43 | 78 | 66 | 452 |
| CAB1_TUMBLER_FAN1 | 44 | 77 | 67 | 453 |
| CAB1_TUMBLER_FAN2 | 45 | 76 | 68 | 454 |
| CAB1_TUMBLER_FAN3 | 46 | 75 | 69 | 455 |
| CAB1_TUMBLER_FAN4 | — | 74 | 70 | 456 |
| CAB1_TUMBLER_FAN5 | — | 73 | 86 | — |
| CAB1_TUMBLER_FAN6 | — | 72 | 84 | — |
| CAB1_TUMBLER_PHASESPLITTER | — | 79 | 65 | 451 |
| PRESSURE_ER | 14 | 50 | 22 | 412 |
| PRESSURE_BP | 15 | 49 | 21 | 411 |
| PRESSURE_FL | 16 | 48 | 23 | 410 |
| PRESSURE_BC | 17 | 47 | 24 | 413/414 |
| SPEEDOMETER | — | 38 | 26 | 520/522 (разные единицы) |
| WIRE_VOLTAGE | 19 | 42 | 98 | 530 |
| ENGINE_CURRENT | 18 | 44/45 | 96/97 | 550..553 |
| EPB_CURRENT | 20 | 29 | 10 | — |
| CAB1_AUTOSTOP_IS_KEY | 28 | 59 | — | 510 |
| CAB1_AUTOSTOP_KEY_POS | 29 | 60 | — | 511 |
| CAB1_BUTTON_RB | 101 | 95 | 4 | 517 |
| CAB1_BUTTON_RBS | 102 | 94 | 6 | 519 |
| CAB1_BUTTON_RBP | 103 | 96 | 5 | 518 |
| CAB1_TUMBLER_P_ALSN_CHECK | — | 91 | — | 461 |
| CAB1_SIGLIGHT_PSS | — | 19 | 50/51 | 509 |

OUT физические величины сохраняются: 400/401 скорость м/с со знаком / км/ч абсолютная; 410..419 давления МПа; 490..495 токоприёмник; 500..503 АЛСН; 509..519 ПСС, ЭПК, РБ; 520..522 скоростемер; 530..534 электрические параметры; 544/545 ток ВУ; 550..553 ток ТЭД; 570..578 вспомогательные машины; 580..595 МВ; 603..605 компрессор; 612 готовность охлаждения; 620,646,648 защиты. Не заменять физическую величину положением стрелки. Проверить реальные вычислители и единицы до назначения общего адреса.

КЛУБ-У: целевой контракт ЭП1м 144..199 сохраняется. 181 ЭПК (0 выкл,1 кабина 1,2 кабина 2), 182 код АЛСН, 186 бдительность. Не подменять код дисплея сырым кодом катушек. 193 освобождён от дубля КВТ-254 (OUT 431); 194..199 колёса OPEN, анимации и полный runtime NOT_RUN. КЛУБ-У shadow, классическая безопасность сохраняет полномочия.

Далее: лампы, освещение, звуки, остаточное оборудование, проверка всех потребителей и согласование общей числовой карты. R5/master/WT32 не менять.

## RRS-STD-02g — контрольные лампы (HEADER_REVIEWED)

| Кандидат имени ВЛ60 | ВЛ60 CAB1 | ВЛ80С legacy |
|---|---:|---:|
| CAB1_SIGLIGHT_GV | 34 | 43 |
| CAB1_SIGLIGHT_TR | 21 | 57 |
| CAB1_SIGLIGHT_TD | 22 | 56 |
| CAB1_SIGLIGHT_0HP | 23 | 47 |
| CAB1_SIGLIGHT_VU1 | 24 | 58 |
| CAB1_SIGLIGHT_VU2 | 25 | 59 |
| CAB1_SIGLIGHT_FR | 31 | 48 |
| CAB1_SIGLIGHT_GU | 32 | 49 |
| CAB1_SIGLIGHT_RB | 33 | 52 |
| CAB1_SIGLIGHT_RZ_RKZ | 35 | 55 |
| CAB1_SIGLIGHT_RP | 36 | 53 |
| CAB1_SIGLIGHT_RPO | 37 | 54 |
| CAB1_SIGLIGHT_PSS | 19 | 50/51 |
| CAB1_SIGLIGHT_PROPUSK | 20 | 300 |

ЭП1м CAB1_SIGLIGHT_MAIN_SWITCH_OFF=124 — кандидат аналога ГВ, проверить полярность и условия. ЭП1м FAN_1..4_OFF=133,132,131,130 и COMPRESSOR_1/2_OFF=135/134 не тождественны командам или готовности ВЛ80С. ВЛ60 заголовок содержит пересекающиеся SME/EPB объявления 26..28; проверить профили и потребителей, не считать ошибкой runtime. Локомотивный светофор ВЛ80С: OUT 504 белый,505 красный,506 красно-жёлтый,507 жёлтый,508 зелёный; legacy 62,61,64,63,60 соответственно. КЛУБ 182 — код, не отдельная лампа. Лампы O/P/T legacy 44/45/46 требуют проверки назначения. Новые ID не назначены. Следующий этап: освещение.

## RRS-STD-02h — освещение (HEADER_REVIEWED)

| Кандидат имени | ЭП1м | ВЛ60 | ВЛ80С OUT |
|---|---:|---:|---:|
| SPOTLIGHT_FWD | 7 | 7 | — |
| BUFFERLIGHT_FWD_L_WHITE | 8 | 8 | — |
| BUFFERLIGHT_FWD_L_RED | 10 | 9 | — |
| BUFFERLIGHT_FWD_R_WHITE | 9 | 10 | — |
| BUFFERLIGHT_FWD_R_RED | 11 | 11 | — |
| SPOTLIGHT_BWD | 207 | 107 | — |
| BUFFERLIGHT_BWD_L_WHITE | 208 | 108 | — |
| BUFFERLIGHT_BWD_L_RED | 210 | 109 | — |
| BUFFERLIGHT_BWD_R_WHITE | 209 | 110 | — |
| BUFFERLIGHT_BWD_R_RED | 211 | 111 | — |
| CAB1_LIGHT_CABINE | 12 | 12 | — |
| CAB1_LIGHT_DEVICES | 142 | 13 | — |
| CAB1_TUMBLER_SPOTLIGHT_LOW | 75 | 62 | 446 |
| CAB1_TUMBLER_SPOTLIGHT_HIGH | 76 | 61 | 447 |
| CAB1_TOOGLE_BUFFERLIGHT_L | 63 | 88 | 463 (кандидат) |
| CAB1_TOOGLE_BUFFERLIGHT_R | 64 | 89 | 462 (кандидат) |
| CAB1_TOOGLE_BUFFERCOLOR_L | 62 | 92 | — |
| CAB1_TOOGLE_BUFFERCOLOR_R | 65 | 93 | — |
| CAB1_TUMBLER_SHASSIS_LIGHT | 74 | 86 | 465 |
| CAB1_TOOGLE_DEVICES_LIGHT | 80 | 87 | 464 |
| CAB1_TOOGLE_CAB_LIGHT_LOW | 77 | 83 | 467 |
| CAB1_TOOGLE_CAB_LIGHT_HIGH | 78 | 84 | 466 |
| CAB1_TOOGLE_CAB_LIGHT_GREEN | 79 | — | 474 |

Дополнительные ВЛ80С OUT: 457 SIGNAL_LIGHTS, 472 DOCS_LIGHT1, 473 DOCS_LIGHT2. Не смешивать положение переключателя и фактическое свечение. ВЛ60 и ЭП1м меняют местами передние каналы 9/10; кандидат порядка — ЭП1м, но 7..11 уже частично заняты legacy ВЛ80С, перенос не утверждён. TAILLIGHT_LEFT/RIGHT требует проверки семантики. Не считать отсутствие прямого объявления отсутствием реализации. Далее звуки. Код не изменён.
