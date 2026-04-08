#ifndef QUERY_H
#define QUERY_H

#include "state.h"

// prints the deck in sorted output format
void print_deck(const GameState *state);

// prints owned relics in sorted order
void print_relics(const GameState *state);

// prints potion counts in sorted order
void print_potions(const GameState *state);

// prints all known effective counters for an enemy
void print_effective_against(const GameState *state, const char *enemy);

// prints all cards marked as exhaust
void print_exhausts(const GameState *state);

#endif

