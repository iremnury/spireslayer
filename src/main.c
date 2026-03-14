#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


#define MAX_LINE_LENGTH 1024

typedef struct {
    int gold;
    int current_hp;
    int max_hp;
    int floor;
    char current_room[16];
} GameState;

static void init_game_state(GameState *state) {
    state->gold = 0;
    state->current_hp = 80;
    state->max_hp = 80;
    state->floor = 0;
    strcpy(state->current_room, "NONE");
}

static void chomp_newline(char *line) {
    size_t len = strlen(line);

    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
}

#define MAX_TOKENS 128
#define MAX_TOKEN_LENGTH 128

static int tokenize(const char *line, char tokens[][MAX_TOKEN_LENGTH], int max_tokens) {
    int count = 0;
    int i = 0;

    while (line[i] != '\0') {
        while (line[i] == ' ') {
            i++;
        }

        if (line[i] == '\0') {
            break;
        }

        if (count >= max_tokens) {
            return -1;
        }

        int j = 0;
        while (line[i] != '\0' && line[i] != ' ') {
            if (j < MAX_TOKEN_LENGTH - 1) {
                tokens[count][j++] = line[i];
            }
            i++;
        }

        tokens[count][j] = '\0';
        count++;
    }

    return count;
}

static int is_positive_integer(const char *s) {
    int i;

    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    if (s[0] == '0') {
        return 0;
    }

    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    return 1;
}

static int is_valid_room(const char *room) {
    return strcmp(room, "Monster") == 0 ||
           strcmp(room, "Elite") == 0 ||
           strcmp(room, "Rest") == 0 ||
           strcmp(room, "Shop") == 0 ||
           strcmp(room, "Treasure") == 0 ||
           strcmp(room, "Event") == 0 ||
           strcmp(room, "Boss") == 0;
}


static int execute_line(GameState *state, const char *line) {
    /*
     * Implement the Spring 2026 "spireslayer" grammar here.
     *
     * A typical approach is:
     * 1. Parse the whole line.
     * 2. Reject malformed input by returning 0.
     * 3. Apply semantic checks and print the required response.
     * 4. Return 1 after printing any non-INVALID response.
     */
 char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int n = tokenize(line, tokens, MAX_TOKENS);
    int value;

    if (n <= 0) {
        return 0;
    }

    /* Queries */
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

    /* Ironclad gains <n> gold */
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

    /* Ironclad heals <n> hp */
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

    /* Ironclad takes <n> damage */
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

    /* Ironclad gains <n> max hp */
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

    /* Ironclad enters <room> room */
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

    return 0;
}

int main(void) {
    char line[MAX_LINE_LENGTH + 2];
    GameState state;

    init_game_state(&state);

    while (1) {
        printf(">> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        chomp_newline(line);

        if (strcmp(line, "Exit") == 0) {
            break;
        }

        if (!execute_line(&state, line)) {
            printf("INVALID\n");
        }
    }

    return 0;
}
