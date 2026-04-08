#include <string.h>
#include "fight.h"
#include "state.h"

// checks whether one specific counter is currently usable
static int has_available_counter(const GameState *state, const CounterEntry *counter) {
    // a card counter works if at least one base or upgraded copy exists
    if (strcmp(counter->type, "card") == 0) {
        return total_card_count(state, counter->name) +
               total_upgraded_card_count(state, counter->name) > 0;
    }

    // a relic counter works if the relic is owned
    if (strcmp(counter->type, "relic") == 0) {
        return has_relic(state, counter->name);
    }

    // a potion counter works if at least one copy exists
    if (strcmp(counter->type, "potion") == 0) {
        return potion_count(state, counter->name) > 0;
    }

    // any unknown counter type is treated as unavailable
    return 0;
}

// returns 1 if at least one available counter exists for the enemy
int can_defeat_enemy(const GameState *state, const char *enemy) {
    int codex_idx = find_codex_index(state, enemy);
    int i;

    // if the enemy is not in the codex, there is no known way to beat it
    if (codex_idx == -1) {
        return 0;
    }

    // one usable counter is enough for victory
    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        if (has_available_counter(state, &state->codex[codex_idx].counters[i])) {
            return 1;
        }
    }

    return 0;
}

// applies all fight rewards/consumption after a win
void apply_fight_victory_effects(GameState *state, const char *enemy) {
    int codex_idx = find_codex_index(state, enemy);
    int i;

    // extra safety check in case this function is called on an unknown enemy
    if (codex_idx == -1) {
        return;
    }

    // each effective potion type consumes exactly one copy if present
    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        CounterEntry *counter = &state->codex[codex_idx].counters[i];

        if (strcmp(counter->type, "potion") == 0 &&
            potion_count(state, counter->name) > 0) {
            discard_potion_copy(state, counter->name);
        }
    }

    // each effective exhaust card removes exactly one copy, base first if possible
    for (i = 0; i < state->codex[codex_idx].counter_count; i++) {
        CounterEntry *counter = &state->codex[codex_idx].counters[i];

        if (strcmp(counter->type, "card") == 0 &&
            is_exhaust_card(state, counter->name) &&
            total_card_count(state, counter->name) +
            total_upgraded_card_count(state, counter->name) > 0) {
            remove_any_card_copy_prefer_base(state, counter->name);
        }
    }

    // record that this enemy has been defeated once more
    increment_defeated(state, enemy);
}

