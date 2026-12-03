#include "GameFunctions.h"
#include <iterator>
#include <print>
#include <vector>
#include "ItemsEntities.h"

int getRand(const int min, const int max) {
    std::random_device seed;
    std::uniform_int_distribution<int> rand(min,max);
    return rand(seed);
}

bool eDeathCheck() {
    return GoblinKing.health <= 0;
}

bool pDeathCheck() {
    return Knave.health <= 0;
}

bool runCheck() {
    return getRand(1,2) == 2;
}

///when checking for the end of enemy turns, just put e_Turnsleft as the parameter
void turnCheck(const int Tleft) {
    if (eDeathCheck() && pDeathCheck()) {
        return;
    }

    if (Tleft <= 0 && CurrentTurn != "Enemy") {
        CurrentTurn = "Enemy";
        enemy_TurnsLeft = 1;

        std::println("Enemy's turn!");
        std::println("Enemy health: {}\n", GoblinKing.health);
    }else{
        CurrentTurn = "Player";
        player_TurnsLeft = 1;
        Knave.damage_resist = 0.00;

        std::println("Your turn!");
        std::println("Your health: {}\n",Knave.health);
    }
}


float getDiffModifer() {
    switch (currentDifficulty) {
        case difficulty::easy: {
            return 0.75;
        }

        case difficulty::normal: {
            return 1.00;
        }

        case difficulty::hard: {
            return 1.25;
        }

        default: {
            return 1.00;
        }
    }
}

///has effects on enemy damage and the healing that you recieve.
difficulty checkDifficulty(const std::string &diff) {
    if (diff == "easy") {
        return difficulty::easy;
    }

    if (diff == "normal") {
        return difficulty::normal;
    }

    if (diff == "hard") {
        return difficulty::hard;
    }

    return difficulty::normal; ///todo: implement validation at some point.
}
