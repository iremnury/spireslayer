#ifndef FIGHT_H
#define FIGHT_H

#include "state.h"

int can_defeat_enemy(const GameState *state, const char *enemy);
void apply_fight_victory_effects(GameState *state, const char *enemy);

#endif

