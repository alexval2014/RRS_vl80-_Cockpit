#ifndef		VL80S_H
#define		VL80S_H

#include    <vehicle-api.h>
#include    <train-horn.h>
#include    <sanding-system.h>

// Native command is authoritative; retain the RRS sanding physics.
class VL80NativeSandingSystem : public SandingSystem
{
public:
    using SandingSystem::SandingSystem;
protected:
    void stepKeysControl(double, double) override {}
};
#include    <pneumo-brake-lock.h>

// Потом перенести в движок и в vehicle-api.h
#include    <dc-motor.h>
#include    <compressor.h>
#include    <pneumo-shutoff-valve.h>
#include    <pneumo-electro-valve.h>
#include    <pressure-contact-sensor.h>
#include    <pantograph_new.h>

#include    <km-84.h>
#include    <shield-210.h>
#include    <shield-215.h>
#include    <shield-216.h>
#include    <shield-223.h>
#include    <shield-224.h>
#include    <shield-225.h>
#include    <shield-226.h>
#include    <shield-227.h>
#include    <shield-228.h>
#include    <shield-229.h>
#include    <panel-1.h>
#include    <panel-2.h>
#include    <panel-3.h>
#include    <panel-4.h>
#include    <panel-5.h>
#include    <panel-6.h>
#include    <panel-7.h>
#include    <panel-8.h>
#include    <panel-9.h>
#include    <power-unit.h>

#include    <vl80-sme-connector.h>
#include    <vl80-rt-shadow-adapter.h>
#include    <vl80-apparatus-sound.h>

class VL80SafetyDevice;
class VL80SL2M;
class CoilALSN;
class KLUB;
class SpeedMap;
class DecoderALSN;
class AutoTrainStop;

class VL80EKG8Zh;
class VL80LineContactor;
class VL80TracTransformer;
class VL80Rectifier;
class DCMotor;
class ProtectiveDevice;
class Relay;

class VL80PhaseSplitter;
class VL80OilPump;
class VL80TransformerCoolingControl;
class VL80ThermalRelayTRT;
class ACMotorFan;

class VL80ProtectionUnit;

class VL80TransitionReactor;
class VL80SmoothingReactor;

class VL80BrakeSwitch;
class VL80BrakeResistor;
class VL80BURT125;
class VL80VUV60;

class VL80BrakeInteraction;

class VL80ThermalNode;

class VL80FaultModel;

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
class VL80s : public Vehicle
{
public:

    VL80s(QObject *parent = Q_NULLPTR);

    ~VL80s();
    /// Service/scenario API. ID space 6801..6856.
    bool setInjectedFault(int fault_id, bool active);
    bool getInjectedFault(int fault_id) const;

    /// Инициализация тормозных приборов
    void initBrakeDevices(double p0, double pBP, double pFL) override;

private:

    /// Чтение дополнительных параметров из конфига
    void loadConfig(QString cfg_path) override;

    // Параметры:
    /// Передаточное число зубчатой передачи тяговых электродвигателей
    double  ip = 4.19;

    /// Имя модуля сцепного устройства
    QString coupling_module_name = "sa3";
    /// Имя конфига сцепного устройства
    QString coupling_config_name = "sa3";

    /// Начальное состояние реверсивной рукоятки
    bool revers_handle_init_state = false;

    /// Начальное состояние блокировки тормозов
    bool brake_lock_init_state = false;

    /// Начальное положение комбинированного крана
    int combine_crane_init_pos = 0;

    /// Положение разобщительного крана воздухораспределителя и тормозной магистрали КН8
    bool shutoff_ad_bp_init_state = false;
    /// Положение разобщительного крана воздухораспределителя и импульсной магистрали КН20
    bool shutoff_ad_il_init_state = false;

    /// Имя модуля поездного крана
    QString brake_crane_module_name = "krm395";
    /// Имя конфига поездного крана
    QString brake_crane_config_name = "krm395";
    /// Начальное положение поездного крана
    int brake_crane_init_pos = 6;

