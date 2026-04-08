CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -pedantic

.PHONY: default grade clean

default: spireslayer

spireslayer: src/main.c src/execute.c src/fight.c src/parser.c src/query.c src/state.c 
	$(CC) $(CFLAGS) -o $@ $^


asan:
	$(CC) $(CFLAGS) -fsanitize=address,undefined -g -o spireslayer_asan \
	src/main.c src/execute.c src/fight.c src/parser.c src/query.c src/state.c

asan-grade: asan
	python3 test/grader.py ./spireslayer_asan test-cases
	
grade:
	python3 test/grader.py ./spireslayer test-cases

clean:
	rm -f spireslayer

	