//
// Created by sirbl on 16/11/2026.
//

#ifndef GAMEOFCHANCE_ITEMSENTITIES_H
#define GAMEOFCHANCE_ITEMSENTITIES_H
#include <string>

class Player {
    public:
        float p_health;
        float pb_damage;
        float pd_mult;
        float pd_resist;

        float pDealDamage() const;

        explicit Player(float ph,float pbd,float pdm, float pdr);
};

class Enemy {
    public:
        std::string e_name;
        float e_health;
        float ed_mult;
        int eb_damage;
        bool hAttackReady;

        explicit Enemy(const std::string& en,float eh,int ebd,float edm, bool har);

        float eDealDamage() const;
};

class item {
    public:
        std::string i_name;
        std::string i_description;

        explicit item(std::string in,std::string id);

        int itemUse();
};

class i_healpot{
    public:
        std::string i_name;
        std::string i_description;
        float h_value;

        i_healpot(const std::string &in, const std::string &id, float hv);

        float itemUse();
};

class i_strpot{
    public:
        std::string i_description;
        std::string i_name;
        float s_bonus;

        i_strpot(const std::string &in, const std::string &id, float dmgm);


        float itemUse(float dmgmult);
};

inline i_healpot healPotion("Healing potion", "One swig of this should get you back into shape!",75);

inline i_strpot strengthPotion("Strength potion", "One swig of this and nothing shall stand in your way!", 1.5);

inline Enemy GoblinKing("King evil III",250,30,0.00,false);

inline Player Knave(125,20,1.00,0.00);
#endif //GAMEOFCHANCE_ITEMSENTITIES_H