    /// Имя модуля локомотивного крана
    QString loco_crane_module_name = "kvt254";
    /// Имя конфига локомотивного крана
    QString loco_crane_config_name = "kvt254";
    /// Начальное положение поездного крана
    double loco_crane_init_pos = 1.0;

    /// Имя модуля воздухораспределителя
    QString airdist_module_name = "vr483";
    /// Имя конфига воздухорапределителя
    QString airdist_config_name = "vr483";

    /// Объём главных резервуаров
    double main_reservoir_volume = 0.9;
    /// Темп утечек из главных резервуаров
    double main_reservoir_leak_flow = 1.0e-6;

    /// Объём запасного резервуара
    double supply_reservoir_volume = 0.055;
    /// Темп утечек из запасного резервуара
    double supply_reservoir_leak_flow = 1.0e-6;

    /// Объём резервуара токоприёмника
    double pant_reservoir_volume = 0.032;
    /// Темп утечек из резервуара токоприёмника
    double pant_reservoir_leak_flow = 1.0e-6;

    /// Объём резервуара главного выключателя
    double switch_reservoir_volume = 0.150;
    /// Темп утечек из резервуара главного выключателя
    double switch_reservoir_leak_flow = 1.0e-6;

    // Оборудование:
    /// Соединения для работы по системе многих единиц (СМЕ) спереди
    VL80SME  *sme_fwd = nullptr;
    /// Соединения для работы по системе многих единиц (СМЕ) сзади
    VL80SME  *sme_bwd = nullptr;

    /// Сцепка спереди
    Coupling *coupling_fwd = nullptr;
    /// Сцепка сзади
    Coupling *coupling_bwd = nullptr;

    /// Расцепной рычаг спереди
    OperatingRod *oper_rod_fwd = nullptr;
    /// Расцепной рычаг сзади
    OperatingRod *oper_rod_bwd = nullptr;

    /// Вспомогательный компрессор
    Compressor *aux_compr = nullptr;

    /// Резервуар главного выключателя РС6
    Reservoir *switch_reservoir = nullptr;

    /// Пневморедуктор к резервуару токоприёмника КР2
    PneumoReducer *pneumoreducer_pant = nullptr;

    /// Разобщительный кран резервуара токоприёмника КН17
    PneumoShutoffValve *shutoff_pant = nullptr;

    /// Резервуар токоприемника РС5
    Reservoir *pant_reservoir = nullptr;

    /// Вентиль защиты ВЗ
    PneumoElectroValve *valve_vz104 = nullptr;

    /// Вентиль токоприёмника КЭП6
    PneumoElectroValve *valve_kep6 = nullptr;

    /// Мотор-компрессор КМ1
    ACMotorCompressor *motor_compressor = nullptr;

    /// Регулятор давления в главном резервуаре РГД
    PressureRegulator *press_reg = nullptr;

    /// Главный резервуар РС1,РС2,РС3
    Reservoir   *main_reservoir = nullptr;
    TrainHorn *horn = nullptr; // Один комплект на секцию.
    SandingSystem *sand_system = nullptr;

    /// Концевой кран питательной магистрали спереди КНК1
    PneumoAngleCock *anglecock_fl_fwd = nullptr;

    /// Концевой кран питательной магистрали сзади КН47
    PneumoAngleCock *anglecock_fl_bwd = nullptr;

    /// Рукав питательной  магистрали спереди РУ1
    PneumoHose      *hose_fl_fwd = nullptr;

    /// Рукав питательной  магистрали сзади РУ7
    PneumoHose      *hose_fl_bwd = nullptr;

    /// Блокировочное устройство УБТ усл.№367м
    PneumoBrakeLock *brake_lock = nullptr;

    /// Поездной кран машиниста усл.№395
    BrakeCrane  *brake_crane = nullptr;

    /// Кран впомогательного тормоза усл.№254
    LocoCrane   *loco_crane = nullptr;

