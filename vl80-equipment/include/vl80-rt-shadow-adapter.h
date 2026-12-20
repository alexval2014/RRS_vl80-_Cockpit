#pragma once
#include "vl80-rt-preparation.h"
#include <cstdint>

namespace vl80_brake
{
// Снимок входов модели; только чтение, без управления силовой цепью.
// Числа положений соответствуют KM84: 0, P, PT, T.
enum class RtSource { None, Master, Follower };
struct RtShadowSnapshot
{
    RtSource source = RtSource::None;
    std::uint32_t session = 0; // 0 — сессия отсутствует
    bool command_valid = false;
    int position = 0;
    bool pair_present = false;
    bool source_permitted = false; // роль/реверсор/TTL, не ACK
    bool actual_ack = false;       // ведущий: ACK; ведомый: принятая команда
    bool master_key = false;
    bool lost_demand = false;
    bool emergency = false;
    bool gv_on = false;
    bool vup1_closed = false;
    bool vup2_closed = false;
    bool protection_trip = false;
    bool apparatus_fault = false;
    bool aux_permitted = false;   // BP > .28, масло, вентиляторы
    bool ekg_zero = false;
    bool switch_brake = false;
    bool excitation_closed = false;
    bool brake_motor_mode = false;
    bool all_lk_closed = false;
    // Сравнение с прежней логикой, НЕ вход hard_fault и не сброс эпизода.
    bool legacy_request = false;
    bool legacy_latch = false;
    bool gv_return = false;
};

struct RtShadowObservation
{
    RtShadowSnapshot raw;
    RtPreparationInput input;
};

// Сохраняет историю ACK до PT/T, но только для наблюдаемой роли/сессии.
// Не назначает сроки и не вызывает автомат: рабочая модель пока собирает
// снимки. Стенд может передать input в RtPreparation со своими сроками.
class RtShadowAdapter
{
public:
    RtShadowObservation before{}, after{};

    void beginStep(const RtShadowSnapshot &s) { before = sample(s); }
    void endStep(const RtShadowSnapshot &s) { after = sample(s); }

private:
    RtSource last_source = RtSource::None;
    std::uint32_t last_session = 0;
    bool ack_seen = false;
    bool episode = false;
    RtSource episode_source = RtSource::None;
    std::uint32_t episode_session = 0;

    RtShadowObservation sample(const RtShadowSnapshot &s)
    {
        RtPreparationInput i;
        const bool identity = s.source != RtSource::None &&
            s.pair_present && s.session != 0 && s.source_permitted;
        if (!identity || s.source != last_source || s.session != last_session)
            ack_seen = false;
        last_source = identity ? s.source : RtSource::None;
        last_session = identity ? s.session : 0;

        // Ноль ведущего допустим даже с отключённой парой.
        // Ведомый без принятого источника не может дать валидный ноль.
        i.command_valid = s.command_valid && s.source_permitted &&
            (s.source == RtSource::Master || (s.source == RtSource::Follower && identity)) &&
            s.position >= 0 && s.position <= 3;
        i.service_demand = i.command_valid && s.position >= 2;
        i.explicit_zero = i.command_valid && s.position == 0;
        i.emergency = s.emergency;
        i.pair_present = s.pair_present && s.session != 0;
        i.ack = identity && i.command_valid && s.actual_ack;
        i.ack_previously_seen = ack_seen;
        if (i.ack) ack_seen = true;

        // Новый ненулевой источник не продолжает старый тормозной эпизод.
        // При пропаже кадра в P после PT также не теряем факт эпизода.
        // Валидный ноль новой роли может снять диагностический эпизод:
        // это явно выбранная политика прототипа, не изменение управления.
        const bool changed = episode && identity &&
            (episode_source != s.source || episode_session != s.session);
        i.lost_demand = s.lost_demand ||
            (episode && !i.command_valid) ||
            (changed && !i.explicit_zero);
        if (i.explicit_zero && !i.lost_demand && !i.emergency)
            episode = false;
        else if (!episode && (i.service_demand || i.lost_demand)) {
            episode = true;
            episode_source = s.source;
            episode_session = s.session;
        }

        i.hard_fault = !s.gv_on || !s.vup1_closed || !s.vup2_closed ||
            s.protection_trip || s.apparatus_fault || !s.aux_permitted ||
            (s.source == RtSource::Master && !s.master_key);
        i.switch_ready = s.ekg_zero && s.switch_brake;
        i.excitation_ready = i.switch_ready && identity && s.excitation_closed;
        i.lk_ready = i.excitation_ready && s.brake_motor_mode && s.all_lk_closed;
        return {s, i};
    }
};
}
