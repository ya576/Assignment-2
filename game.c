#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60

enum Direction {
    UP, DOWN, LEFT, RIGHT, STOP
};

enum Direction dir;
int score;
int fruit_x, fruit_y;
int head_x, head_y;
int tail_length;
int tail_x[100];
int tail_y[100];

void setup();
void draw();
void input();
void game_play();
void clear_screen();

int main() {
    srand(time(NULL));
    setup();

    while (1) {
        draw();
        input();
        game_play();
        Sleep(80);  // game speed
    }
}

void input() {
    if (kbhit()) {     // check if key was pressed
        char ch = _getch();
        switch (ch) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': exit(0);
        }
    }
}

void game_play() {
    // Move tail
    for (int i = tail_length - 1; i > 0; i--) {
        tail_x[i] = tail_x[i - 1];
        tail_y[i] = tail_y[i - 1];
    }
    tail_x[0] = head_x;
    tail_y[0] = head_y;

    // Move head
    switch (dir) {
        case UP: head_y--; break;
        case DOWN: head_y++; break;
        case LEFT: head_x--; break;
        case RIGHT: head_x++; break;
        case STOP: break;
    }

    // Wall wrap
    if (head_x < 0) head_x = WIDTH - 1;
    else if (head_x >= WIDTH) head_x = 0;

    if (head_y < 0) head_y = HEIGHT - 1;
    else if (head_y >= HEIGHT) head_y = 0;

    // Tail collision
    for (int i = 0; i < tail_length; i++) {
        if (tail_x[i] == head_x && tail_y[i] == head_y) {
            printf("\nYou hit your tail! GAME OVER!!!\n");
            exit(0);
        }
    }

    // Fruit collision
    if (head_x == fruit_x && head_y == fruit_y) {
        score += 10;
        tail_length++;
        fruit_x = rand() % WIDTH;
        fruit_y = rand() % HEIGHT;
    }
}

void setup() {
    head_x = WIDTH / 2;
    head_y = HEIGHT / 2;
    fruit_x = rand() % WIDTH;
    fruit_y = rand() % HEIGHT;
    dir = STOP;
    score = 0;
    tail_length = 0;
}

void draw() {
    clear_screen();

    printf("====== SNAKE GAME (Windows Edition, No Termios) ======\n");
    printf("Controls: W A S D    Exit: X\n\n");

    // Top border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {

            if (j == head_x && i == head_y)
                printf("O");
            else if (j == fruit_x && i == fruit_y)
                printf("F");
            else {
                int printed = 0;
                for (int k = 0; k < tail_length; k++) {
                    if (tail_x[k] == j && tail_y[k] == i) {
                        printf("o");
                        printed = 1;
                        break;
                    }
                }
                if (!printed) printf(" ");
            }
        }
        printf("#\n");
    }

    // Bottom border
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
}

void clear_screen() {
    system("cls");
}
