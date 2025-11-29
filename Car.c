#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH  7
#define HEIGHT 15
#define MAX_NAME 20
#define MAX_SCORES 5
#define SCORE_FILE "scores.txt"

typedef struct { 
    char name[MAX_NAME];
    int score;
} Entry;

void draw(int playerX, int enemies[HEIGHT]) {
    int y, x;
    system("cls");
    for (y = 0; y < HEIGHT; y++) {
        printf("|");
        for (x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == playerX) {
                printf("A");
            } else if (enemies[y] == x) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }
}

void loadScores(Entry scores[], int *count) {
    FILE *f = fopen(SCORE_FILE, "r");
    *count = 0;
    if (!f) return;
    while (*count < MAX_SCORES &&
           fscanf(f, "%19s %d", scores[*count].name, &scores[*count].score) == 2) {
        (*count)++;
    }
    fclose(f);
}

void saveScores(Entry scores[], int count) {
    FILE *f = fopen(SCORE_FILE, "w");
    int i;
    if (!f) return;
    for (i = 0; i < count; i++) {
        fprintf(f, "%s %d\n", scores[i].name, scores[i].score);
    }
    fclose(f);
}

void insertScore(Entry scores[], int *count, const char *name, int score) {
    int i, pos = *count;
    if (*count < MAX_SCORES) {
        (*count)++;
    }
    // find position (higher score first)
    for (i = 0; i < *count - 1; i++) {
        if (score > scores[i].score) {
            pos = i;
            break;
        }
    }
    // shift down from bottom to pos
    for (i = *count - 1; i > pos; i--) {
        scores[i] = scores[i - 1];
    }
    strncpy(scores[pos].name, name, MAX_NAME - 1);
    scores[pos].name[MAX_NAME - 1] = '\0';
    scores[pos].score = score;
}

void showScores() {
    Entry scores[MAX_SCORES];
    int count, i;
    loadScores(scores, &count);
    printf("\n=== Leaderboard ===\n");
    if (count == 0) {
        printf("No scores yet.\n");
    } else {
        for (i = 0; i < count; i++) {
            printf("%d) %s - %d\n", i + 1, scores[i].name, scores[i].score);
        }
    }
    printf("===================\n");
}

int playGame() {
    int enemies[HEIGHT];
    int playerX = WIDTH / 2;
    int y;
    int score = 0;
    int gameOver = 0;

    for (y = 0; y < HEIGHT; y++) enemies[y] = -1;

    while (!gameOver) {
        // spawn + move
        if (rand() % 3 == 0) {
            enemies[0] = rand() % WIDTH;
        } else {
            enemies[0] = -1;
        }
        for (y = HEIGHT - 1; y > 0; y--) {
            enemies[y] = enemies[y - 1];// down of enemy
        }
        enemies[0] = -1;

        // collision
        if (enemies[HEIGHT - 1] == playerX) {// game over
            gameOver = 1;
        } else {
            score++;
        }

        // input
        if (_kbhit()) { // for enter arrow without pressing enter
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                ch = _getch();
                if (ch == 75 && playerX > 0) playerX--;
                else if (ch == 77 && playerX < WIDTH - 1) playerX++;
            } else if (ch == 'q' || ch == 'Q') {
                gameOver = 1;
            }
        }

        draw(playerX, enemies);
        printf("Score: %d\n", score);
        printf("Press Q to quit this run.\n");

        Sleep(200);
    }

    system("cls");
    printf("Game Over! Your score: %d\n", score);
    return score;
}

int main(void) {
    char again = 'Y';
    char name[MAX_NAME];
    Entry scores[MAX_SCORES];
    int count;
    int finalScore;

    srand((unsigned)time(NULL));

    while (again == 'Y' || again == 'y') {
        finalScore = playGame();

        // leaderboard update
        printf("Enter your name (no spaces, max %d chars): ", MAX_NAME - 1);
        scanf("%19s", name);

        loadScores(scores, &count);
        insertScore(scores, &count, name, finalScore);
        saveScores(scores, count);

        showScores();

        printf("\nPlay again? (Y/N): ");
        fflush(stdin);
        again = _getch();
        printf("%c\n", again);
    }

    printf("Thanks for playing!\n");
    return 0;
}
