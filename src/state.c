#include <stdlib.h>
#include <string.h>
#include "state.h"
#include "constants.h"

static char *copy_string(const char *src) {
    char *dst = malloc(strlen(src) + 1);
    if (dst == NULL) return NULL;
    strcpy(dst, src);
    return dst;
}

void init_game_state(GameState *state) {
    int i;

    state->gold = 0;
    state->current_hp = 80;
    state->max_hp = 80;
    state->floor = 0;
    strcpy(state->current_room, "NONE");

    state->card_capacity = INITIAL_CAPACITY;
    state->card_count = 0;
    state->cards = malloc(sizeof(CardEntry) * state->card_capacity);
    if (state->cards == NULL) {
        state->card_capacity = 0;
    }

    state->relic_capacity = INITIAL_CAPACITY;
    state->relic_count = 0;
    state->relics = malloc(sizeof(RelicEntry) * state->relic_capacity);
    if (state->relics == NULL) {
        state->relic_capacity = 0;
    }

    state->potion_type_count = 0;
    state->total_potion_count = 0;
    for (i = 0; i < 3; i++) {
        state->potions[i].name = NULL;
        state->potions[i].count = 0;
    }

    state->codex_capacity = INITIAL_CAPACITY;
    state->codex_count = 0;
    state->codex = malloc(sizeof(CodexEntry) * state->codex_capacity);
    if (state->codex == NULL) {
        state->codex_capacity = 0;
    }

    state->defeated_capacity = INITIAL_CAPACITY;
    state->defeated_count = 0;
    state->defeated = malloc(sizeof(DefeatedEntry) * state->defeated_capacity);
    if (state->defeated == NULL) {
        state->defeated_capacity = 0;
    }

    state->exhaust_capacity = INITIAL_CAPACITY;
    state->exhaust_count = 0;
    state->exhausts = malloc(sizeof(ExhaustEntry) * state->exhaust_capacity);
    if (state->exhausts == NULL) {
        state->exhaust_capacity = 0;
    }
}

void free_game_state(GameState *state) {
    int i, j;

    if (state == NULL) return;

    for (i = 0; i < state->card_count; i++) {
        free(state->cards[i].name);
    }

    for (i = 0; i < state->relic_count; i++) {
        free(state->relics[i].name);
    }

    for (i = 0; i < state->potion_type_count; i++) {
        free(state->potions[i].name);
    }

    for (i = 0; i < state->codex_count; i++) {
        free(state->codex[i].enemy);
        for (j = 0; j < state->codex[i].counter_count; j++) {
            free(state->codex[i].counters[j].name);
        }
        free(state->codex[i].counters);
    }

    for (i = 0; i < state->defeated_count; i++) {
        free(state->defeated[i].enemy);
    }

    for (i = 0; i < state->exhaust_count; i++) {
        free(state->exhausts[i].name);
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
            int new_capacity;
            CardEntry *new_cards;

            if (state->card_capacity == 0) {
                new_capacity = INITIAL_CAPACITY;
            } else {
                new_capacity = state->card_capacity * 2;
            }

            new_cards = realloc(state->cards, sizeof(CardEntry) * new_capacity);
            if (new_cards == NULL) return 0;

            state->cards = new_cards;
            state->card_capacity = new_capacity;
        }

        idx = state->card_count++;
        state->cards[idx].name = copy_string(name);
        if (state->cards[idx].name == NULL) {
            state->card_count--;
            return 0;
        }
        state->cards[idx].base_count = 0;
        state->cards[idx].upgraded_count = 0;
    }

    state->cards[idx].base_count++;
    return 1;
}

