#include <string.h>
#include "fight.h"
#include "state.h"

static int has_available_counter(const GameState *state, const CounterEntry *counter) {
    if (strcmp(counter->type, "card") == 0) {
        return total_card_count(state, counter->name) +
               total_upgraded_card_count(state, counter->name) > 0;
    }

    if (strcmp(counter->type, "relic") == 0) {
        return has_relic(state, counter->name);
    }

    if (strcmp(counter->type, "potion") == 0) {
        return potion_count(state, counter->name) > 0;
    }

    return 0;
}

int can_defeat_enemy(const GameState *state, const char *enemy) {
    int codex_idx = find_codex_index(state, enemy);
    int i;

    if (codex_idx == -1) {
        return 0;
    }

    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        if (has_available_counter(state, &state->codex[codex_idx].counters[i])) {
            return 1;
        }
    }

    return 0;
}

void apply_fight_victory_effects(GameState *state, const char *enemy) {
    int codex_idx = find_codex_index(state, enemy);
    int i;

    if (codex_idx == -1) {
        return;
    }

    /* Effective potion types: consume exactly one copy if present */
    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        CounterEntry *counter = &state->codex[codex_idx].counters[i];

        if (strcmp(counter->type, "potion") == 0 &&
            potion_count(state, counter->name) > 0) {
            discard_potion_copy(state, counter->name);
        }
    }

    /* Effective exhaust cards: remove exactly one copy, prefer base */
    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        CounterEntry *counter = &state->codex[codex_idx].counters[i];

        if (strcmp(counter->type, "card") == 0 &&
            is_exhaust_card(state, counter->name) &&
            total_card_count(state, counter->name) +
            total_upgraded_card_count(state, counter->name) > 0) {
            remove_any_card_copy_prefer_base(state, counter->name);
        }
    }

    increment_defeated(state, enemy);
}
