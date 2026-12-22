#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 8
#define COL 16

int main() {
    int px = 2, py = 2;
    int coin_x, coin_y;
    int trap_x, trap_y;
    int score = 0;
    int game_over = 0;
    char move;
    int r, c;

    srand(time(0));

    coin_x = rand() % (COL - 2) + 1;
    coin_y = rand() % (ROW - 2) + 1;

    trap_x = rand() % (COL - 2) + 1;
    trap_y = rand() % (ROW - 2) + 1;

    if (trap_x == px && trap_y == py) {
        trap_x = 5;
        trap_y = 4;
    }

    while (game_over == 0) {
        printf("\033[H\033[J");

        for (r = 0; r < ROW; r++) {
            for (c = 0; c < COL; c++) {
                if (r == 0 || r == ROW - 1 || c == 0 || c == COL - 1) {
                    printf("#");
                } else if (r == py && c == px) {
                    printf("@");
                } else if (r == coin_y && c == coin_x) {
                    printf("*");
                } else if (r == trap_y && c == trap_x) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("Score: %d\n", score);
        printf("Move (w/a/s/d, q=quit): ");
        scanf(" %c", &move);

        if (move == 'w' || move == 'W') {
            py--;
        } else if (move == 's' || move == 'S') {
            py++;
        } else if (move == 'a' || move == 'A') {
            px--;
        } else if (move == 'd' || move == 'D') {
            px++;
        } else if (move == 'q' || move == 'Q') {
            break;
        }

        if (px == 0 || px == COL - 1 || py == 0 || py == ROW - 1) {
            game_over = 1;
        }

        if (px == trap_x && py == trap_y) {
            game_over = 1;
        }

        if (px == coin_x && py == coin_y) {
            score++;
            coin_x = rand() % (COL - 2) + 1;
            coin_y = rand() % (ROW - 2) + 1;
            trap_x = rand() % (COL - 2) + 1;
            trap_y = rand() % (ROW - 2) + 1;
        }
    }

    printf("\nGame Over! Final Score: %d\n", score);
    return 0;
}
