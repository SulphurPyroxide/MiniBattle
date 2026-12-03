//
// Created by sirbl on 16/11/2026.
//

#ifndef GAMEOFCHANCE_ITEMSENTITIES_H
#define GAMEOFCHANCE_ITEMSENTITIES_H
#include <string>
#include <vector>

class Player {
    public:
        float health;
        float base_damage;
        float damage_mult;
        float damage_resist;

        [[nodiscard]] float playerAttack() const;

        explicit Player(float ph,float pbd,float pdm, float pdr);
};

class Enemy {
    public:
        std::string name;
        float health;
        float damage_mult;
        int base_damage;
        bool heavy_attack;

        explicit Enemy(std::string en,float eh,int ebd,float edm, bool har);

        [[nodiscard]] float enemyAttack() const;
};

class item {
    public:
        std::string name;
        std::string description;
        bool DiffAffect;
        float value;
        int quantity;

        explicit item(std::string  in, std::string  id, float v,int qn,bool da);

        [[nodiscard]] float itemUse() const;
        void quantityCheck();
};

void invPopulate(std::vector<item>& inv,const std::vector<item*>& ipool);


///on hold for the moment
void selectItem(std::string i_name);


inline item healPotion("Healing potion", "One swig of this should get you back into shape!",75,0, true);

inline item strengthPotion("Strength potion", "One swig of this and nothing shall stand in your way!", 1.5,0, false);

inline std::vector<item> playerInv;

inline std::vector ItemPool = {&healPotion,&strengthPotion};

inline Enemy GoblinKing("King evil III",200,30,0.00,false);

inline Player Knave(125,25,1.00,0.00);
#endif //GAMEOFCHANCE_ITEMSENTITIES_H
