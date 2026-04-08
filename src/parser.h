#ifndef PARSER_H
#define PARSER_H
#include "constants.h"
// removes the trailing newline character from a string
void chomp_newline(char *line);
// trims leading and trailing spaces from a string 
void trim_spaces(char *line);
// splits a string into tokens separated by spaces, returns token count or -1 on error
int tokenize(const char *line, char **tokens, int max_tokens);
// returns 1 if the string is a valid positive integer , 0 for error
int is_positive_integer(const char *s);
// returns 1 if the string matches one of the valid room types, 0 for error
int is_valid_room(const char *room);
// returns 1 if the word matches a reserved keyword, 0 for unmatched
int is_reserved_word(const char *word);
// returns 1 if the word contains only alphabetic characters, 0 for error
int is_plain_alpha_word(const char *word);
// joins tokensinto a string in dest with single spaces
int join_tokens_range(char *dest, int dest_size, char **tokens, int start, int end);
// returns 1 if tokens are separated by single spaces only for a name 
int is_valid_name(const char *line, int start_token, int end_token);

#endif
