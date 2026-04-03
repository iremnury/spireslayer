#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "query.h"
#include "constants.h"

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
    int upgraded;
    int exhaust;
} DeckQueryEntry;

#define MAX_EFFECTIVE_ENTRY_LEN (MAX_NAME_LENGTH + 16)

static void sort_effective_entries(char arr[][MAX_EFFECTIVE_ENTRY_LEN], int n) {
    int i, j;
    char temp[MAX_EFFECTIVE_ENTRY_LEN];

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }
        }
    }
}

static void sort_strings(char arr[][MAX_NAME_LENGTH], int n) {
    int i, j;
    char temp[MAX_NAME_LENGTH];

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }
        }
    }
}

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
    DeckQueryEntry *entries; //⭐️
    int entry_count = 0;
    int i;


    //⭐️
    int max_entries;

    if (state->card_count == 0) {
        printf("None\n");
        return;
    }

    max_entries = state->card_count * 2;
    entries = malloc(max_entries * sizeof(DeckQueryEntry));
    if (entries == NULL) {
        return;
    }




    for (i = 0; i < state->card_count; i++) {
        if (state->cards[i].base_count > 0) {
            strcpy(entries[entry_count].name, state->cards[i].name);
            entries[entry_count].count = state->cards[i].base_count;
            entries[entry_count].upgraded = 0;
            entries[entry_count].exhaust = is_exhaust_card(state, state->cards[i].name);
            entry_count++;
        }

        if (state->cards[i].upgraded_count > 0) {
            strcpy(entries[entry_count].name, state->cards[i].name);
            entries[entry_count].count = state->cards[i].upgraded_count;
            entries[entry_count].upgraded = 1;
            entries[entry_count].exhaust = is_exhaust_card(state, state->cards[i].name);
            entry_count++;
        }
    }

    if (entry_count == 0) {
        printf("None\n");
        free(entries); //⭐️
        return;
    }

    sort_deck_entries(entries, entry_count);

    for (i = 0; i < entry_count; i++) {
        if (i > 0) {
            printf(", ");
        }

        printf("%d %s", entries[i].count, entries[i].name);

        if (entries[i].upgraded) {
            printf("+");
        }

        if (entries[i].exhaust) {
            printf("*");
        }
    }

    printf("\n");
    free(entries);
}

void print_relics(const GameState *state) {
    char (*names)[MAX_NAME_LENGTH]; //⭐️
    int i;

    if (state->relic_count == 0) {
        printf("None\n");
        return;
    }

    names = malloc(state->relic_count * sizeof(*names)); //⭐️
    if (names == NULL) {
        return;
    }

    for (i = 0; i < state->relic_count; i++) {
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
    free(names);
}

void print_potions(const GameState *state) {
    PotionEntry temp[3];
    int count = 0;
    int i, j;
    PotionEntry swap;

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

void print_effective_against(const GameState *state, const char *enemy) {
    int idx = find_codex_index(state, enemy);
    char (*entries)[MAX_EFFECTIVE_ENTRY_LEN]; //⭐️
    int i;

    if (idx == -1) {
        printf("No codex data for %s\n", enemy);
        return;
    }

    entries = malloc(state->codex[idx].counter_count * sizeof(*entries)); //⭐️
    if (entries == NULL) {
        return;
    }

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        snprintf(entries[i], MAX_EFFECTIVE_ENTRY_LEN, "%s %s",
                 state->codex[idx].counters[i].type,
                 state->codex[idx].counters[i].name);
    }

    sort_effective_entries(entries, state->codex[idx].counter_count);

    for (i = 0; i < state->codex[idx].counter_count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%s", entries[i]);
    }

    printf("\n");
    free(entries);
}

void print_exhausts(const GameState *state) {
    char (*names)[MAX_NAME_LENGTH]; //⭐️
    int i;

    if (state->exhaust_count == 0) {
        printf("None\n");
        return;
    }

    names = malloc(state->exhaust_count * sizeof(*names));
    if (names == NULL) {
        return;
    }

    for (i = 0; i < state->exhaust_count; i++) {
        strcpy(names[i], state->exhausts[i].name);
    }

    sort_strings(names, state->exhaust_count);

    for (i = 0; i < state->exhaust_count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%s", names[i]);
    }

    printf("\n");
    free(names);
}




