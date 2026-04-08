#include <stdio.h>
#include <string.h>
#include "state.h"
#include "parser.h"
#include "execute.h"

int main(void) {
    // +2 leaves room for newline and null terminator safely
    char line[MAX_LINE_LENGTH + 2];
    GameState state;

    // set up the initial empty game state
    init_game_state(&state);

    while (1) {
        // print prompt before every command
        printf(">> ");
        fflush(stdout);

        // stop cleanly on eof
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        // normalize the input line before parsing
        chomp_newline(line);
        trim_spaces(line);

        // exact Exit command ends the program
        if (strcmp(line, "Exit") == 0) {
            break;
        }

        // execute the line, otherwise print INVALID
        if (!execute_line(&state, line)) {
            printf("» INVALID\n");
        }
    }
    
    // free all heap memory before leaving
    free_game_state(&state);
    return 0;
}
