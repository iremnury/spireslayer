#include <string.h>
#include <stdlib.h> 
#include <ctype.h>
#include "parser.h"
#include "state.h"
#include "constants.h"
//list of reserved keywords that have a special meaning
static const char *reserved_keywords[] = {
    "Ironclad", "gains", "gold", "max", "hp", "card", "relic", "potion",
    "buys", "for", "removes", "upgraded", "upgrades", "enters", "room",
    "learns", "is", "effective", "against", "fights", "heals", "takes",
    "damage", "discards", "sells", "marks", "as", "exhaust", "Total",
    "Floor", "Where", "Deck", "size", "Relics", "Potions", "What",
    "Defeated", "Health", "Exhausts", "Exit"};
    
//total number of reserved keywords
static const int reserved_count = sizeof(reserved_keywords) / sizeof(reserved_keywords[0]);
// removes trailing newline character from a string by replacing '\n' with '\0'
void chomp_newline(char *line) {
    size_t len = strlen(line);
    // checks if string is non-empty and ends with a newline
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
}
// trims leading and trailing spaces from a string 
void trim_spaces(char *line) {
    char temp[MAX_LINE_LENGTH + 2];
    int i = 0, j = 0;
    int len = (int)strlen(line);
    // skips leading spaces by increasing the start index
    while (line[i] == ' ') i++;
    // goes back to the end index to skip trailing spaces
    while (len > i && line[len - 1] == ' ') len--;
    // copies trimmed line into temp
    while (i < len) {
        temp[j++] = line[i++];
    }
    //null-termination character at the end for the copied string
    temp[j] = '\0';
    //copies temp into original line
    strcpy(line, temp);
}
//splits a string into tokens separated by spaces.
// stores each token after malloc string in the tokens[] array.
// returns the number of tokens found or -1 as error
int tokenize(const char *line, char **tokens, int max_tokens) {
    int count = 0;
    int i = 0;
    // skips any spaces
    while (line[i] != '\0') {
        while (line[i] == ' ') i++;
        //reaches end of the string
        if (line[i] == '\0') break;
        //frees tokens and returns error
        if (count >= max_tokens) {
            while (--count >= 0) free(tokens[count]);
            return -1;
        }
        //start of current token
        int start = i;
        //searches for '\0' or ' ' for token boundary
        while (line[i] != '\0' && line[i] != ' ') i++;
        int len = i - start;
        // allocates memory for the token 
        //+1 for null terminator
        tokens[count] = malloc(len + 1);
        //if malloc fails,frees tokens and returns error
        if (tokens[count] == NULL) {
            while (--count >= 0) free(tokens[count]);
            return -1;
        }
        //copies tokens from one place in memory to another
        memcpy(tokens[count], line + start, len);
        tokens[count][len] = '\0';
        count++;
    }
    //returns total number of tokens
    return count;
}
//joins tokens from index start to end into string
//returns 1 on success, 0 on error 
int join_tokens_range(char *dest, int dest_size, char **tokens, int start, int end) {
    int i;
    int first = 1;
    //desination string
    dest[0] = '\0';
    //invalid index comparison
    if (start > end) return 0;

    for (i = start; i <= end; i++) {
        //checks for no symbols and no digits rule
        if (!is_plain_alpha_word(tokens[i])) return 0;
        //checks for no reserved keywords rule
        if (is_reserved_word(tokens[i])) return 0;

        if (!first) {
            //checks for error before appending space
            if ((int)strlen(dest) + 1 >= dest_size) return 0;
            strcat(dest, " ");
        }
        //checks for error before appending next token
        if ((int)strlen(dest) + (int)strlen(tokens[i]) >= dest_size) return 0;
        //appends current token to destination string
        strcat(dest, tokens[i]);
        //marks that at least one token has been added
        first = 0;
    }

    return 1;
}

int is_positive_integer(const char *s) {
    int i;
    //returns 0 for NULL, empty strings 
    if (s == NULL || s[0] == '\0') return 0;
    //and any number starting with 0 since no leading zero rule
    if (s[0] == '0') return 0;
    //checks for every character to be a digit
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    return 1;
}
// returns 1 if the string matches one of the valid room types, 0 for error
int is_valid_room(const char *room) {
    return strcmp(room, "Monster") == 0 ||
           strcmp(room, "Elite") == 0 ||
           strcmp(room, "Rest") == 0 ||
           strcmp(room, "Shop") == 0 ||
           strcmp(room, "Treasure") == 0 ||
           strcmp(room, "Event") == 0 ||
           strcmp(room, "Boss") == 0;
}
// returns 1 if the word matches any reserved keyword, 0 for error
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
    //returns 0 for NULL, empty strings 
    if (word == NULL || word[0] == '\0') {
        return 0;
    }
    //checks for every character to be a letter
    for (i = 0; word[i] != '\0'; i++) {
        if (!isalpha((unsigned char)word[i])) {
            //error for non-alphabetic character
            return 0;
        }
    }

    return 1;
}
//returns 1 if a name contains only one space between its words, 0 for error
int is_valid_name(const char *line, int start_token, int end_token) {
    int i = 0;
    int token_index = 0;

    while (line[i] != '\0') {
        int current_token;
        int space_count = 0;
        // skips leading spaces before the next token
        while (line[i] == ' ') {
            i++;
        }
        //reaches end of string not valid
        if (line[i] == '\0') {
            break;
        }
        //tracks which token loop currently at
        current_token = token_index;
        //passes token's letters
        while (line[i] != '\0' && line[i] != ' ') {
            i++;
        }

        token_index++;
        //counts spaces after this token
        while (line[i] == ' ') {
            space_count++;
            i++;
        }
        //if token is within start and end boundaries, checks for space count
        if (current_token >= start_token && current_token < end_token){
            if (space_count >= 2) {
                return 0;
            }
        }
    }

    return 1;
}

