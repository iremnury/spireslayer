#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "state.h"
#include "execute.h"
#include "parser.h"
#include "constants.h"
#include "query.h"
#include "fight.h"

// tokens represent each executed line
// each string is freed before the function returns
//n:number of tokens in the array
static void free_tokens(char **tokens, int n) {
    int i;
    for (i = 0; i < n; i++) free(tokens[i]);
}

// deck represents the card count in the current game state
// total is calculated as base_count + upgraded_count
static int deck_size(const GameState *state) {
    int i;
    int total = 0;

    for (i = 0; i < state->card_count; i++) {
        total += state->cards[i].base_count;
        total += state->cards[i].upgraded_count;
    }

    return total;
}
//executer function
int execute_line(GameState *state, const char *line) {
    char local_line[MAX_LINE_LENGTH + 2];
    //array of string pointers to store tokens parsed from the input line
    char *tokens[MAX_TOKENS];
    //number of tokens
    int n;
    //stores numeric value from tokens
    int value;
    //copies input line into local line with length limit
    strncpy(local_line, line, MAX_LINE_LENGTH + 1);
    //ensures null-termination character at the end 
    local_line[MAX_LINE_LENGTH + 1] = '\0';
    //removes leading and trailing whitespace
    trim_spaces(local_line);
    //tokenize returns number of tokens found by splitting string into separate tokens
    n = tokenize(local_line, tokens, MAX_TOKENS);

    //if no tokens were found exit 
    if (n <= 0) {
        return 0;
    }

    //SENTENCE BRANCHES

    
    //compares each string of tokens for the right format 
    //frees before function returns to prevent memory leak
    // Ironclad gains <number> gold
    if (n == 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[3], "gold") == 0) {

        //checks if gold amount is positive
        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;//invalid input
        }

        //converts string into integer with atoi
        value = atoi(tokens[2]);
        //adds the valid amount to current state's current total gold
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

        //checks if hp amount is positive
        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;//invalid input
        }
        //converts string into integer with atoi
        value = atoi(tokens[2]);
        //adds the valid amount to current state's current hp
        state->current_hp += value;

        //ensures max_hp is larger than current_hp as an upper limit
        //fixes to max_hp if larger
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

        //checks if damage amount is positive
        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }

        value = atoi(tokens[2]);
        //subtracts the valid amount to current state's current hp
        state->current_hp -= value;

        //ensures current_hp is larger than 0 as a lower limit
        //fixes to 0 if smaller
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

        //uses pointer since card name is unknown at compile time
        char *card_name;
        //tracks total length for card name
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        //allocates memory on heap to hold card name length
        card_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }

        //joins tokens from index 3 to n-1 for card name 
        if (!join_tokens_range(card_name,len, tokens, 3, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //adds the card to the current game state if valid
        if (!add_card(state, card_name)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        printf("» Card added: %s\n", card_name);
        //frees dynamically allocated card name and tokens
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }

// Ironclad gains relic <relic>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "relic") == 0) {
        //uses pointer since relic name is unknown at compile time
        char *relic_name;
        //tracks total length for relic name
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all relic tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold relic name length
        relic_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (relic_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-1 for relic name 
        if (!join_tokens_range(relic_name, len, tokens, 3, n - 1)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }
        //adds the relic to the current game state if valid
        if (add_relic(state, relic_name)) {
            printf("» Relic obtained: %s\n", relic_name);
        } else {
            printf("» Already has relic: %s\n", relic_name);
        }
        //frees dynamically allocated relic name and tokens
        free(relic_name);
        free_tokens(tokens, n);
        return 1;
    }
// Ironclad gains potion <potion>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "gains") == 0 &&
        strcmp(tokens[2], "potion") == 0) {
        //uses pointer since potion name is unknown at compile time
        char *potion_name;
        //tracks total length for potion name
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all potion tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold potion name length
        potion_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-1 for potion name 
        if (!join_tokens_range(potion_name, len, tokens, 3, n - 1)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //adds the potion to the current game state if valid
        if (add_potion(state, potion_name)) {
            printf("» Potion obtained: %s\n", potion_name);
        } else {
            printf("» Potion belt is full\n");
        }
        //frees dynamically allocated potion name and tokens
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
    
        //checks if hp amount is positive    
        if (!is_positive_integer(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }
        //converts string into integer with atoi
        value = atoi(tokens[2]);
        //increases current state's max_hp by value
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
        
        //checks whether room name is valid
        if (!is_valid_room(tokens[2])) {
            free_tokens(tokens, n); 
            return 0;
        }
        //increments floor counter
        state->floor++;
        //updates current room to the input room
        strcpy(state->current_room, tokens[2]);
        printf("» Entered %s room\n", state->current_room);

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
    
        //uses pointer since relic name is unknown at compile time
        char *relic_name;
        //tracks total length for relic name
        int len = 0;
        int i;
        int price;
        //checks whether from index 3 to n-4 is a valid name
        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all relic tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold relic name length
        relic_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (relic_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-4 for relic name 
        if (!join_tokens_range(relic_name, len, tokens, 3, n - 4)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks if price is positive    
        if (!is_positive_integer(tokens[n - 2])) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }
        //converts string into integer with atoi
        price = atoi(tokens[n - 2]);
        //if case : current state's gold not enough
        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(relic_name);
            free_tokens(tokens, n);
            return 1;
        }
        //if case : relic already exists and unique
        if (has_relic(state, relic_name)) {
            printf("» Already has relic: %s\n", relic_name);
            free(relic_name);
            free_tokens(tokens, n);
            return 1;
        }
        //adds the relic to the current game state if valid
        if (!add_relic(state, relic_name)) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }
        //decreases gold by price amount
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
        //uses pointer since potion name is unknown at compile time
        char *potion_name;
        //tracks total length for potion name
        int len = 0;
        int i;
        int price;
        //checks whether from index 3 to n-4 is a valid name
        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all potion tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold potion name length
        potion_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-4 for potion name 
        if (!join_tokens_range(potion_name, len, tokens, 3, n - 4)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks if price is positive    
        if (!is_positive_integer(tokens[n - 2])) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //converts string into integer with atoi
        price = atoi(tokens[n - 2]);
        //if case : current state's gold not enough
        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(potion_name);
            free_tokens(tokens, n);
            return 1;
        }
        // if case: belt is already full
        if (state->total_potion_count >= 3) {
            printf("» Potion belt is full\n");
            free(potion_name);
            free_tokens(tokens, n);
            return 1;
        }
        //adds the potion to the current game state if valid
        if (!add_potion(state, potion_name)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //decreases gold by price amount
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
        //uses pointer since card name is unknown at compile time
        char *card_name;
        //tracks total length for card name
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all name tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold card name length
        card_name = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-1 for card name 
        if (!join_tokens_range(card_name, len, tokens, 3, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //removes base card of card name
        if (remove_card_copy(state, card_name)) {
            printf("» Card removed: %s\n", card_name);
        } else {
            //remove_card_copy can't find the base card of card name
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
        //uses pointer since card name is unknown at compile time
        char *card_name;
        //tracks total length for card name
        int len = 0;
        int i;
        //checks whether from index 4 to n-1 is a valid name
        if (!is_valid_name(local_line, 4, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all name tokens and spaces
        //+1 for null terminator
        for (i = 4; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold card name length
        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 4 to n-1 for card name 
        if (!join_tokens_range(card_name, len, tokens, 4, n - 1)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //removes upgraded card of card name
        if (remove_upgraded_card_copy(state, card_name)) {
            printf("» Upgraded card removed: %s\n", card_name);
        } else {
            //remove_card_copy can't find the upgraded card of card name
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

        //index of against for tracking enemy name
        int against_pos = -1;
        int i;
        char *card_name;
        char *enemy_name;
        // result by add_codex_counter
        int result;
        //clen for card name length , elen for enemy name length
        int clen = 0, elen = 0;

        //finds word against
        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }
        //if not valid position returns
        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }

        // checks that before "against" is exactly "is effective"
        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether from index 3 to  against_pos - 3 is a valid card name
        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether from index against_pos + 1 to  n-1 is a valid enemy name
        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card name tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= against_pos - 3; i++)
            clen += strlen(tokens[i]) + 1;
        //sum of lengths of all enemy name tokens and spaces
        //+1 for null terminator
        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold card name length
        card_name = malloc(clen);
        if (card_name == NULL) { free_tokens(tokens, n); return 0; }
        //allocates memory on heap to hold enemy name length
        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to against_pos-3 for card name 
        if (!join_tokens_range(card_name, clen, tokens, 3, against_pos - 3)) {
            free(card_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index against_pos+1 to n-1 for enemy name 
        if (!join_tokens_range(enemy_name, elen, tokens, against_pos + 1, n - 1)) {
            free(card_name); free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }
        // adds or updates codex entry linking enemy with the effective card
        result = add_codex_counter(state, enemy_name, "card", card_name);

        if (result == 1) {
            //new codex entry
            printf("» Codex entry created: %s\n", enemy_name);
        } else if (result == 2) {
            //existing codex entry was updated
            printf("» Codex entry updated: %s\n", enemy_name);
        } else if (result == 0) {
            //already recorded
            printf("» Effectiveness already noted\n");
        } else {
            //error , frees without changing coex entry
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
        //index of against for tracking enemy name
        int against_pos = -1;
        int i;
        char *relic_name;
        char *enemy_name;
        int result;
        //rlen for relic name length , elen for enemy name length
        int rlen = 0, elen = 0;
        //finds word against
        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }

        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }
        // checks that before "against" is exactly "is effective"
        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether from index 3 to  against_pos - 3 is a valid relic name
        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether from index against_pos + 1 to  n-1 is a valid enemy name
        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all relic name tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= against_pos - 3; i++)
            rlen += strlen(tokens[i]) + 1;
        //sum of lengths of all enemy name tokens and spaces
        //+1 for null terminator
        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold relic name length
        relic_name = malloc(rlen);
        if (relic_name == NULL) { free_tokens(tokens, n); return 0; }
        //allocates memory on heap to hold enemy name length
        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(relic_name);
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to against_pos-3 for relic name 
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
        // adds or updates codex entry linking enemy with the effective relic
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
        //index of against for tracking enemy name
        int against_pos = -1;
        int i;
        char *potion_name;
        char *enemy_name;
        int result;
        //plen for potion name length , elen for enemy name length
        int plen = 0, elen = 0;

        for (i = 3; i < n; i++) {
            if (strcmp(tokens[i], "against") == 0) {
                against_pos = i;
                break;
            }
        }

        if (against_pos == -1) { free_tokens(tokens, n); return 0; }
        if (against_pos < 6)   { free_tokens(tokens, n); return 0; }
        // checks that before "against" is exactly "is effective"
        if (strcmp(tokens[against_pos - 2], "is") != 0 ||
            strcmp(tokens[against_pos - 1], "effective") != 0) {
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether from index 3 to  against_pos - 3 is a valid potion name
        if (!is_valid_name(local_line, 3, against_pos - 3)) {
            free_tokens(tokens, n);
            return 0;
        }

        if (!is_valid_name(local_line, against_pos + 1, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all potion name tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= against_pos - 3; i++)
            plen += strlen(tokens[i]) + 1;

        for (i = against_pos + 1; i <= n - 1; i++)
            elen += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold potion name length
        potion_name = malloc(plen);
        if (potion_name == NULL) { free_tokens(tokens, n); return 0; }

        enemy_name = malloc(elen);
        if (enemy_name == NULL) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to against_pos-3 for potion name 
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
        // adds or updates codex entry linking enemy with the effective potion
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
        //uses pointer since card name is unknown at compile time
        char *card;
        //tracks total length for card name
        int len = 0;
        int i;
        //checks whether from index 3 to n-3 is a valid name
        if (!is_valid_name(local_line, 3, n - 3)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all name tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 3; i++)
            len += strlen(tokens[i]) + 1;
        //allocates memory on heap to hold card name length
        card = malloc(len);
        //checks whether malloc failed, if failed frees tokens
        if (card == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-3 for card name 
        if (!join_tokens_range(card, len, tokens, 3, n - 3)) {
            free(card);
            free_tokens(tokens, n);
            return 0;
        }
        //adds exhaust characteristic to card 
        if (add_exhaust_tag(state, card)) {
            printf("» Card marked as exhaust: %s\n", card);
        } else {
            // already has the characteristic 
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
        //uses pointer since enemy name is unknown at compile time
        char *enemy_name;
        //tracks total length for enemy name
        int len = 0;
        int i;
        int bounty;
        //checks whether from index 2 to n-4 is a valid name
        if (!is_valid_name(local_line, 2, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all enemy name tokens and spaces
        //+1 for null terminator
        for (i = 2; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        enemy_name = malloc(len);
        if (enemy_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 2 to n-5 for enemy name 
        if (!join_tokens_range(enemy_name, len, tokens, 2, n - 4)) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether amount is positive
        if (!is_positive_integer(tokens[n - 2])) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }
        //converts string into integer with atoi
        bounty = atoi(tokens[n - 2]);
        //applies fight logic
        if (can_defeat_enemy(state, enemy_name)) {
            //applies victory effects
            apply_fight_victory_effects(state, enemy_name);
            //increases current game state's gold by bounty
            state->gold += bounty;
            printf("» Ironclad defeats %s and gains %d gold\n", enemy_name, bounty);
        } else {
            //applies defeat effects
            //decreases current game state's hp by 15
            state->current_hp -= 15;
            //it can be minimum 0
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
        //uses pointer since enemy name is unknown at compile time
        char *enemy_name;
        //tracks total length for enemy name
        int len = 0;
        int i;
        //checks whether from index 2 to n-1 is a valid name
        if (!is_valid_name(local_line, 2, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all enemy name tokens and spaces
        //+1 for null terminator
        for (i = 2; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        enemy_name = malloc(len);
        if (enemy_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 2 to n-1 for enemy name 
        if (!join_tokens_range(enemy_name, len, tokens, 2, n - 1)) {
            free(enemy_name);
            free_tokens(tokens, n);
            return 0;
        }
        //applies fight logic
        if (can_defeat_enemy(state, enemy_name)) {
            //applies victory effects
            //no gold effects
            apply_fight_victory_effects(state, enemy_name);
            printf("» Ironclad defeats %s\n", enemy_name);
        } else {
            //applies defeat effects
            //decreases current game state's hp by 15
            state->current_hp -= 15;
            //it can be minimum 0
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
        //uses pointer since potion name is unknown at compile time
        char *potion_name;
        //tracks total length for potion name
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all potion tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 1; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-1 for potion name 
        if (!join_tokens_range(potion_name, len, tokens, 3, n - 1)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //discards potion 
        if (discard_potion_copy(state, potion_name)) {
            printf("» Potion discarded: %s\n", potion_name);
        } else {
            //potion does not exist at the current game state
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
        //uses pointer since card name is unknown at compile time
        char *card_name;
        //tracks total length for card name
        int len = 0;
        int i;
        int price;
        //checks whether from index 3 to n-4 is a valid name
        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-4 for card name 
        if (!join_tokens_range(card_name, len, tokens, 3, n - 4)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether gold is positive
        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        price = atoi(tokens[n - 2]);
        // removes base card since it is sold 
        //adds the price to the current game state's gold
        if (remove_card_copy(state, card_name)) {
            state->gold += price;
            printf("» Card sold: %s\n", card_name);
        } else {
            //base card does not exist at the current game state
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
        //uses pointer since card name is unknown at compile time
        char *card_name;
        int len = 0;
        int i;
        int price;
        //checks whether from index 4 to n-4 is a valid name
        if (!is_valid_name(local_line, 4, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card tokens and spaces
        //+1 for null terminator
        for (i = 4; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        card_name = malloc(len);
        if (card_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 4 to n-4 for card name 
        if (!join_tokens_range(card_name, len, tokens, 4, n - 4)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether gold is positive
        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);
        // removes upgraded card since it is sold 
        //adds the price to the current game state's gold
        if (remove_upgraded_card_copy(state, card_name)) {
            state->gold += price;
            printf("» Upgraded card sold: %s\n", card_name);
        } else {
            //upgraded card does not exist at the current game state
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
        //uses pointer since potion name is unknown at compile time
        char *potion_name;
        int len = 0;
        int i;
        int price;
        //checks whether from index 3 to n-4 is a valid name
        if (!is_valid_name(local_line, 3, n - 4)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all potion tokens and spaces
        //+1 for null terminator
        for (i = 3; i <= n - 4; i++)
            len += strlen(tokens[i]) + 1;

        potion_name = malloc(len);
        if (potion_name == NULL) {
            free_tokens(tokens, n);
            return 0;
        }
        //joins tokens from index 3 to n-4 for potion name 
        if (!join_tokens_range(potion_name, len, tokens, 3, n - 4)) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }
        //checks whether gold is positive
        if (!is_positive_integer(tokens[n - 2])) {
            free(potion_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);

        //discards potion since it is sold
        if (discard_potion_copy(state, potion_name)) {
            //adds the price to the current game state's gold
            state->gold += price;
            printf("» Potion sold: %s\n", potion_name);
        } else {
            //potion does not exist at the current game state
            printf("» Potion not found: %s\n", potion_name);
        }

        free(potion_name);
        free_tokens(tokens, n);
        return 1;
    }
    // Ironclad upgrades card <card>
    if (n >= 4 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "upgrades") == 0 &&
        strcmp(tokens[2], "card") == 0) {
        //uses pointer since card name is unknown at compile time
        char *card_name;
        int len = 0;
        int i;
        //checks whether from index 3 to n-1 is a valid name
        if (!is_valid_name(local_line, 3, n - 1)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card tokens and spaces
        //+1 for null terminator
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
        //upgrades base card 
        if (upgrade_card_copy(state, card_name)) {
            printf("» Card upgraded: %s\n", card_name);
        } else {
            //card does not exist at the current game state
            printf("» Card not found: %s\n", card_name);
        }

        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }
        //Ironclad buys card <card> for <positive_integer> gold
    if (n >= 7 &&
        strcmp(tokens[0], "Ironclad") == 0 &&
        strcmp(tokens[1], "buys") == 0 &&
        strcmp(tokens[2], "card") == 0 &&
        strcmp(tokens[n - 3], "for") == 0 &&
        strcmp(tokens[n - 1], "gold") == 0) {
        //uses pointer since card name is unknown at compile time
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
        //checks whether amount is positive
        if (!is_positive_integer(tokens[n - 2])) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }

        price = atoi(tokens[n - 2]);
        //not enough state's gold 
        if (state->gold < price) {
            printf("» Not enough gold\n");
            free(card_name);
            free_tokens(tokens, n);
            return 1;
        }
        //adds card if valid
        if (!add_card(state, card_name)) {
            free(card_name);
            free_tokens(tokens, n);
            return 0;
        }
        //buys card for the price
        //decreases current state's gold by price amount
        state->gold -= price;
        printf("» Card added: %s\n", card_name);
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }
    

    // QUERY BRANCHES

    // Deck size ?
    if (n == 3 &&
        strcmp(tokens[0], "Deck") == 0 &&
        strcmp(tokens[1], "size") == 0 &&
        strcmp(tokens[2], "?") == 0) {

        printf("» %d\n", deck_size(state));

        free_tokens(tokens, n);
        return 1;
    }

    // Floor ?
    //prints current state's current floor number
    if (n == 2 &&
        strcmp(tokens[0], "Floor") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %d\n", state->floor);

        free_tokens(tokens, n);
        return 1;
    }

    // Where ?
    //prints current state's current room type 
    if (n == 2 &&
        strcmp(tokens[0], "Where") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %s\n", state->current_room);

        free_tokens(tokens, n);
        return 1;
    }


    // Total gold ?
    //prints current state's current total gold value
    if (n == 3 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "gold") == 0 &&
        strcmp(tokens[2], "?") == 0) {

        printf("» %d\n", state->gold);

        free_tokens(tokens, n);
        return 1;
    }

    // Health ?
    //prints current state's current health and max health values
    if (n == 2 &&
        strcmp(tokens[0], "Health") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» %d/%d\n", state->current_hp, state->max_hp);

        free_tokens(tokens, n);
        return 1;
    }


    // Deck ?
    //prints all card entries as <count>,<name> pairs lexicographically
    if (n == 2 &&
        strcmp(tokens[0], "Deck") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_deck(state);

        free_tokens(tokens, n);
        return 1;
    }

    // Relics ?
    //prints all relic names separated by , lexicographically
    if (n == 2 &&
        strcmp(tokens[0], "Relics") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_relics(state);

        free_tokens(tokens, n);
        return 1;
    }

    // Potions ?
    //prints all potion entries as <count>,<name> pairs lexicographically
    if (n == 2 &&
        strcmp(tokens[0], "Potions") == 0 &&
        strcmp(tokens[1], "?") == 0) {

        printf("» ");
        print_potions(state);

        free_tokens(tokens, n);
        return 1;
    }

    // What is effective against <enemy> ?
    //prints all typed counters (card <name>, relic <name>, potion <name>) lexicographically
    if (n >= 6 &&
        strcmp(tokens[0], "What") == 0 &&
        strcmp(tokens[1], "is") == 0 &&
        strcmp(tokens[2], "effective") == 0 &&
        strcmp(tokens[3], "against") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {
        //uses pointer since enemy name is unknown at compile time
        char *enemy_name;
        int len = 0;
        int i;
        //checks whether from index 4 to n-2 is a valid name
        if (!is_valid_name(local_line, 4, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all enemy tokens and spaces
        //+1 for null terminator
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
    //prints all exhaust-tagged card names lexicographically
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
        //uses pointer since enemy name is unknown at compile time
        char *enemy;
        int len = 0;
        int i;
        //checks whether from index 1 to n-2 is a valid name
        if (!is_valid_name(local_line, 1, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all enemy tokens and spaces
        //+1 for null terminator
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
        //prints the number of times the enemy has been defeated
        printf("» %d\n", defeated_count_of(state, enemy));
        free(enemy);
        free_tokens(tokens, n);
        return 1;
    }
    // Total card <card> ?
    if (n >= 4 &&
        strcmp(tokens[0], "Total") == 0 &&
        strcmp(tokens[1], "card") == 0 &&
        strcmp(tokens[n - 1], "?") == 0) {
        //uses pointer since card name is unknown at compile time
        char *card_name;
        int len = 0;
        int i;
        //checks whether from index 2 to n-2 is a valid name
        if (!is_valid_name(local_line, 2, n - 2)) {
            free_tokens(tokens, n);
            return 0;
        }
        //sum of lengths of all card tokens and spaces
        //+1 for null terminator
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
        // prints total card count by base count + upgraded count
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
        //uses pointer since card name is unknown at compile time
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
        // prints total upgraded count
        printf("» %d\n", total_upgraded_card_count(state, card_name));
        free(card_name);
        free_tokens(tokens, n);
        return 1;
    }
    //frees all tokens when execution is over
    free_tokens(tokens, n); 
    return 0;
}


