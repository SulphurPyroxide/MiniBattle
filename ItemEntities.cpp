#include "GameFunctions.h"
#include "ItemsEntities.h"

Player::Player(const float ph, const float pbd, const float pdm, const float pdr) {
    p_health = ph;
    pb_damage = pbd;
    pd_mult = pdm;
    pd_resist = pdr;
}

float Player::pDealDamage() const {
    float CritMult = 1;
    if (getRand(1,6) == 6) {
        CritMult *= 3;
    }
    return std::round(static_cast<float>(pb_damage * CritMult) * pd_mult);
}

Enemy::Enemy(const std::string& en,const float eh, const int ebd, float edm, const bool har) {
    e_name = en;
    e_health = eh;
    eb_damage = ebd;
    ed_mult = edm;
    hAttackReady = har;
}

float Enemy::eDealDamage() const {
    return std::round(static_cast<float>(eb_damage) * (getDiffModifer() + ed_mult) / (Knave.pd_resist + 1));
}

i_healpot::i_healpot(const std::string &in, const std::string &id, const float hv) {
    i_name = in;
    i_description = id;
    h_value = hv;
}

float i_healpot::itemUse() {
    return std::round(healPotion.h_value / getDiffModifer());
}

i_strpot::i_strpot(const std::string &in, const std::string &id, const float dmgm) {
    i_name = in;
    i_description = id;
    s_bonus = dmgm;
}

float i_strpot::itemUse(float dmgmult) {
    return strengthPotion.s_bonus;
}