#include <string.h>
#include <stdlib.h> //⭐️
#include "state.h"
#include "constants.h"


/*void init_game_state(GameState *state) {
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
}*/


void init_game_state(GameState *state) {
    int i;

    state->gold = 0;
    state->current_hp = 80;
    state->max_hp = 80;
    state->floor = 0;
    strcpy(state->current_room, "NONE");

    state->card_count = 0;
    state->card_capacity = 4;
    state->cards = malloc(state->card_capacity * sizeof(CardEntry));

    state->relic_count = 0;
    state->relic_capacity = 4;
    state->relics = malloc(state->relic_capacity * sizeof(RelicEntry));

    state->potion_type_count = 0;
    state->total_potion_count = 0;
    for (i = 0; i < 3; i++) {
        state->potions[i].name[0] = '\0';
        state->potions[i].count = 0;
    }

    state->codex_count = 0;
    state->codex_capacity = 4;
    state->codex = malloc(state->codex_capacity * sizeof(CodexEntry));

    state->defeated_count = 0;
    state->defeated_capacity = 4;
    state->defeated = malloc(state->defeated_capacity * sizeof(DefeatedEntry));

    state->exhaust_count = 0;
    state->exhaust_capacity = 4;
    state->exhausts = malloc(state->exhaust_capacity * sizeof(ExhaustEntry));
}


void free_game_state(GameState *state) {
    int i;

    for (i = 0; i < state->codex_count; i++) {
        free(state->codex[i].counters);
    }

    free(state->cards);
    free(state->relics);
    free(state->codex);
    free(state->defeated);
    free(state->exhausts);

    state->cards = NULL;
    state->relics = NULL;
    state->codex = NULL;
    state->defeated = NULL;
    state->exhausts = NULL;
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
    int idx = find_card_index(state, name);

    if (idx == -1) {
        if (state->card_count >= state->card_capacity) {
            int new_capacity = state->card_capacity * 2;
            CardEntry *tmp = realloc(state->cards, new_capacity * sizeof(CardEntry));
            if (tmp == NULL) {
                return 0;
            }
            state->cards = tmp;
            state->card_capacity = new_capacity;
        }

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

    if (state->relic_count >= state->relic_capacity) {
        int new_capacity = state->relic_capacity * 2;
        RelicEntry *tmp = realloc(state->relics, new_capacity * sizeof(RelicEntry));
        if (tmp == NULL) {
            return 0;
        }
        state->relics = tmp;
        state->relic_capacity = new_capacity;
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

    if (state->total_potion_count >= 3) {
        return 0;
    }

    idx = find_potion_index(state, name);

    if (idx == -1) {
        if (state->potion_type_count >= 3) {
            return 0;
        }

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

    if (state->exhaust_count >= state->exhaust_capacity) {
        int new_capacity = state->exhaust_capacity * 2;
        ExhaustEntry *tmp = realloc(state->exhausts, new_capacity * sizeof(ExhaustEntry));
        if (tmp == NULL) {
            return 0;
        }
        state->exhausts = tmp;
        state->exhaust_capacity = new_capacity;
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
        if (state->defeated_count >= state->defeated_capacity) {
            int new_capacity = state->defeated_capacity * 2;
            DefeatedEntry *tmp = realloc(state->defeated, new_capacity * sizeof(DefeatedEntry));
            if (tmp == NULL) {
                return;
            }
            state->defeated = tmp;
            state->defeated_capacity = new_capacity;
        }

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
        if (state->codex_count >= state->codex_capacity) {
            int new_capacity = state->codex_capacity * 2;
            CodexEntry *tmp = realloc(state->codex, new_capacity * sizeof(CodexEntry));
            if (tmp == NULL) {
                return -1;
            }
            state->codex = tmp;
            state->codex_capacity = new_capacity;
        }

        idx = state->codex_count++;
        strcpy(state->codex[idx].enemy, enemy);
        state->codex[idx].counter_count = 0;
        state->codex[idx].counter_capacity = 4;
        state->codex[idx].counters = malloc(state->codex[idx].counter_capacity * sizeof(CounterEntry));

        if (state->codex[idx].counters == NULL) {
            state->codex_count--;
            return -1;
        }

        strcpy(state->codex[idx].counters[0].type, type);
        strcpy(state->codex[idx].counters[0].name, name);
        state->codex[idx].counter_count = 1;

        return 1;
    }

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        if (strcmp(state->codex[idx].counters[i].type, type) == 0 &&
            strcmp(state->codex[idx].counters[i].name, name) == 0) {
            return 0;
        }
    }

    if (state->codex[idx].counter_count >= state->codex[idx].counter_capacity) {
        int new_capacity = state->codex[idx].counter_capacity * 2;
        CounterEntry *tmp = realloc(state->codex[idx].counters, new_capacity * sizeof(CounterEntry));
        if (tmp == NULL) {
            return -1;
        }
        state->codex[idx].counters = tmp;
        state->codex[idx].counter_capacity = new_capacity;
    }

    strcpy(state->codex[idx].counters[state->codex[idx].counter_count].type, type);
    strcpy(state->codex[idx].counters[state->codex[idx].counter_count].name, name);
    state->codex[idx].counter_count++;

    return 2;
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


