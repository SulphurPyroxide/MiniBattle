#include "GameFunctions.h"
#include "ItemsEntities.h"
#include <utility>
#include <vector>
#include <print>



float Player::playerAttack() const {
    float CritMult = 1;
    if (getRand(6,6) == 6) {
        CritMult *= 3;
    }
    return std::round(base_damage * CritMult * damage_mult);
}

Player::Player(const float ph, const float pbd, const float pdm, const float pdr)
    : health(ph),base_damage(pbd),damage_mult(pdm),damage_resist(pdr)
    {}

Enemy::Enemy(std::string en,const float eh, const int ebd, const float edm, const bool har)
    : name(std::move(en)), health(eh),damage_mult(edm),base_damage(ebd),heavy_attack(har)
{}

float Enemy::enemyAttack() const {
    return std::round(static_cast<float>(base_damage) * (getDiffModifer() + damage_mult) / (Knave.damage_resist + 1));
}

item::item(std::string in, std::string id, const float v, const int qn, const bool da)
    : name(std::move(in)), description(std::move(id)), DiffAffect(da), value(v), quantity(qn)
{}

float item::itemUse() const {
    ///this is very hacky and the inventory system could be done WAY better but I digress
    if (this->DiffAffect) {
        return std::round(this->value / getDiffModifer());
    }
    return this->value;
}

///smth about quantity is broken.
///no clue as to why but someone smarter than me could probably figure it out
void item::quantityCheck() {
    this->quantity -= 1;
    for (auto it = playerInv.begin(); it != playerInv.end(); ++it) {
        std::println("name: {}\nquantity: {}",it->name,it->quantity);
        if (it->quantity <= 0) {
            playerInv.erase(it);
        }
    }
}

void invPopulate(std::vector<item>& inv,const std::vector<item*>& ipool) {
    for (item* i : ipool) {
        i->quantity = getRand(0,3);
        if (i->quantity > 0) {
            inv.insert(inv.begin(),*i);
        }
    }
}