    /// Тормозная магистраль
    Reservoir   *brakepipe = nullptr;

    /// Концевой кран тормозной магистрали спереди КНК2
    PneumoAngleCock *anglecock_bp_fwd = nullptr;

    /// Концевой кран тормозной магистрали сзади КНК3
    PneumoAngleCock *anglecock_bp_bwd = nullptr;

    /// Рукав тормозной магистрали спереди РУ2
    PneumoHose  *hose_bp_fwd = nullptr;

    /// Рукав тормозной магистрали сзади РУ3
    PneumoHose  *hose_bp_bwd = nullptr;

    /// Разобщительный кран воздухораспределителя и тормозной магистрали КН8
    PneumoShutoffValve *shutoff_ad_bp = nullptr;

    /// Разобщительный кран воздухораспределителя и импульсной магистрали КН20
    PneumoShutoffValve *shutoff_ad_il = nullptr;

    /// Воздухораспределитель ВР
    AirDistributor  *air_dist = nullptr;

    /// Запасный резервуар РС4
    Reservoir   *supply_reservoir = nullptr;

    /// Импульсная магистраль
    Reservoir   *impulse_line = nullptr;

    /// Концевой кран импульсной магистрали сзади КН48
    PneumoAngleCock  *anglecock_il_bwd = nullptr;

    /// Рукав  импульсной магистрали сзади РУ5
    PneumoHose  *hose_il_bwd = nullptr;

    /// Магистраль тормозных цилиндров (модуль-пневмотройник для потоков в ТЦ)
    PneumoSplitter   *bc_line = nullptr;

    /// Концевой кран магистрали тормозных цилиндров спереди КН50
    PneumoAngleCock  *anglecock_bc_fwd = nullptr;

    /// Концевой кран магистрали тормозных цилиндров сзади КН51
    PneumoAngleCock  *anglecock_bc_bwd = nullptr;

    /// Рукав магистрали тормозных цилиндров спереди РУ4
    PneumoHose  *hose_bc_fwd = nullptr;

    /// Рукав магистрали тормозных цилиндров сзади РУ6
    PneumoHose  *hose_bc_bwd = nullptr;

    /// Повторительное реле давления РД для ТЦ задней тележки усл.№304
    PneumoRelay *bc_pressure_relay = nullptr;

    enum
    {
        NUM_TROLLEYS = 2,
        NUM_AXIS_PER_TROLLEY = 2,
        TROLLEY_FWD = 0,
        TROLLEY_BWD = 1
    };

    /// Тормозные механизмы тележек
    std::array<BrakeMech *, NUM_TROLLEYS> brake_mech = {nullptr, nullptr};

    /// АКБ
    Battery *battery = new Battery;

    /// Контроллер машиниста КМ-84
    ControllerKM84 *km = new ControllerKM84(ControllerKM84::INPUTS_NUM,
                                            ControllerKM84::OUTPUTS_NUM);

    /// Распеределительный щит 210
    Shield_210 *shield_210 = new Shield_210(Shield_210::INPUTS_NUM,
                                            Shield_210::OUTPUT_NUM);

    /// Щиток 215
    Shield_215 *shield_215 = new Shield_215(Shield_215::INPUTS_NUM,
                                            Shield_215::OUTPUTS_NUM);

    /// Щиток 216
    Shield_216 *shield_216 = new Shield_216(Shield_216::INPUTS_NUM,
                                            Shield_216::OUTPUTS_NUM);

    /// Щиток 223
    Shield_223 *shield_223 = new Shield_223(Shield_223::INPUTS_NUM,
                                            Shield_223::OUTPUTS_NUM);

    /// Щиток 224
    Shield_224 *shield_224 = new Shield_224(Shield_224::INPUTS_NUM,
                                            Shield_224::OUTPUTS_NUM);

