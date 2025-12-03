#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECK_SIZE 21
#define COLS 3
#define ROWS (DECK_SIZE / COLS)
#define MAX_LINE 128

static char read_choice(void) {
    char buf[MAX_LINE];
    if (!fgets(buf, sizeof(buf), stdin)) return '\0';
    int i = 0;
    while (buf[i] && (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\r' || buf[i] == '\n')) i++;
    if (!buf[i]) return '\n';
    char c = buf[i];
    if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    return c;
}

int main(void) {
    int deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; ++i) deck[i] = i + 1; /* label cards 1..21 */

    printf("=== 21-Card Mind Trick ===\n\n");
    printf("I will show 21 cards (numbers 1..21). Pick one card in your mind.\n");
    printf("In each round I deal them into 3 columns. Tell me which column (1, 2 or 3)\n");
    printf("contains your card. After 3 rounds I will reveal the card.\n");
    printf("Press Enter when you're ready...");
    read_choice(); /* wait */

    for (int round = 0; round < 3; ++round) {
        /* deal into 3 columns (store as columns[c][r]) */
        int cols[COLS][ROWS];
        memset(cols, 0, sizeof(cols));
        for (int i = 0; i < DECK_SIZE; ++i) {
            int c = i % COLS;
            int r = i / COLS;
            cols[c][r] = deck[i];
        }

        /* print columns side-by-side */
        printf("\nRound %d — Columns (top to bottom):\n", round + 1);
        printf("---------------------------------\n");
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                printf("%3d ", cols[c][r]);
            }
            printf("\n");
        }
        printf("---------------------------------\n");
        printf("Which column is your card in? (enter 1, 2, or 3): ");

        char ch = read_choice();
        if (ch == '\0') { printf("\nInput ended. Exiting.\n"); return 0; }
        int chosenCol;
        if (ch >= '1' && ch <= '3') chosenCol = ch - '0';
        else {
            printf("Invalid input — assuming column 2.\n");
            chosenCol = 2;
        }

        /* Reassemble deck: place the chosen column in the middle.
           We will concatenate: first some column, then chosen column, then remaining.
           Which columns are first/last is chosen so chosen is in middle.
        */
        int order[3];
        if (chosenCol == 1) { order[0] = 1; order[1] = 0; order[2] = 2; } /* col 1 middle -> order 1,0,2 */
        else if (chosenCol == 2) { order[0] = 0; order[1] = 1; order[2] = 2; } /* 2 already middle */
        else { order[0] = 0; order[1] = 2; order[2] = 1; } /* col 3 middle -> order 0,2,1 */

        int newdeck[DECK_SIZE];
        int idx = 0;
        for (int pass = 0; pass < 3; ++pass) {
            int c = order[pass];
            for (int r = 0; r < ROWS; ++r) {
                newdeck[idx++] = cols[c][r];
            }
        }
        /* copy back to deck */
        for (int i = 0; i < DECK_SIZE; ++i) deck[i] = newdeck[i];
    }

    /* after 3 rounds the chosen card is at middle index (DECK_SIZE/2) */
    int result = deck[DECK_SIZE / 2];
    printf("\nI think your chosen card is: %d\n", result);
    printf("Was I right? (y/n) : ");
    char ans = read_choice();
    if (ans == 'y' || ans == 'Y') {
        printf("Great! Magic success.\n");
    } else {
        printf("Hmm — maybe a mistake in answers. Try again if you want.\n");
    }
    printf("Thanks for playing!\n");
    return 0;
}
