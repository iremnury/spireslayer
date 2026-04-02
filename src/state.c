#include <string.h>
#include "state.h"
#include "constants.h"

void init_game_state(GameState *state) {
    state->gold = 0;
    state->current_hp = 80;
    state->max_hp = 80;
    state->floor = 0;
    strcpy(state->current_room, "NONE");

    state->card_count = 0;
    state->relic_count = 0;
    state->potion_type_count = 0;
    state->total_potion_count = 0;
    state->codex_count = 0;
    state->defeated_count = 0;
    state->exhaust_count = 0;
}

int find_card_index(const GameState *state, const char *name) {
    int i;
    for (i = 0; i < state->card_count; i++) {
        if (strcmp(state->cards[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int total_card_count(const GameState *state, const char *name) {
    int idx = find_card_index(state, name);
    if (idx == -1) return 0;
    return state->cards[idx].base_count;
}

int total_upgraded_card_count(const GameState *state, const char *name) {
    int idx = find_card_index(state, name);
    if (idx == -1) return 0;
    return state->cards[idx].upgraded_count;
}

int add_card(GameState *state, const char *name) {
    
/*
    if (state->card_count >= state->card_capacity) {
        int new_capacity = state->card_capacity * 2;
        CardEntry *tmp = realloc(state->cards, new_capacity * sizeof(CardEntry));
        if (tmp == NULL) return 0;
        state->cards = tmp;
        state->card_capacity = new_capacity;
    }
*/
    int idx = find_card_index(state, name);

    if (idx == -1) {
        if (state->card_count >= MAX_ENTRIES) return 0;

        idx = state->card_count++;
        strcpy(state->cards[idx].name, name);
        state->cards[idx].base_count = 0;
        state->cards[idx].upgraded_count = 0;
    }

    state->cards[idx].base_count++;
    return 1;
}



int remove_card_copy(GameState *state, const char *name) {
    int idx = find_card_index(state, name);

    if (idx == -1 || state->cards[idx].base_count <= 0) {
        return 0;
    }

    state->cards[idx].base_count--;
    return 1;
}

int remove_upgraded_card_copy(GameState *state, const char *name) {
    int idx = find_card_index(state, name);

    if (idx == -1 || state->cards[idx].upgraded_count <= 0) {
        return 0;
    }

    state->cards[idx].upgraded_count--;
    return 1;
}

int upgrade_card_copy(GameState *state, const char *name) {
    int idx = find_card_index(state, name);

    if (idx == -1 || state->cards[idx].base_count <= 0) {
        return 0;
    }

    state->cards[idx].base_count--;
    state->cards[idx].upgraded_count++;
    return 1;
}

int find_relic_index(const GameState *state, const char *name) {
    int i;
    for (i = 0; i < state->relic_count; i++) {
        if (strcmp(state->relics[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int has_relic(const GameState *state, const char *name) {
    return find_relic_index(state, name) != -1;
}

int add_relic(GameState *state, const char *name) {
    if (has_relic(state, name)) {
        return 0;
    }

    if (state->relic_count >= MAX_ENTRIES) {
        return 0;
    }

    strcpy(state->relics[state->relic_count].name, name);
    state->relic_count++;
    return 1;
}

int find_potion_index(const GameState *state, const char *name) {
    int i;
    for (i = 0; i < state->potion_type_count; i++) {
        if (strcmp(state->potions[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int potion_count(const GameState *state, const char *name) {
    int idx = find_potion_index(state, name);
    if (idx == -1) return 0;
    return state->potions[idx].count;
}

int add_potion(GameState *state, const char *name) {
    int idx;

    // belt capacity = 3 
    if (state->total_potion_count >= 3) {
        return 0;
    }

    idx = find_potion_index(state, name);

    if (idx == -1) {
        if (state->potion_type_count >= MAX_ENTRIES) return 0;

        idx = state->potion_type_count++;
        strcpy(state->potions[idx].name, name);
        state->potions[idx].count = 0;
    }

    state->potions[idx].count++;
    state->total_potion_count++;
    return 1;
}

int discard_potion_copy(GameState *state, const char *name) {
    int idx = find_potion_index(state, name);

    if (idx == -1 || state->potions[idx].count <= 0) {
        return 0;
    }

    state->potions[idx].count--;
    state->total_potion_count--;
    return 1;
}

int is_exhaust_card(const GameState *state, const char *name) {
    int i;
    for (i = 0; i < state->exhaust_count; i++) {
        if (strcmp(state->exhausts[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

int add_exhaust_tag(GameState *state, const char *name) {
    if (is_exhaust_card(state, name)) {
        return 0;
    }

    if (state->exhaust_count >= MAX_ENTRIES) {
        return 0;
    }

    strcpy(state->exhausts[state->exhaust_count].name, name);
    state->exhaust_count++;
    return 1;
}

int find_defeated_index(const GameState *state, const char *enemy) {
    int i;
    for (i = 0; i < state->defeated_count; i++) {
        if (strcmp(state->defeated[i].enemy, enemy) == 0) {
            return i;
        }
    }
    return -1;
}

int defeated_count_of(const GameState *state, const char *enemy) {
    int idx = find_defeated_index(state, enemy);
    if (idx == -1) return 0;
    return state->defeated[idx].count;
}

void increment_defeated(GameState *state, const char *enemy) {
    int idx = find_defeated_index(state, enemy);

    if (idx == -1) {
        if (state->defeated_count >= MAX_ENTRIES) return;

        idx = state->defeated_count++;
        strcpy(state->defeated[idx].enemy, enemy);
        state->defeated[idx].count = 0;
    }

    state->defeated[idx].count++;
}

int find_codex_index(const GameState *state, const char *enemy) {
    int i;
    for (i = 0; i < state->codex_count; i++) {
        if (strcmp(state->codex[i].enemy, enemy) == 0) {
            return i;
        }
    }
    return -1;
   
}


int add_codex_counter(GameState *state, const char *enemy, const char *type, const char *name) {
    int i;
    int idx = find_codex_index(state, enemy);

    if (idx == -1) {
        if (state->codex_count >= MAX_ENTRIES) {
            return -1;
        }

        idx = state->codex_count++;
        strcpy(state->codex[idx].enemy, enemy);
        state->codex[idx].counter_count = 0;

        strcpy(state->codex[idx].counters[0].type, type);
        strcpy(state->codex[idx].counters[0].name, name);
        state->codex[idx].counter_count = 1;

        return 1;   // created 
    }

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        if (strcmp(state->codex[idx].counters[i].type, type) == 0 &&
            strcmp(state->codex[idx].counters[i].name, name) == 0) {
            return 0;   // duplicate 
        }
    }

    if (state->codex[idx].counter_count >= MAX_COUNTERS) {
        return -1;
    }

    strcpy(state->codex[idx].counters[state->codex[idx].counter_count].type, type);
    strcpy(state->codex[idx].counters[state->codex[idx].counter_count].name, name);
    state->codex[idx].counter_count++;

    return 2;   // updated existing 
}


int remove_any_card_copy_prefer_base(GameState *state, const char *name) {
    int idx = find_card_index(state, name);

    if (idx == -1) {
        return 0;
    }

    if (state->cards[idx].base_count > 0) {
        state->cards[idx].base_count--;
        return 1;
    }

    if (state->cards[idx].upgraded_count > 0) {
        state->cards[idx].upgraded_count--;
        return 1;
    }

    return 0;
}