    /// Щиток 225
    Shield_225 *shield_225 = new Shield_225(Shield_225::INPUTS_NUM,
                                            Shield_225::OUTPUTS_NUM);

    /// Щиток 226
    Shield_226 *shield_226 = new Shield_226(Shield_226::INPUTS_NUM,
                                            Shield_226::OUTPUTS_NUM);

    /// Щиток 227
    Shield_227 *shield_227 = new Shield_227(Shield_227::INPUTS_NUM,
                                            Shield_227::OUTPUTS_NUM);

    /// Щиток 228
    Shield_228 *shield_228 = new Shield_228(Shield_228::INPUTS_NUM,
                                            Shield_228::OUTPUTS_NUM);

    /// Щиток 229
    Shield_229 *shield_229 = new Shield_229(Shield_229::INPUTS_NUM,
                                            Shield_229::OUTPUTS_NUM);

    /// Панель 1
    Panel_1 *panel_1 = new Panel_1(Panel_1::INPUTS_NUM, Panel_1::OUTPUTS_NUM);

    /// Панель 2
    Panel_2 *panel_2 = new Panel_2(Panel_2::INPUTS_NUM, Panel_2::OUTPUTS_NUM);

    /// Панель 3
    Panel_3 *panel_3 = new Panel_3(Panel_3::INPUTS_NUM, Panel_3::OUTPUTS_NUM);

    /// Панель 4
    Panel_4 *panel_4 = new Panel_4(Panel_4::INPUTS_NUM, Panel_4::OUTPUTS_NUM);

    /// Панель 5
    Panel_5 *panel_5 = new Panel_5(Panel_5::INPUTS_NUM, Panel_5::OUTPUTS_NUM);

    /// Панель 6
    Panel_6 *panel_6 = new Panel_6(Panel_6::INPUTS_NUM, Panel_6::OUTPUTS_NUM);

    /// Панель 7
    Panel_7 *panel_7 = new Panel_7(Panel_7::INPUTS_NUM, Panel_7::OUTPUTS_NUM);

    /// Панель 8
    Panel_8 *panel_8 = new Panel_8(Panel_8::INPUTS_NUM, Panel_8::OUTPUTS_NUM);

    /// Панель 9
    Panel_9 *panel_9 = new Panel_9(Panel_9::INPUTS_NUM, Panel_9::OUTPUTS_NUM);

    /// ПВУ7 - контроль давления в резервуаре управления
    PressContactSensor *pvu7 = new PressContactSensor();

    PowerUnit *power_units = new PowerUnit(PowerUnit::INPUTS_NUM, PowerUnit::OUTPUTS_NUM);

    enum
    {
        K135_NUM_CONTACTS = 1,
        K135_ON_AUX_COMPRESSOR = 0
    };

    /// Контактор пуска вспомогательного компрессора
    Relay *K135 = new Relay(K135_NUM_CONTACTS);

    /// Двигатель вспомогательного компрессора
    DCMotor *aux_compr_motor = new DCMotor;

    /// ПВУ1 - контроль давления в магистрали пневмоблокировок и токоприёмника (232 блокировка)
    PressContactSensor *pvu1 = new PressContactSensor();

    /// Пантограф
    Pantograph_new *pantograph = new Pantograph_new();


    /// Приёмная катушка АЛСН у кабины секции
    CoilALSN *coil_ALSN = nullptr;
    // Requested equipment, not control authority (KLUB remains shadow-only).
    enum class SafetyEquipment { Classic, KlubU };
    SafetyEquipment safety_equipment = SafetyEquipment::Classic;

    // Предыдущий снимок кабины для диагностики KLUB-U (-1: ещё не опрошена).
    // Не используется в цепях управления и безопасности.
    int safety_cab_last_flags = -1;
    int safety_output_last_flags = -1; // Диагностика выходов, не управление.

    // Experimental KLUB hardware; classic safety remains authoritative.
    KLUB *klub_BEL = nullptr;
    SpeedMap *klub_speedmap = nullptr;

