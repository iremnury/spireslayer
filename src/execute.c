#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "state.h"
#include "execute.h"
#include "parser.h"
#include "constants.h"
#include "query.h"
#include "fight.h"

static void free_tokens(char **tokens, int n) {
    int i;
    for (i = 0; i < n; i++) free(tokens[i]);
}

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
    char *tokens[MAX_TOKENS];
    int n;
    int value;

    strncpy(local_line, line, MAX_LINE_LENGTH + 1);
    local_line[MAX_LINE_LENGTH + 1] = '\0';
    trim_spaces(local_line);

    n = tokenize(local_line, tokens, MAX_TOKENS);

    if (n <= 0) {
        return 0;
    }

    // Total gold ?
    if (n == 3 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "gold") == 0 &&
        strcmp(tokens[2], "?") == 0) {

        printf("» %d\n", state->gold);

        free_tokens(tokens, n);
        return 1;
    }

    // Health ?
    if (n == 2 &&
        strcmp(tokens[0], "Health") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %d/%d\n", state->current_hp, state->max_hp);

        free_tokens(tokens, n);
        return 1;
    }

    // Floor ?
    if (n == 2 &&
        strcmp(tokens[0], "Floor") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %d\n", state->floor);

        free_tokens(tokens, n);
        return 1;
    }

    // Where ?
    if (n == 2 &&
        strcmp(tokens[0], "Where") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %s\n", state->current_room);

        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad gains <number> gold
    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[3], "gold") == 0) {

        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        value = atoi(tokens[2]);
        state->gold += value;
        printf("» Gold obtained\n");

        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad heals <number> hp
    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "heals") == 0 &&
        strcmp(tokens[3], "hp") == 0) {

        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        value = atoi(tokens[2]);
        state->current_hp += value;

        if (state->current_hp > state->max_hp) {
            state->current_hp = state->max_hp;
        }

        printf("» Ironclad heals to %d\n", state->current_hp);

        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad takes <number> damage
    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "takes") == 0 &&
        strcmp(tokens[3], "damage") == 0) {

        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        value = atoi(tokens[2]);
        state->current_hp -= value;

        if (state->current_hp < 0) {
            state->current_hp = 0;
        }

        printf("» Ironclad health drops to %d\n", state->current_hp);

        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad gains card <card>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "card") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }


        if (!join_tokens_range(card_name,len, tokens, 3, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!add_card(state, card_name)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» Card added: %s\n", card_name);

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

// Ironclad gains relic <relic>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "relic") == 0) {

        char *relic_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        relic_name = malloc(len);
        if (relic_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(relic_name, len, tokens, 3, n - 1)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (add_relic(state, relic_name)) {
            printf("» Relic obtained: %s\n", relic_name);
        } else {
            printf("» Already has relic: %s\n", relic_name);
        }

        free(relic_name);
        free_tokens(tokens, n);
        return 1;
    }





    // Ironclad gains potion <potion>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "potion") == 0) {

        char *potion_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(potion_name, len, tokens, 3, n - 1)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (add_potion(state, potion_name)) {
            printf("» Potion obtained: %s\n", potion_name);
        } else {
            printf("» Potion belt is full\n");
        }

        free(potion_name);
        free_tokens(tokens, n);
        return 1;
    }



    // Ironclad gains <number> max hp
    if (n == 5 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[3], "max") == 0 &&
        strcmp(tokens[4], "hp") == 0) {

        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        value = atoi(tokens[2]);
        state->max_hp += value;
        printf("» Max health increased to %d\n", state->max_hp);

        free_tokens(tokens, n);
        return 1;
    }


    // Ironclad enters <room> room
    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "enters") == 0 &&
        strcmp(tokens[3], "room") == 0) {

        if (!is_valid_room(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        state->floor++;
        strcpy(state->current_room, tokens[2]);
        printf("» Entered %s room\n", state->current_room);

        free_tokens(tokens, n);
        return 1;
    }

    // Deck size ?
    if (n == 3 &&
        strcmp(tokens[0], "Deck") == 0 &&
        strcmp(tokens[1], "size") == 0 &&
        strcmp(tokens[2], "?") == 0) {

        printf("» %d\n", deck_size(state));

        free_tokens(tokens, n);
        return 1;
    }

    // Total card <card> ?
    if (n >= 4 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "card") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 2, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 2; i <= n - 2; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 2, n - 2)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» %d\n", total_card_count(state, card_name) + total_upgraded_card_count(state, card_name));
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Total upgraded card <card> ?
    if (n >= 5 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "upgraded") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 2; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 3, n - 2)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» %d\n", total_upgraded_card_count(state, card_name));
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }


    // Ironclad buys card <card> for <number> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "buys") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *card_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 3, n - 4)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(card_name);
            free_tokens(tokens, n);
            return 1;
        }

        if (!add_card(state, card_name)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        state->gold -= price;
        printf("» Card added: %s\n", card_name);
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

   // Ironclad buys relic <relic> for <number> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "buys") == 0 &&
        strcmp(tokens[2], "relic") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *relic_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        relic_name = malloc(len);
        if (relic_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(relic_name, len, tokens, 3, n - 4)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(relic_name);
            free_tokens(tokens, n);
            return 1;
        }

        if (has_relic(state, relic_name)) {
            printf("» Already has relic: %s\n", relic_name);
            free(relic_name);
            free_tokens(tokens, n);
            return 1;
        }

        if (!add_relic(state, relic_name)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }

        state->gold -= price;
        printf("» Relic obtained: %s\n", relic_name);
        free(relic_name);
        free_tokens(tokens, n);
        return 1;
    }



    // Ironclad buys potion <potion> for <number> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "buys") == 0 &&
        strcmp(tokens[2], "potion") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *potion_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(potion_name, len, tokens, 3, n - 4)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(potion_name);
            free_tokens(tokens, n);
            return 1;
        }

        if (state->total_potion_count >= 3) {
            printf("» Potion belt is full\n");
            free(potion_name);
            free_tokens(tokens, n);
            return 1;
        }

        if (!add_potion(state, potion_name)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        state->gold -= price;
        printf("» Potion obtained: %s\n", potion_name);
        free(potion_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad removes card <card>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "removes") == 0 &&
        strcmp(tokens[2], "card") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 3, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (remove_card_copy(state, card_name)) {
            printf("» Card removed: %s\n", card_name);
        } else {
            printf("» Card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }



   // Ironclad removes upgraded card <card>
    if (n >= 5 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "removes") == 0 &&
        strcmp(tokens[2], "upgraded") == 0 &&
        strcmp(tokens[3], "card") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 4, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 4; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 4, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (remove_upgraded_card_copy(state, card_name)) {
            printf("» Upgraded card removed: %s\n", card_name);
        } else {
            printf("» Upgraded card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad learns card <card> is effective against <enemy>
    if (n >= 8 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "learns") == 0 &&
        strcmp(tokens[2], "card") == 0) {

        int against_pos = -1;
        int i;
        char *card_name;
        char *enemy_name;
        int result;
        int clen = 0, elen = 0;

        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }

        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }

        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= against_pos - 3; i++)
            clen += strlen(tokens[i]) + 1;

        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;

        card_name = malloc(clen);
        if (card_name == NULL) { free_tokens(tokens, n); return 0; }

        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, clen, tokens, 3, against_pos - 3)) {
            free(card_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, elen, tokens, against_pos + 1, n - 1)) {
            free(card_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        result = add_codex_counter(state, enemy_name, "card", card_name);

        if (result == 1) {
            printf("» Codex entry created: %s\n", enemy_name);
        } else if (result == 2) {
            printf("» Codex entry updated: %s\n", enemy_name);
        } else if (result == 0) {
            printf("» Effectiveness already noted\n");
        } else {
            free(card_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        free(card_name);
        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }

   // Ironclad learns relic <relic> is effective against <enemy>
    if (n >= 8 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "learns") == 0 &&
        strcmp(tokens[2], "relic") == 0) {

        int against_pos = -1;
        int i;
        char *relic_name;
        char *enemy_name;
        int result;
        int rlen = 0, elen = 0;

        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }

        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }

        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= against_pos - 3; i++)
            rlen += strlen(tokens[i]) + 1;

        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;

        relic_name = malloc(rlen);
        if (relic_name == NULL) { free_tokens(tokens, n); return 0; }

        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(relic_name, rlen, tokens, 3, against_pos - 3)) {
            free(relic_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, elen, tokens, against_pos + 1, n - 1)) {
            free(relic_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        result = add_codex_counter(state, enemy_name, "relic", relic_name);

        if (result == 1) {
            printf("» Codex entry created: %s\n", enemy_name);
        } else if (result == 2) {
            printf("» Codex entry updated: %s\n", enemy_name);
        } else if (result == 0) {
            printf("» Effectiveness already noted\n");
        } else {
            free(relic_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        free(relic_name);
        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad learns potion <potion> is effective against <enemy>
    if (n >= 8 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "learns") == 0 &&
        strcmp(tokens[2], "potion") == 0) {

        int against_pos = -1;
        int i;
        char *potion_name;
        char *enemy_name;
        int result;
        int plen = 0, elen = 0;

        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }

        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }

        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= against_pos - 3; i++)
            plen += strlen(tokens[i]) + 1;

        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;

        potion_name = malloc(plen);
        if (potion_name == NULL) { free_tokens(tokens, n); return 0; }

        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(potion_name, plen, tokens, 3, against_pos - 3)) {
            free(potion_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, elen, tokens, against_pos + 1, n - 1)) {
            free(potion_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        result = add_codex_counter(state, enemy_name, "potion", potion_name);

        if (result == 1) {
            printf("» Codex entry created: %s\n", enemy_name);
        } else if (result == 2) {
            printf("» Codex entry updated: %s\n", enemy_name);
        } else if (result == 0) {
            printf("» Effectiveness already noted\n");
        } else {
            free(potion_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        free(potion_name);
        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }



    // Ironclad marks card <card> as exhaust
    if (n >= 6 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "marks") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n-2], "as") == 0 &&
        strcmp(tokens[n-1], "exhaust") == 0) {

        char *card;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 3)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 3; i++)
            len += strlen(tokens[i]) + 1;

        card = malloc(len);
        if (card == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card, len, tokens, 3, n - 3)) {
            free(card);
            free_tokens(tokens, n);
            return 0;
        }

        if (add_exhaust_tag(state, card)) {
            printf("» Card marked as exhaust: %s\n", card);
        } else {
            printf("» Card already exhausts: %s\n", card);
        }

        free(card);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad fights <enemy> for <number> gold
    if (n >= 6 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "fights") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *enemy_name;
        int len = 0;
        int i;
        int bounty;

        if (!is_valid_name(local_line, 2, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 2; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        enemy_name = malloc(len);
        if (enemy_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, len, tokens, 2, n - 4)) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        bounty = atoi(tokens[n - 2]);

        if (can_defeat_enemy(state, enemy_name)) {
            apply_fight_victory_effects(state, enemy_name);
            state->gold += bounty;
            printf("» Ironclad defeats %s and gains %d gold\n", enemy_name, bounty);
        } else {
            state->current_hp -= 15;
            if (state->current_hp < 0) {
                state->current_hp = 0;
            }
            printf("» Ironclad is outmatched and flees with %d hp remaining\n",
                state->current_hp);
        }

        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }


    // Ironclad fights <enemy>
    if (n >= 3 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "fights") == 0) {

        char *enemy_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 2, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 2; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        enemy_name = malloc(len);
        if (enemy_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, len, tokens, 2, n - 1)) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (can_defeat_enemy(state, enemy_name)) {
            apply_fight_victory_effects(state, enemy_name);
            printf("» Ironclad defeats %s\n", enemy_name);
        } else {
            state->current_hp -= 15;
            if (state->current_hp < 0) {
                state->current_hp = 0;
            }
            printf("» Ironclad is outmatched and flees with %d hp remaining\n",
                state->current_hp);
        }

        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }


    // Ironclad discards potion <potion>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "discards") == 0 &&
        strcmp(tokens[2], "potion") == 0) {

        char *potion_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(potion_name, len, tokens, 3, n - 1)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (discard_potion_copy(state, potion_name)) {
            printf("» Potion discarded: %s\n", potion_name);
        } else {
            printf("» Potion not found: %s\n", potion_name);
        }

        free(potion_name);
        free_tokens(tokens, n);
        return 1;
    }


    // Ironclad sells card <card> for <number> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "sells") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *card_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 3, n - 4)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (remove_card_copy(state, card_name)) {
            state->gold += price;
            printf("» Card sold: %s\n", card_name);
        } else {
            printf("» Card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad sells upgraded card <card> for <number> gold
    if (n >= 8 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "sells") == 0 &&
        strcmp(tokens[2], "upgraded") == 0 &&
        strcmp(tokens[3], "card") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *card_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 4, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 4; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 4, n - 4)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (remove_upgraded_card_copy(state, card_name)) {
            state->gold += price;
            printf("» Upgraded card sold: %s\n", card_name);
        } else {
            printf("» Upgraded card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Ironclad sells potion <potion> for <number> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "sells") == 0 &&
        strcmp(tokens[2], "potion") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {

        char *potion_name;
        int len = 0;
        int i;
        int price;

        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(potion_name, len, tokens, 3, n - 4)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_positive_integer(tokens[n - 2])) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        if (discard_potion_copy(state, potion_name)) {
            state->gold += price;
            printf("» Potion sold: %s\n", potion_name);
        } else {
            printf("» Potion not found: %s\n", potion_name);
        }

        free(potion_name);
        free_tokens(tokens, n);
        return 1;
    }

    // QUERY BRANCHES

    // Deck ?
    if (n == 2 &&
        strcmp(tokens[0], "Deck") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_deck(state);

        free_tokens(tokens, n);
        return 1;
    }

    // Relics ?
    if (n == 2 &&
        strcmp(tokens[0], "Relics") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_relics(state);

        free_tokens(tokens, n);
        return 1;
    }

    // Potions ?
    if (n == 2 &&
        strcmp(tokens[0], "Potions") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_potions(state);

        free_tokens(tokens, n);
        return 1;
    }

    // What is effective against <enemy> ?
    if (n >= 6 &&
        strcmp(tokens[0], "What") == 0 &&
        strcmp(tokens[1], "is") == 0 &&
        strcmp(tokens[2], "effective") == 0 &&
        strcmp(tokens[3], "against") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {

        char *enemy_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 4, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 4; i <= n - 2; i++)
            len += strlen(tokens[i]) + 1;

        enemy_name = malloc(len);
        if (enemy_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy_name, len, tokens, 4, n - 2)) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» ");
        print_effective_against(state, enemy_name);
        free(enemy_name);
        free_tokens(tokens, n);
        return 1;
    }

    // Exhausts ?
    if (n == 2 &&
        strcmp(tokens[0], "Exhausts") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_exhausts(state);

        free_tokens(tokens, n);
        return 1;
    }

    // Defeated <enemy> ?
    if (n >= 3 &&
        strcmp(tokens[0], "Defeated") == 0 &&
        strcmp(tokens[n-1], "?") == 0) {

        char *enemy;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 1, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 1; i <= n - 2; i++)
            len += strlen(tokens[i]) + 1;

        enemy = malloc(len);
        if (enemy == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(enemy, len, tokens, 1, n - 2)) {
            free(enemy);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» %d\n", defeated_count_of(state, enemy));
        free(enemy);
        free_tokens(tokens, n);
        return 1;
    }
    
    // Ironclad upgrades card <card>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "upgrades") == 0 &&
        strcmp(tokens[2], "card") == 0) {

        char *card_name;
        int len = 0;
        int i;

        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }

        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!join_tokens_range(card_name, len, tokens, 3, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        if (upgrade_card_copy(state, card_name)) {
            printf("» Card upgraded: %s\n", card_name);
        } else {
            printf("» Card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }


    free_tokens(tokens, n); 
    return 0;
}



