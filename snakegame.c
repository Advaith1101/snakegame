#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77

// Global Variables
int snakeLength, life, foodEaten, score;
char directionKey;
COORD head, food;
COORD body[500];
int bodyParts;

// Function Declarations
void initializeGame();
void drawGameArea();
void updateSnakePosition();
void generateFood();
void drawScore();
void displayMessage(char *message);
void endGame();
void delay(int milliseconds);
void moveSnake(char direction);
void handleUserInput();
void checkCollisions();
void printGameInstructions();
void saveScoreToFile();
void displayPreviousScores();

// Main function
int main() {
    printGameInstructions();
    initializeGame();
    while (life > 0) {
        drawGameArea();
        handleUserInput();
        updateSnakePosition();
        checkCollisions();
        delay(100 - (snakeLength * 2));  // Increase speed with length
    }
    endGame();
    return 0;
}

// Function Definitions
void initializeGame() {
    system("cls");
    snakeLength = 5;
    life = 3;
    score = 0;
    head.X = 25;
    head.Y = 10;
    directionKey = RIGHT;
    generateFood();
}

void drawGameArea() {
    system("cls");

    // Draw borders
    for (int i = 0; i < 70; i++) {
        COORD pos = {i, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        printf("#");
        pos.Y = 20;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        printf("#");
    }
    for (int i = 0; i < 20; i++) {
        COORD pos = {0, i};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        printf("#");
        pos.X = 69;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        printf("#");
    }

    // Draw food
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), food);
    printf("F");

    // Draw snake
    for (int i = 0; i < snakeLength; i++) {
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), body[i]);
        printf(i == 0 ? "O" : "o");
    }

    drawScore();
}

void updateSnakePosition() {
    for (int i = snakeLength - 1; i > 0; i--) {
        body[i] = body[i - 1];
    }
    body[0] = head;

    switch (directionKey) {
        case UP:    head.Y--; break;
        case DOWN:  head.Y++; break;
        case LEFT:  head.X--; break;
        case RIGHT: head.X++; break;
    }
}

void generateFood() {
    srand(time(0));
    food.X = 1 + rand() % 68;
    food.Y = 1 + rand() % 18;
}

void drawScore() {
    COORD pos = {72, 1};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    printf("Score: %d", score);

    pos.Y = 2;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    printf("Lives: %d", life);
}

void displayMessage(char *message) {
    system("cls");
    COORD pos = {25, 10};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    printf("%s", message);
    getch();
}

void endGame() {
    displayMessage("Game Over! Thanks for playing.");
    saveScoreToFile();
    exit(0);
}

void delay(int milliseconds) {
    clock_t start = clock();
    while (clock() < start + milliseconds);
}

void handleUserInput() {
    if (kbhit()) {
        char newDirection = getch();
        if (newDirection == 27) endGame();
        if ((newDirection == UP && directionKey != DOWN) ||
            (newDirection == DOWN && directionKey != UP) ||
            (newDirection == LEFT && directionKey != RIGHT) ||
            (newDirection == RIGHT && directionKey != LEFT)) {
            directionKey = newDirection;
        }
    }
}

void checkCollisions() {
    // Check collision with food
    if (head.X == food.X && head.Y == food.Y) {
        score++;
        snakeLength++;
        generateFood();
    }

    // Check collision with wall or itself
    if (head.X <= 0 || head.X >= 69 || head.Y <= 0 || head.Y >= 20) {
        life--;
        if (life > 0) {
            displayMessage("You lost a life! Press any key to continue.");
            initializeGame();
        } else {
            endGame();
        }
    }

    for (int i = 1; i < snakeLength; i++) {
        if (body[i].X == head.X && body[i].Y == head.Y) {
            life--;
            if (life > 0) {
                displayMessage("You lost a life! Press any key to continue.");
                initializeGame();
            } else {
                endGame();
            }
        }
    }
}

void printGameInstructions() {
    system("cls");
    printf("Welcome to the Snake Game!\n\n");
    printf("Instructions:\n");
    printf("1. Use arrow keys to move the snake.\n");
    printf("2. Eat the food (F) to grow in size and increase your score.\n");
    printf("3. Avoid hitting the walls and your own body.\n");
    printf("4. You have three lives. Lose all lives and it's game over.\n\n");
    printf("Press any key to start...");
    getch();
}

void saveScoreToFile() {
    FILE *file = fopen("high_scores.txt", "a");
    if (file) {
        fprintf(file, "Score: %d\n", score);
        fclose(file);
    }
}

void displayPreviousScores() {
    char ch;
    FILE *file = fopen("high_scores.txt", "r");
    if (file) {
        while ((ch = fgetc(file)) != EOF) {
            putchar(ch);
        }
        fclose(file);
    }
}