    /// Дешифратор АЛСН
    DecoderALSN *alsn_decoder = nullptr;

    /// Скоростемер 3СЛ-2М
    VL80SL2M *speed_meter = nullptr;

    /// Локомотивный светофор / УКБМ
    VL80SafetyDevice *safety_device = nullptr;

    /// ЭПК-150
    AutoTrainStop *epk = nullptr;

    bool rb_state = false;
    bool rbp_state = false;
    bool rbs_state = false;

    enum
    {
        NUM_RECTIFIERS = 2,
        VU1 = 0,
        VU2 = 1
    };

    enum
    {
        NUM_TRACTION_MOTORS = 4,
        TED1 = 0,
        TED2 = 1,
        TED3 = 2,
        TED4 = 3
    };

    ProtectiveDevice *main_switch = nullptr;
    VL80EKG8Zh *main_controller = nullptr;
    VL80TracTransformer *traction_transformer = nullptr;

    std::array<VL80Rectifier *, NUM_RECTIFIERS> traction_rectifier = {nullptr, nullptr};
    std::array<DCMotor *, NUM_TRACTION_MOTORS> traction_motor = {nullptr, nullptr, nullptr, nullptr};
    std::array<VL80LineContactor *, NUM_TRACTION_MOTORS> line_contactor = {nullptr, nullptr, nullptr, nullptr};

    bool traction_cmd_valid = false;
    double traction_cmd_ttl = 0.0;
    int traction_cmd_main_pos = 1;
    int traction_cmd_revers_pos = 1;
    bool traction_cmd_enable = false;
    bool traction_cmd_gv_state = false;
    bool traction_cmd_gv_return = false;

    enum
    {
        NUM_MOTOR_FANS = 4,
        FAN1_IDX = 0,
        FAN2_IDX = 1,
        FAN3_IDX = 2,
        FAN4_IDX = 3
    };

    VL80PhaseSplitter *phase_splitter = nullptr;

    std::array<ACMotorFan *, NUM_MOTOR_FANS> motor_fans =
        {nullptr, nullptr, nullptr, nullptr};

    VL80OilPump *oil_pump = nullptr;
    VL80TransformerCoolingControl *transformer_cooling_control = nullptr;
    VL80ThermalRelayTRT *trt153 = nullptr;
    VL80ThermalRelayTRT *trt155 = nullptr;

    double auxiliary_bus_voltage = 0.0;

    std::array<bool, NUM_MOTOR_FANS> fan_command =
        {false, false, false, false};

    /// Самоподхват пусковых контакторов МВ1..МВ4
    std::array<bool, NUM_MOTOR_FANS> fan_run_latch =
        {false, false, false, false};

    bool oil_pump_command = false;
    bool low_oil_temp_bypass = false;
    bool oil_pump_interlock_ok = false;
    bool transformer_cooling_interlock_ok = false;
    bool compressor_command = false;

    bool aux_cmd_valid = false;
    double aux_cmd_ttl = 0.0;
    bool aux_cmd_master = false;
    bool aux_cmd_phase_start = false;
    bool aux_cmd_compressor = false;
    bool aux_cmd_fan1 = false;
    bool aux_cmd_fan2 = false;
    bool aux_cmd_fan3 = false;
    bool aux_cmd_fan4 = false;
    bool aux_cmd_low_oil_temp = false;

    /// Защиты силовой цепи: РМТ, РП1..РП4, БРД61/62, РЗ88
    VL80ProtectionUnit *traction_protection = nullptr;

    double primary_current_estimate = 0.0;

    bool gv_protection_chain_ok = true;

    bool lk_oil_interlock_ok = false;
    bool lk_vu61_interlock_ok = false;
    bool lk_vu62_interlock_ok = false;

    std::array<bool, NUM_TRACTION_MOTORS> lk_permission =
        {false, false, false, false};

    /// ПРА-48: две независимые ветви для двух полуобмоток
    std::array<VL80TransitionReactor *, NUM_RECTIFIERS>
        transition_reactor = {nullptr, nullptr};

