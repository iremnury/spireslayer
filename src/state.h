#ifndef STATE_H
#define STATE_H
#include "constants.h"

typedef struct {
    char *name;
    int base_count;
    int upgraded_count;
} CardEntry;

typedef struct {
    char *name;
} RelicEntry;

typedef struct {
    char *name;
    int count;
} PotionEntry;

typedef struct {
    char type[8];
    char *name;
} CounterEntry;

typedef struct {
    char *enemy;
    CounterEntry *counters;
    int counter_count;
    int counter_capacity;
} CodexEntry;

typedef struct {
    char *enemy;
    int count;
} DefeatedEntry;

typedef struct {
    char *name;
} ExhaustEntry;

typedef struct {
    int gold;
    int current_hp;
    int max_hp;
    int floor;
    char current_room[16];

    CardEntry *cards;
    int card_count;
    int card_capacity;

    RelicEntry *relics;
    int relic_count;
    int relic_capacity;

    PotionEntry potions[3];
    int potion_type_count;
    int total_potion_count;

    CodexEntry *codex;
    int codex_count;
    int codex_capacity;

    DefeatedEntry *defeated;
    int defeated_count;
    int defeated_capacity;

    ExhaustEntry *exhausts;
    int exhaust_count;
    int exhaust_capacity;

} GameState;

void init_game_state(GameState *state);
void free_game_state(GameState *state);

// card helpers
int find_card_index(const GameState *state, const char *name);
int total_card_count(const GameState *state, const char *name);
int total_upgraded_card_count(const GameState *state, const char *name);
int add_card(GameState *state, const char *name);
int remove_card_copy(GameState *state, const char *name);
int remove_upgraded_card_copy(GameState *state, const char *name);
int upgrade_card_copy(GameState *state, const char *name);

// relic helpers
int find_relic_index(const GameState *state, const char *name);
int has_relic(const GameState *state, const char *name);
int add_relic(GameState *state, const char *name);

// potion helpers
int find_potion_index(const GameState *state, const char *name);
int potion_count(const GameState *state, const char *name);
int add_potion(GameState *state, const char *name);
int discard_potion_copy(GameState *state, const char *name);

// exhaust helpers
int is_exhaust_card(const GameState *state, const char *name);
int add_exhaust_tag(GameState *state, const char *name);

// defeated helpers
int find_defeated_index(const GameState *state, const char *enemy);
int defeated_count_of(const GameState *state, const char *enemy);
void increment_defeated(GameState *state, const char *enemy);

// codex helpers
int find_codex_index(const GameState *state, const char *enemy);
int add_codex_counter(GameState *state, const char *enemy, const char *type, const char *name);

int remove_any_card_copy_prefer_base(GameState *state, const char *name);

#endif


