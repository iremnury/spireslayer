#include <string.h>
#include <ctype.h>
#include "parser.h"
#include "state.h"
#include "constants.h"

static const char *reserved_keywords[] = {
    "Ironclad", "gains", "gold", "max", "hp", "card", "relic", "potion",
    "buys", "for", "removes", "upgraded", "upgrades", "enters", "room",
    "learns", "is", "effective", "against", "fights", "heals", "takes",
    "damage", "discards", "sells", "marks", "as", "exhaust", "Total",
    "Floor", "Where", "Deck", "size", "Relics", "Potions", "What",
    "Defeated", "Health", "Exhausts", "Exit", "None", "Boss", "Elite",
    "Event", "Monster", "Rest", "Shop", "Treasure"};
    

static const int reserved_count = sizeof(reserved_keywords) / sizeof(reserved_keywords[0]);

void chomp_newline(char *line) {
    size_t len = strlen(line);

    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
}

void trim_spaces(char *line) {
    char temp[MAX_LINE_LENGTH + 2];
    int i = 0, j = 0;
    int len = (int)strlen(line);

    while (line[i] == ' ') i++;

    while (len > i && line[len - 1] == ' ') len--;

    while (i < len) {
        temp[j++] = line[i++];
    }
    temp[j] = '\0';

    strcpy(line, temp);
}

int tokenize(const char *line, char tokens[][MAX_TOKEN_LENGTH], int max_tokens) {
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

int is_positive_integer(const char *s) {
    int i;

    if (s == NULL || s[0] == '\0') return 0;
    if (s[0] == '0') return 0;

    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    return 1;
}

int is_valid_room(const char *room) {
    return strcmp(room, "Monster") == 0 ||
           strcmp(room, "Elite") == 0 ||
           strcmp(room, "Rest") == 0 ||
           strcmp(room, "Shop") == 0 ||
           strcmp(room, "Treasure") == 0 ||
           strcmp(room, "Event") == 0 ||
           strcmp(room, "Boss") == 0;
}

int is_reserved_word(const char *word) {
    int i;
    for (i = 0; i < reserved_count; i++) {
        if (strcmp(word, reserved_keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_plain_alpha_word(const char *word) {
    int i;

    if (word == NULL || word[0] == '\0') {
        return 0;
    }

    for (i = 0; word[i] != '\0'; i++) {
        if (!isalpha((unsigned char)word[i])) {
            return 0;
        }
    }

    return 1;
}

int join_tokens_range(char *dest, int dest_size, char tokens[][MAX_TOKEN_LENGTH], int start, int end) {
    int i;
    int first = 1;
    dest[0] = '\0';

    if (start > end) return 0;

    for (i = start; i <= end; i++) {
        if (!is_plain_alpha_word(tokens[i])) {
            return 0;
        }

        if (is_reserved_word(tokens[i])) {
            return 0;
        }

        if (!first) {
            if ((int)strlen(dest) + 1 >= dest_size) return 0;
            strcat(dest, " ");
        }

        if ((int)strlen(dest) + (int)strlen(tokens[i]) >= dest_size) {
            return 0;
        }

        strcat(dest, tokens[i]);
        first = 0;
    }

    return 1;
}

int is_valid_name(const char *line, int start_token, int end_token) {
    int i = 0;
    int token_index = 0;

    while (line[i] != '\0') {
        int current_token;
        int space_count = 0;

        while (line[i] == ' ') {
            i++;
        }

        if (line[i] == '\0') {
            break;
        }

        current_token = token_index;

        while (line[i] != '\0' && line[i] != ' ') {
            i++;
        }

        token_index++;

        while (line[i] == ' ') {
            space_count++;
            i++;
        }

        if (current_token >= start_token && current_token < end_token){
            if (space_count >= 2) {
                return 0;
            }
        }
    }

    return 1;
}