    /// Сглаживающие реакторы РС55 / РС56
    std::array<VL80SmoothingReactor *, NUM_RECTIFIERS>
        smoothing_reactor = {nullptr, nullptr};

    /// Напряжение после ВУ и РС-53, непосредственно на группах ТЭД
    std::array<double, NUM_RECTIFIERS>
        traction_bus_voltage = {0.0, 0.0};

    // ------------------------------------------------------
    // Этап 6.5: реостатное торможение
    // ------------------------------------------------------
    VL80BrakeSwitch *brake_switch = nullptr;
    VL80BURT125 *burt = nullptr;
    VL80VUV60 *vuv60 = nullptr;

    std::array<VL80BrakeResistor *, NUM_TRACTION_MOTORS>
        brake_resistor = {nullptr, nullptr, nullptr, nullptr};

    /// Контакторы возбуждения 46 / 47 ведущей секции
    std::array<VL80LineContactor *, 2>
        excitation_contactor = {nullptr, nullptr};

    /// Контакторы пониженной скорости 31..34
    std::array<bool, NUM_TRACTION_MOTORS>
        low_speed_contactor = {false, false, false, false};

    // Audio-only mirrors: initialize silently, never drive power circuits.
    std::array<Trigger, 22> apparatus_sound_edges;
    std::array<bool, 22> apparatus_sound_initialized{};
    // Per-section audio-only START/STOP counters, independent of physics.
    std::array<vl80_audio::AuxiliaryPowerSound, 6> auxiliary_power_sound{};
    std::array<vl80_audio::AuxiliaryPowerSound, 2> horn_sound_edges{};
    vl80_audio::WheelClatterBand wheel_clatter_band;
    std::array<vl80_audio::CouplingSound, 2> coupling_sound{};
    vl80_audio::AuxiliaryPowerSound oil_pump_sound_edges;
    vl80_audio::AuxiliaryPowerSound aux_compressor_sound_edges;
    double aux_compressor_sound_voltage = 0.0;

    int brake_force_selector_pos = 0;

    bool rheostatic_motor_mode = false;
    bool rheostatic_mode_active = false;
    bool rheostatic_brake_available = false;

    double brake_speed_kmh = 0.0;
    double brake_force_section_n = 0.0;
    double brake_force_est_total_n = 0.0;
    double brake_field_current = 0.0;
    double brake_vuv_control = 0.0;
    bool brake_low_speed_shunt = false;

    bool brake_cmd_valid = false;
    double brake_cmd_ttl = 0.0;
    int brake_cmd_position = BRAKE_POS_0;
    double brake_cmd_t_level = 0.0;
    int brake_cmd_force_selector = 0;
    double brake_cmd_field_current = 0.0;
    double brake_cmd_vuv_control = 0.0;
    bool brake_cmd_excitation_contactors = false;
    bool brake_cmd_low_speed_shunt = false;

    /// Обратная связь ведомой секции для общей регулировки пары
    double brake_remote_force_n = 0.0;
    double brake_remote_max_ia = 0.0;
    bool brake_remote_protection_trip = false;

    /// 0=нет пары, 1=ведущая, 2=ведомая
    int brake_pair_role = 0;
    unsigned int brake_rt_session = 0;
    // Только теневые снимки; не участвуют в разрешении РТ.
    std::uint32_t brake_rt_observed_session = 0;
    vl80_brake::RtShadowAdapter brake_rt_shadow;
    bool brake_rt_session_active = false;
    bool brake_rt_ack_valid = false;
    bool brake_rt_lost_demand = false;

    std::array<bool, NUM_TRACTION_MOTORS>
        rpt_trip = {false, false, false, false};
    bool rtv2_trip = false;
    bool rtv1_trip = false;
    bool rt_protection_trip = false;

    /// На 6.5 только диагностический запрос.
    bool pneumatic_substitution_request = false;

