#ifndef QUERY_H
#define QUERY_H

#include "state.h"

void print_deck(const GameState *state);
void print_relics(const GameState *state);
void print_potions(const GameState *state);
void print_effective_against(const GameState *state, const char *enemy);
void print_exhausts(const GameState *state);

#endif

