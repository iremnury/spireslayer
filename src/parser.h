#ifndef PARSER_H
#define PARSER_H
#include "constants.h"



void chomp_newline(char *line);
void trim_spaces(char *line);

int tokenize(const char *line, char tokens[][MAX_TOKEN_LENGTH], int max_tokens);

int is_positive_integer(const char *s);
int is_valid_room(const char *room);

int is_reserved_word(const char *word);
int is_plain_alpha_word(const char *word);
int join_tokens_range(char *dest, int dest_size, char tokens[][MAX_TOKEN_LENGTH], int start, int end);

int is_valid_name(const char *line, int start_token, int end_token);

#endif
