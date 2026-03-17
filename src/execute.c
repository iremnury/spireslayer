#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "state.h"
#include "execute.h"
#include "parser.h"
#include "constants.h"


static int deck_size(const GameState *state) {
    int i;
    int total = 0;

    for (i = 0; i < state->card_count; i++) {
        total += state->cards[i].base_count;
        total += state->cards[i].upgraded_count;
    }

    return total;
}

int execute_line(GameState *state, const char *line) {
    char local_line[MAX_LINE_LENGTH + 2];
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int n;
    int value;

    strcpy(local_line, line);
    trim_spaces(local_line);

    n = tokenize(local_line, tokens, MAX_TOKENS);

    if (n <= 0) {
        return 0;
    }

    if (n == 3 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "gold") == 0 &&
        strcmp(tokens[2], "?") == 0) {
        printf("%d\n", state->gold);
        return 1;
    }

    if (n == 2 &&
        strcmp(tokens[0], "Health") == 0 &&
        strcmp(tokens[1], "?") == 0) {
        printf("%d/%d\n", state->current_hp, state->max_hp);
        return 1;
    }

    if (n == 2 &&
        strcmp(tokens[0], "Floor") == 0 &&
        strcmp(tokens[1], "?") == 0) {
        printf("%d\n", state->floor);
        return 1;
    }

    if (n == 2 &&
        strcmp(tokens[0], "Where") == 0 &&
        strcmp(tokens[1], "?") == 0) {
        printf("%s\n", state->current_room);
        return 1;
    }

    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[3], "gold") == 0) {

        if (!is_positive_integer(tokens[2])) {
            return 0;
        }

        value = atoi(tokens[2]);
        state->gold += value;
        printf("Gold obtained\n");
        return 1;
    }

    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "heals") == 0 &&
        strcmp(tokens[3], "hp") == 0) {

        if (!is_positive_integer(tokens[2])) {
            return 0;
        }

        value = atoi(tokens[2]);
        state->current_hp += value;
        if (state->current_hp > state->max_hp) {
            state->current_hp = state->max_hp;
        }

        printf("Ironclad heals to %d\n", state->current_hp);
        return 1;
    }

    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "takes") == 0 &&
        strcmp(tokens[3], "damage") == 0) {

        if (!is_positive_integer(tokens[2])) {
            return 0;
        }

        value = atoi(tokens[2]);
        state->current_hp -= value;
        if (state->current_hp < 0) {
            state->current_hp = 0;
        }

        printf("Ironclad health drops to %d\n", state->current_hp);
        return 1;
    }

        if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "card") == 0) {

        char card_name[MAX_NAME_LEN];

        if (!join_tokens_range(card_name, MAX_NAME_LEN, tokens, 3, n - 1)) {
            return 0;
        }

        if (!add_card(state, card_name)) {
            return 0;
        }

        printf("Card added: %s\n", card_name);
        return 1;
    }
        if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "relic") == 0) {

        char relic_name[MAX_NAME_LEN];

        if (!join_tokens_range(relic_name, MAX_NAME_LEN, tokens, 3, n - 1)) {
            return 0;
        }

        if (add_relic(state, relic_name)) {
            printf("Relic obtained: %s\n", relic_name);
        } else {
            printf("Already has relic: %s\n", relic_name);
        }

        return 1;
    }

        if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "potion") == 0) {

        char potion_name[MAX_NAME_LEN];

        if (!join_tokens_range(potion_name, MAX_NAME_LEN, tokens, 3, n - 1)) {
            return 0;
        }

        if (add_potion(state, potion_name)) {
            printf("Potion obtained: %s\n", potion_name);
        } else {
            printf("Potion belt is full\n");
        }

        return 1;
    }

    if (n == 5 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[3], "max") == 0 &&
        strcmp(tokens[4], "hp") == 0) {

        if (!is_positive_integer(tokens[2])) {
            return 0;
        }

        value = atoi(tokens[2]);
        state->max_hp += value;
        printf("Max health increased to %d\n", state->max_hp);
        return 1;
    }

    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "enters") == 0 &&
        strcmp(tokens[3], "room") == 0) {

        if (!is_valid_room(tokens[2])) {
            return 0;
        }

        state->floor++;
        strcpy(state->current_room, tokens[2]);
        printf("Entered %s room\n", state->current_room);
        return 1;
    }

        if (n == 3 &&
        strcmp(tokens[0], "Deck") == 0 &&
        strcmp(tokens[1], "size") == 0 &&
        strcmp(tokens[2], "?") == 0) {
        printf("%d\n", deck_size(state));
        return 1;
    }

    if (n >= 4 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "card") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {

        char card_name[MAX_NAME_LEN];

        if (!join_tokens_range(card_name, MAX_NAME_LEN, tokens, 2, n - 2)) {
            return 0;
        }

        printf("%d\n",
               total_card_count(state, card_name) +
               total_upgraded_card_count(state, card_name));
        return 1;
    }

    if (n >= 5 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "upgraded") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {

        char card_name[MAX_NAME_LEN];

        if (!join_tokens_range(card_name, MAX_NAME_LEN, tokens, 3, n - 2)) {
            return 0;
        }

        printf("%d\n", total_upgraded_card_count(state, card_name));
        return 1;
    }

    return 0;
}
