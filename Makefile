CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -pedantic

SRC := src/main.c src/parser.c src/state.c src/execute.c src/query.c src/fight.c
OBJ := $(SRC:.c=.o)

.PHONY: default grade clean

default: spireslayer

spireslayer: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

grade: spireslayer
	python3 test/grader.py ./spireslayer test-cases

clean:
	rm -f spireslayer $(OBJ)
	