    /// Этап 6.6: взаимодействие РТ и пневматических тормозов
    VL80BrakeInteraction *brake_interaction = nullptr;

    // ------------------------------------------------------
    // Этап 6.7: тепловая модель силового оборудования
    // ------------------------------------------------------
    std::array<VL80ThermalNode *, NUM_TRACTION_MOTORS>
        ted_thermal = {nullptr, nullptr, nullptr, nullptr};

    std::array<VL80ThermalNode *, NUM_RECTIFIERS>
        vu_thermal = {nullptr, nullptr};

    VL80ThermalNode *pra_thermal = nullptr;

    std::array<VL80ThermalNode *, NUM_RECTIFIERS>
        rs_thermal = {nullptr, nullptr};

    std::array<VL80ThermalNode *, NUM_TRACTION_MOTORS>
        brake_resistor_thermal = {nullptr, nullptr, nullptr, nullptr};

    bool thermal_warning_any = false;
    bool thermal_critical_any = false;
    bool thermal_cooling_fault_any = false;
    bool thermal_outlet_limit_any = false;

    bool traction_thermal_healthy = true;
    bool rheostatic_thermal_healthy = true;
    bool thermal_power_limit_requested = false;

    double thermal_power_limit_factor = 1.0;
    double thermal_total_loss_w = 0.0;
    double thermal_total_cooling_w = 0.0;

    // После РТ охлаждение БТР сохраняется 1-2 мин.
    double brake_resistor_aftercool_time_s = 120.0;
    double brake_resistor_aftercool_remaining_s = 0.0;

    /// Этап 6.8: fault model силового оборудования
    VL80FaultModel *fault_model = nullptr;

    // Инициализация:
    /// Инициализация подсистем секции электровоза
    void initialization() override;

    /// Инициализация связей системы многих единиц (СМЕ)
    void initSME(const QString &modules_dir, const QString &custom_cfg_dir);

    /// Инициализация сцепных устройств
    void initCouplings(const QString &modules_dir, const QString &custom_cfg_dir);

    /// Инициализация питательной магистрали
    void initPneumoSupply(const QString &modules_dir, const QString &custom_cfg_dir);

    /// КЭБ / ВУП1 / ВУП2 / ЭПВ1 / пневматическое замещение
    void initBrakeInteraction(const QString &modules_dir,
                              const QString &custom_cfg_dir);

    /// Инициализация приборов управления тормозами
    void initBrakesControl(const QString &modules_dir, const QString &custom_cfg_dir);

    /// Инициализация тормозного оборудования
    void initBrakesEquipment(const QString &modules_dir, const QString &custom_cfg_dir);

    /// Инициализация подсистемы питания цепей управления
    void initPowerControlCircuit(const QString &modules_dir, const QString &custom_cfg_dir);

    /// Инициализация приборов безопасности
    void initSafetyDevices(const QString &modules_dir,
                           const QString &custom_cfg_dir);

    /// Инициализация вспомогательных машин
    void initAuxMachines(const QString &modules_dir,
                         const QString &custom_cfg_dir);

    /// Инициализация реостатного тормоза
    void initRheostaticBrake(const QString &modules_dir,
                             const QString &custom_cfg_dir);

    /// Fault model и аварийные режимы
    void initFaultModel(const QString &modules_dir,
                        const QString &custom_cfg_dir);

    /// Тепловая модель силового оборудования
    void initThermalPower(const QString &modules_dir,
                          const QString &custom_cfg_dir);

    /// Инициализация силовой тяговой цепи ВЛ80С
    void initTractionPower(const QString &modules_dir,
                           const QString &custom_cfg_dir);

    /// Инициализация силовых цепей
    void initPowerCircuit(const QString &modules_dir, const QString &custom_cfg_dir);

    // Симуляция:
    /// Предварительные расчёты перед симуляцией
    void preStep(const double& t) override;

