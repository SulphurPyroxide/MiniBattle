#include <iostream>
#include <print>
#include "GameFunctions.h"
#include "ItemsEntities.h"

///the object of the enemy you are battling goes here
static Enemy opponent = GoblinKing;

///TODO:
///Finish the item system: implement usage and depletion
///kill myself

int main() {
    std::string g_difficulty;
    std::println("Please select a difficulty");
    std::cin >> g_difficulty;

    currentDifficulty = checkDifficulty(g_difficulty);

    invPopulate(playerInv,ItemPool);
    turnCheck(player_TurnsLeft);

    ///i feel this is a bit messy right now, will come back to this later.
    ///main game loop
    while (!(pDeathCheck()) && !(eDeathCheck())) {
        std::string action;
        std::println("Enter an action (attack, run, item or block)");
        std::cin >> action;

        ///validation check
        if (action != "attack" && action != "run" && action != "item" && action != "block") {
            std::println("invalid action\n");
            continue;
        }

        if (action == "attack") {
            const float dealtDamage = Knave.playerAttack();
            GoblinKing.health -= dealtDamage;
            std::println("You deal {} damage to {}!\n",dealtDamage,GoblinKing.name);

            if (dealtDamage == (Knave.base_damage * Knave.damage_mult) * 3) {
                std::println("Critical strike!\n");
            }

            player_TurnsLeft -= 1;
            turnCheck(player_TurnsLeft);
        }

        if (action == "run") {
            if (runCheck()) {
                std::println("You escaped");
                break;
            }
            player_TurnsLeft -= 1;
            std::println("You failed to escape.\n");
            turnCheck(player_TurnsLeft);
        }

        ///make a function that takes a string as a parameter and uses it to choose an item
        ///somebody save me from this dogshit that i have wrote
        if (action == "item") {
            std::println("Which item would you like to use?\n\nItems in inventory:");
            for (item i : playerInv) {
                std::println("{}    ({} in inventory)\n\n{}\n",i.name, i.quantity,i.description);
            }

            std::string player_ItemSelect;
            std::cin >> player_ItemSelect;

            if (player_ItemSelect == "health") {
                const float HealthGain = healPotion.itemUse();
                Knave.health += HealthGain;
                healPotion.quantityCheck();

                std::println("You heal {} health!",HealthGain);
            }

            if (player_ItemSelect == "strength") {
                const float MultGain = strengthPotion.itemUse();
                Knave.damage_mult += MultGain;
                strengthPotion.quantityCheck();

                std::println("You feel a surge of strength within you!");
            }


            player_TurnsLeft -= 1;
            turnCheck(player_TurnsLeft);
        }

        if (action == "block") {
            Knave.damage_resist += 1.5;
            std::println("You raise your guard and plant your feet firmly in the ground...\n");

            player_TurnsLeft = 0;
            turnCheck(player_TurnsLeft);
        }



        ///enemy turn
        if (CurrentTurn == "Enemy" && !(opponent.heavy_attack)) {
            switch (getRand(1,4)) {

                default : { ///basic attack
                    std::println("{} takes a swing at you!\n",opponent.name);
                    const float dealtDamageE = opponent.enemyAttack();

                    Knave.health -= dealtDamageE;
                    std::println("you take {} damage!", dealtDamageE);
                    break;
                }

                case 3: { ///powerful attack that takes a turn to unleash
                    std::println("{} prepares for a powerful attack...\n",opponent.name);
                    opponent.damage_mult = 2.00;
                    opponent.heavy_attack = true;
                    break;
                }

                case 4: { ///placeholder, debating on a block move or a heal
                    std::println("{} thinks about its next action...\n",opponent.name);
                    break;
                }
            }
            enemy_TurnsLeft -= 1;
            turnCheck(enemy_TurnsLeft);
        }

        ///enemy heavy attack
        if (CurrentTurn == "Enemy" && opponent.heavy_attack) {
            std::println("{} puts everything they have into one mighty blow!",opponent.name);
            const float hDamageE = opponent.enemyAttack();

            Knave.health -= hDamageE;
            std::println("you take {} damage!",hDamageE);

            opponent.damage_mult = 0.00;
            opponent.heavy_attack = false;
            enemy_TurnsLeft -= 1;
            turnCheck(enemy_TurnsLeft);
        }
    }

    ///Keep this bit for checking break conditions.
    if (pDeathCheck()) {
        std::println("You have been slain");
    }else if (eDeathCheck()) {
        std::println("{} has been slain! You are victorious!", GoblinKing.name);
    }
}
