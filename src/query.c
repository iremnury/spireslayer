#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "state.h"
#include "query.h"
#include "constants.h"

typedef struct {
    char *name;
    int count;
    int upgraded;
    int exhaust;
} DeckQueryEntry;

// sorts strings like card Bash or potion Fire Potion lexicographically
static void sort_effective_entries(char **arr, int n) {
    int i, j;
    char *temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void print_effective_against(const GameState *state, const char *enemy) {
    int idx = find_codex_index(state, enemy);
    char **entries;
    int i;

    // if no codex entry exists, print the required message
    if (idx == -1) {
        printf("No codex data for %s\n", enemy);
        return;
    }

    // allocate one string slot per stored counter
    entries = malloc(state->codex[idx].counter_count * sizeof(char *));
    if (entries == NULL) return;

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        // +2 is for the space and null terminator
        entries[i] = malloc(strlen(state->codex[idx].counters[i].type) +
                            strlen(state->codex[idx].counters[i].name) + 2);
        if (entries[i] == NULL) {
            while (--i >= 0) free(entries[i]);
            free(entries);
            return;
        }

        // build strings like card Bash
        snprintf(entries[i], strlen(state->codex[idx].counters[i].type) +
                     strlen(state->codex[idx].counters[i].name) + 2,
         "%s %s",
         state->codex[idx].counters[i].type,
         state->codex[idx].counters[i].name);
    }

    // required output order is lexicographic on the full printed string
    sort_effective_entries(entries, state->codex[idx].counter_count);

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        if (i > 0) printf(", ");
        printf("%s", entries[i]);
    }
    printf("\n");

    // free temporary strings after printing
    for (i = 0; i < state->codex[idx].counter_count; i++)
        free(entries[i]);
    free(entries);
}

// generic helper for sorting an array of names
static void sort_strings(char **arr, int n) {
    int i, j;
    char *temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// sorts deck entries by base name, then puts base before upgraded
static void sort_deck_entries(DeckQueryEntry arr[], int n) {
    int i, j;
    DeckQueryEntry temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            int cmp = strcmp(arr[i].name, arr[j].name);

            if (cmp > 0 || (cmp == 0 && arr[i].upgraded > arr[j].upgraded)) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void print_deck(const GameState *state) {
    DeckQueryEntry *entries; 
    int entry_count = 0;
    int i;

    if (state->card_count == 0) {
        printf("None\n");
        return;
    }

    // each card type can appear as base and upgraded, so reserve 2 slots each
    entries = malloc(state->card_count * 2 * sizeof(DeckQueryEntry));
    if (entries == NULL) {
        return;
    }

    for (i = 0; i < state->card_count; i++) {
        // add a separate entry for base copies if count is nonzero
        if (state->cards[i].base_count > 0) {
            entries[entry_count].name = malloc(strlen(state->cards[i].name) + 1);
            if (entries[entry_count].name == NULL) {
                while (--entry_count >= 0) free(entries[entry_count].name);
                free(entries);
                return;
            }
            strcpy(entries[entry_count].name, state->cards[i].name);
            entries[entry_count].count = state->cards[i].base_count;
            entries[entry_count].upgraded = 0;
            entries[entry_count].exhaust = is_exhaust_card(state, state->cards[i].name);
            entry_count++;
        }

        // add another entry for upgraded copies if count is nonzero
        if (state->cards[i].upgraded_count > 0) {
            entries[entry_count].name = malloc(strlen(state->cards[i].name) + 1);
            if (entries[entry_count].name == NULL) {
                while (--entry_count >= 0) free(entries[entry_count].name);
                free(entries);
                return;
            }
            strcpy(entries[entry_count].name, state->cards[i].name);
            entries[entry_count].count = state->cards[i].upgraded_count;
            entries[entry_count].upgraded = 1;
            entries[entry_count].exhaust = is_exhaust_card(state, state->cards[i].name);
            entry_count++;
        }
    }

    if (entry_count == 0) {
        printf("None\n");
        free(entries); 
        return;
    }

    sort_deck_entries(entries, entry_count);

    for (i = 0; i < entry_count; i++) {
        if (i > 0) {
            printf(", ");
        }

        printf("%d %s", entries[i].count, entries[i].name);

        // upgraded cards are shown with +
        if (entries[i].upgraded) {
            printf("+");
        }

        // exhaust cards are shown with *
        if (entries[i].exhaust) {
            printf("*");
        }
    }
    printf("\n");

    // clean up copied names
    for (i = 0; i < entry_count; i++) free(entries[i].name);
    free(entries);
}

void print_relics(const GameState *state) {
    char **names;
    int i;

    if (state->relic_count == 0) {
        printf("None\n");
        return;
    }

    // make a temporary copy so sorting does not touch actual state
    names = malloc(state->relic_count * sizeof(char *)); 
    if (names == NULL) {
        return;
    }

    for (i = 0; i < state->relic_count; i++) {
        names[i] = malloc(strlen(state->relics[i].name) + 1);
        if (names[i] == NULL) {
            while (--i >= 0) free(names[i]);
            free(names);
            return;
        }
        strcpy(names[i], state->relics[i].name);
    }

    sort_strings(names, state->relic_count);

    for (i = 0; i < state->relic_count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%s", names[i]);
    }

    printf("\n");

    for (i = 0; i < state->relic_count; i++) free(names[i]);
    free(names);
}

void print_potions(const GameState *state) {
    PotionEntry temp[3];
    int count = 0;
    int i, j;
    PotionEntry swap;

    // copy only active potion entries with positive count
    for (i = 0; i < state->potion_type_count; i++) {
        if (state->potions[i].count > 0) {
            temp[count] = state->potions[i];
            count++;
        }
    }

    if (count == 0) {
        printf("None\n");
        return;
    }

    // sort by potion name
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(temp[i].name, temp[j].name) > 0) {
                swap = temp[i];
                temp[i] = temp[j];
                temp[j] = swap;
            }
        }
    }

    for (i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d %s", temp[i].count, temp[i].name);
    }

    printf("\n");
}

void print_exhausts(const GameState *state) {
    char **names;
    int i;

    if (state->exhaust_count == 0) {
        printf("None\n");
        return;
    }

    // creates sortable copies of exhaust names
    names = malloc(state->exhaust_count * sizeof(char *));
    if (names == NULL) {
        return;
    }

    for (i = 0; i < state->exhaust_count; i++) {
        names[i] = malloc(strlen(state->exhausts[i].name) + 1);
        if (names[i] == NULL) {
            while (--i >= 0) free(names[i]);
            free(names);
            return;
        }
        strcpy(names[i], state->exhausts[i].name);
    }

    sort_strings(names, state->exhaust_count);

    for (i = 0; i < state->exhaust_count; i++) {
        if (i > 0) printf(", ");
        printf("%s", names[i]);
    }

    printf("\n");

    for (i = 0; i < state->exhaust_count; i++) free(names[i]);
    free(names);
}