    /// Предварительный расчёт координат сцепных устройств
    void preStepCouplings(double t);

    /// Шаг симуляции всех систем электровоза
    void step(const double& t, const double& dt) override;

    enum
    {
        CAB1 = 0,
        CABS_NUM = 1,
        COMMON = CABS_NUM
    };

    /// Применить команды нового IOController к аппаратам кабины
    void stepControls(const double &t, const double &dt);
    void applyAnglecockControls();
    void initShutoffControls();
    void applyShutoffControls();
    void initOperatingRodControls();
    int operatingRodCommand(int id) const;
    void initHoseControls();
    int hoseCommand(int id) const;
    void applyHoseControl(int id, PneumoHose *hose);

    /// Нормализованный OUT-слой для внешних клиентов
    void stepNormalizedOutput();

    bool isIOControlEnabled() const;
    bool isNativeControlInputsActive() const;
    void initNativeControlInputs();
    bool native_controls_ready = false;
    int native_control_schema = 0;
    float controlValue(int id, float fallback = 0.0f) const;
    bool controlBool(int id, bool fallback = false) const;

    /// Моделирование сигналов системы многих единиц (СМЕ)
    void stepSME(double t, double dt);

    // Снимок перед публикацией команд СМЕ (только диагностика).
    void observeSafetyCab();

    /// Моделирование сцепных устройств
    void stepCouplings(double t, double dt);

    /// Моделирование питательной магистрали
    void stepPneumoSupply(double t, double dt);

    /// Моделирование приборов управления тормозами
    void stepBrakesControl(double t, double dt);

    /// Моделирование тормозного оборудования
    void stepBrakesEquipment(double t, double dt);

    /// Моделирование подсистемы питания цепей управления
    void stepPowerControlCircuit(double t, double dt);

    /// Моделирование силовых цепей
    void stepPowerCircuit(double t, double dt);

    /// Моделирование приборов безопасности
    void stepSafetyDevices(const double &t, const double &dt);

    // Single authority boundary. Classic behavior until KLUB selection is validated.
    bool safetyEPKPowered();
    bool safetyTractionAllowed();

    /// Нормализованный OUT приборов безопасности
    void stepSafetyOutput();

    void updateTractionSME();
    void updateAuxSME();
    void updateBrakeSME();
    /// Возвращает true, если силовой контур в этом кадре
    /// принадлежит реостатному тормозу / переходу 49-50.
    bool stepRheostaticBrake(const double &t, const double &dt);

    void setTractionMotorsRheostaticMode(bool enabled);
    double getRheostaticBrakeSpeedKmh() const;
    double calculateSectionRheostaticBrakeForceN() const;
    void resetRheostaticProtectionIfAllowed();

    void stepTractionPower(const double &t, const double &dt);
    void stepAuxMachines(const double &t, const double &dt);
    void stepThermalPower(const double &t, const double &dt);
    void stepFaultModel(const double &t, const double &dt);
    void stepTractionOutput();
    void stepAuxOutput();
    int tractionDirection() const;
    double tractionFieldBeta() const;

    double estimatePrimaryTractionCurrent() const;
    void updateTractionProtectionInputs(bool reset_command);
    void stepProtectionOutput();
    /// Detailed EKG/PRA/RS-53 normalized OUT
    void stepEKGCommutationOutput();
    void stepRheostaticBrakeOutput();
    void stepBrakeInteractionOutput();
    void stepThermalOutput();
    void stepFaultOutput();
    void stepTransformerElectricalOutput();
    void stepTransformerCoolingOutput();
    void stepOilPumpProtectionOutput();
    void stepNB418K6Output();
    void stepNB418K6ThermalOutput();

    /// Вывод сигналов анимаций
    void stepSignalsOutput(double t, double dt);

    /// Вывод сигналов озвучки
    void stepSoundSignalsOutput(double t, double dt);

    /// Отладочный вывод
    void stepDebugPrint(double t, double dt);
};

#endif // VL80S_H