int remove_card_copy(GameState *state, const char *name) {
    int idx = find_card_index(state, name);
    int i;

    if (idx == -1 || state->cards[idx].base_count <= 0) {
        return 0;
    }

    state->cards[idx].base_count--;

    if (state->cards[idx].base_count == 0 &&
        state->cards[idx].upgraded_count == 0) {

        free(state->cards[idx].name);

        for (i = idx; i < state->card_count - 1; i++) {
            state->cards[i] = state->cards[i + 1];
        }

        state->card_count--;
    }

    if (state->card_capacity > INITIAL_CAPACITY &&
        state->card_count <= state->card_capacity / 4) {

        int new_capacity = state->card_capacity / 2;
        CardEntry *new_cards;

        if (new_capacity < INITIAL_CAPACITY) {
            new_capacity = INITIAL_CAPACITY;
        }

        new_cards = realloc(state->cards, sizeof(CardEntry) * new_capacity);
        if (new_cards != NULL) {
            state->cards = new_cards;
            state->card_capacity = new_capacity;
        }
    }

    return 1;
}

int remove_upgraded_card_copy(GameState *state, const char *name) {
    int idx = find_card_index(state, name);
    int i;

    if (idx == -1 || state->cards[idx].upgraded_count <= 0) {
        return 0;
    }

    state->cards[idx].upgraded_count--;

    if (state->cards[idx].base_count == 0 &&
        state->cards[idx].upgraded_count == 0) {

        free(state->cards[idx].name);

        for (i = idx; i < state->card_count - 1; i++) {
            state->cards[i] = state->cards[i + 1];
        }

        state->card_count--;
    }

    if (state->card_capacity > INITIAL_CAPACITY &&
        state->card_count <= state->card_capacity / 4) {

        int new_capacity = state->card_capacity / 2;
        CardEntry *new_cards;

        if (new_capacity < INITIAL_CAPACITY) {
            new_capacity = INITIAL_CAPACITY;
        }

        new_cards = realloc(state->cards, sizeof(CardEntry) * new_capacity);
        if (new_cards != NULL) {
            state->cards = new_cards;
            state->card_capacity = new_capacity;
        }
    }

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
        int new_capacity;
        RelicEntry *new_relics;

        if (state->relic_capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            new_capacity = state->relic_capacity * 2;
        }

        new_relics = realloc(state->relics, sizeof(RelicEntry) * new_capacity);
        if (new_relics == NULL) return 0;

        state->relics = new_relics;
        state->relic_capacity = new_capacity;
    }

    state->relics[state->relic_count].name = copy_string(name);
    if (state->relics[state->relic_count].name == NULL) {
        return 0;
    }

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
        if (state->potion_type_count >= 3) return 0;

        idx = state->potion_type_count;
        state->potions[idx].name = copy_string(name);
        if (state->potions[idx].name == NULL) {
            return 0;
        }
        state->potions[idx].count = 0;
        state->potion_type_count++;
    }

    state->potions[idx].count++;
    state->total_potion_count++;
    return 1;
}

