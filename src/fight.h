#ifndef FIGHT_H
#define FIGHT_H

#include "state.h"

// checks whether the current inventory is enough to beat the enemy
int can_defeat_enemy(const GameState *state, const char *enemy);

// applies potion/exhaust/defeated effects after a successful fight
void apply_fight_victory_effects(GameState *state, const char *enemy);

#endif

