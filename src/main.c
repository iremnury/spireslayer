#include <stdio.h>
#include <string.h>
#include "state.h"
#include "parser.h"
#include "execute.h"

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
        trim_spaces(line);

        if (strcmp(line, "Exit") == 0) {
            break;
        }

        if (!execute_line(&state, line)) {
            printf("» INVALID\n");
        }
    }
    
    free_game_state(&state);
    return 0;
}