int discard_potion_copy(GameState *state, const char *name) {
    int idx = find_potion_index(state, name);
    int i;

    if (idx == -1 || state->potions[idx].count <= 0) {
        return 0;
    }

    state->potions[idx].count--;
    state->total_potion_count--;

    if (state->potions[idx].count == 0) {
        free(state->potions[idx].name);

        for (i = idx; i < state->potion_type_count - 1; i++) {
            state->potions[i] = state->potions[i + 1];
        }

        state->potion_type_count--;
        state->potions[state->potion_type_count].name = NULL;
        state->potions[state->potion_type_count].count = 0;
    }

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
        int new_capacity;
        ExhaustEntry *new_exhausts;

        if (state->exhaust_capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            new_capacity = state->exhaust_capacity * 2;
        }

        new_exhausts = realloc(state->exhausts, sizeof(ExhaustEntry) * new_capacity);
        if (new_exhausts == NULL) return 0;

        state->exhausts = new_exhausts;
        state->exhaust_capacity = new_capacity;
    }

    state->exhausts[state->exhaust_count].name = copy_string(name);
    if (state->exhausts[state->exhaust_count].name == NULL) {
        return 0;
    }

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
            int new_capacity;
            DefeatedEntry *new_defeated;

            if (state->defeated_capacity == 0) {
                new_capacity = INITIAL_CAPACITY;
            } else {
                new_capacity = state->defeated_capacity * 2;
            }

            new_defeated = realloc(state->defeated, sizeof(DefeatedEntry) * new_capacity);
            if (new_defeated == NULL) return;

            state->defeated = new_defeated;
            state->defeated_capacity = new_capacity;
        }

        idx = state->defeated_count++;
        state->defeated[idx].enemy = copy_string(enemy);
        if (state->defeated[idx].enemy == NULL) {
            state->defeated_count--;
            return;
        }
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
            int new_capacity;
            CodexEntry *new_codex;

            if (state->codex_capacity == 0) {
                new_capacity = INITIAL_CAPACITY;
            } else {
                new_capacity = state->codex_capacity * 2;
            }

            new_codex = realloc(state->codex, sizeof(CodexEntry) * new_capacity);
            if (new_codex == NULL) return -1;

            state->codex = new_codex;
            state->codex_capacity = new_capacity;
        }

        idx = state->codex_count++;
        state->codex[idx].enemy = copy_string(enemy);
        if (state->codex[idx].enemy == NULL) {
            state->codex_count--;
            return -1;
        }

        state->codex[idx].counter_capacity = INITIAL_CAPACITY;
        state->codex[idx].counter_count = 0;
        state->codex[idx].counters = malloc(sizeof(CounterEntry) * state->codex[idx].counter_capacity);
        if (state->codex[idx].counters == NULL) {
            free(state->codex[idx].enemy);
            state->codex_count--;
            return -1;
        }

        strcpy(state->codex[idx].counters[0].type, type);
        state->codex[idx].counters[0].name = copy_string(name);
        if (state->codex[idx].counters[0].name == NULL) {
            free(state->codex[idx].counters);
            free(state->codex[idx].enemy);
            state->codex_count--;
            return -1;
        }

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
        int new_capacity;
        CounterEntry *new_counters;

        if (state->codex[idx].counter_capacity == 0) {
            new_capacity = INITIAL_CAPACITY;
        } else {
            new_capacity = state->codex[idx].counter_capacity * 2;
        }

        new_counters = realloc(state->codex[idx].counters, sizeof(CounterEntry) * new_capacity);
        if (new_counters == NULL) return -1;

        state->codex[idx].counters = new_counters;
        state->codex[idx].counter_capacity = new_capacity;
    }

    strcpy(state->codex[idx].counters[state->codex[idx].counter_count].type, type);
    state->codex[idx].counters[state->codex[idx].counter_count].name = copy_string(name);
    if (state->codex[idx].counters[state->codex[idx].counter_count].name == NULL) {
        return -1;
    }

    state->codex[idx].counter_count++;
    return 2;
}

int remove_any_card_copy_prefer_base(GameState *state, const char *name) {
    int idx = find_card_index(state, name);
    int i;

    if (idx == -1) {
        return 0;
    }

    if (state->cards[idx].base_count > 0) {
        state->cards[idx].base_count--;
    } else if (state->cards[idx].upgraded_count > 0) {
        state->cards[idx].upgraded_count--;
    } else {
        return 0;
    }

    if (state->cards[idx].base_count == 0 &&
        state->cards[idx].upgraded_count == 0) {

        free(state->cards[idx].name);

        for (i = idx; i < state->card_count - 1; i++) {
            state->cards[i] = state->cards[i + 1];
        }

        state->card_count--;
    }

    if (state->card_capacity > INITIAL_CAPACITY &&
        state->card_count <= state->card_capacity / 4) {

        int new_capacity = state->card_capacity / 2;
        CardEntry *new_cards;

        if (new_capacity < INITIAL_CAPACITY) {
            new_capacity = INITIAL_CAPACITY;
        }

        new_cards = realloc(state->cards, sizeof(CardEntry) * new_capacity);
        if (new_cards != NULL) {
            state->cards = new_cards;
            state->card_capacity = new_capacity;
        }
    }

    return 1;
}

