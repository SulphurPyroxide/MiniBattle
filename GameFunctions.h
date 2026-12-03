
#ifndef GAMEOFCHANCE_GAMEFUNCTIONS_H
#define GAMEOFCHANCE_GAMEFUNCTIONS_H
#include <random>
#include <string>

bool eDeathCheck(); ///enemy death
bool pDeathCheck(); ///player death
bool runCheck(); ///running from battle
void turnCheck(int Tleft);

enum class difficulty {
    easy,
    normal,
    hard
};

inline int player_TurnsLeft = 1;
inline int enemy_TurnsLeft = 0;
inline std::string CurrentTurn;

inline difficulty currentDifficulty;
float getDiffModifer();
difficulty checkDifficulty(const std::string &diff);

int getRand(int min,int max);
#endif //GAMEOFCHANCE_GAMEFUNCTIONS_H
