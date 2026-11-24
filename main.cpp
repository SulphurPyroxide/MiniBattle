#include <iostream>
#include <print>
#include <random>
#include "GameFunctions.h"
#include "ItemsEntities.h"

///the object of the enemy you are battling goes here
static Enemy opponent = GoblinKing;

int main() {
    std::string g_difficulty;
    std::println("Please select a difficulty");
    std::cin >> g_difficulty;

    currentDifficulty = checkDifficulty(g_difficulty);
    turnCheck(p_TurnsLeft);

    ///i feel this is a bit messy right now, will come back to this later.
    while (!(pDeathCheck()) && !(eDeathCheck())) {
        auto* pAction = new std::string;
        std::println("Enter an action (attack, run, use item or block)");
        std::cin >> *pAction;

        ///validation check
        if (*pAction != "attack" && *pAction != "run" && *pAction != "use item" && *pAction != "block") {
            std::println("invalid action\n");
            delete pAction;
            continue;
        }

        if (*pAction == "attack") {
            const float dealtDamageP = Knave.pDealDamage();
            GoblinKing.e_health -= dealtDamageP;
            std::println("You deal {} damage to {}!\n",dealtDamageP,GoblinKing.e_name);

            if (dealtDamageP == (Knave.pb_damage * Knave.pd_mult) * 3) {
                std::println("Critical strike!\n");
            }

            p_TurnsLeft -= 1;
            turnCheck(p_TurnsLeft);
        }

        if (*pAction == "run") {
            if (runCheck()) {
                std::println("You escaped");
                delete pAction;
                break;
            }
            p_TurnsLeft -= 1;
            std::println("You failed to escape.\n");
            turnCheck(p_TurnsLeft);
        }

        if (*pAction == "block") {
            Knave.pd_resist += 1.5;
            std::println("You raise your guard...\n");

            p_TurnsLeft = 0;
            turnCheck(p_TurnsLeft);
        }

        delete pAction;


        ///enemy turn
        if (CurrentTurn == "Enemy" && !(opponent.hAttackReady)) {
            int eAction = getRand(3,3);
            switch (eAction) {

                default : { ///basic attack
                    std::println("{} takes a swing at you!\n",opponent.e_name);
                    const float dealtDamageE = opponent.eDealDamage();

                    Knave.p_health -= dealtDamageE;
                    std::println("you take {} damage!", dealtDamageE);
                    break;
                }

                case 3: { ///powerful attack that takes a turn to unleash
                    std::println("{} prepares for a powerful attack...\n",opponent.e_name);
                    opponent.ed_mult = 2.00;
                    opponent.hAttackReady = true;
                    break;
                }

                case 4: { ///placeholder, debating on a block move or a heal
                    std::println("{} thinks about its next action...\n",opponent.e_name);
                    break;
                }
            }
            e_TurnsLeft -= 1;
            turnCheck(e_TurnsLeft);
        }

        if (CurrentTurn == "Enemy" && opponent.hAttackReady) {
            std::println("{} puts everything they have into one mighty blow!",opponent.e_name);
            const float hDamageE = opponent.eDealDamage();

            Knave.p_health -= hDamageE;
            std::println("you take {} damage!",hDamageE);

            opponent.ed_mult = 0.00;
            e_TurnsLeft -= 1;
            turnCheck(e_TurnsLeft);
        }
    }

    if (pDeathCheck()) {
        std::println("You have been slain");
    }else if (eDeathCheck()) {
        std::println("{} has been slain! You are victorious!", GoblinKing.e_name);
    }
}