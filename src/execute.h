#ifndef EXECUTE_H
#define EXECUTE_H

#include "state.h"
//executes each line and updates game state
//returns 0 on error, 1 on success
int execute_line(GameState *state, const char *line);

#endif

