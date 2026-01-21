#include<stdio.h>
#include<stdlib.h>
#include <conio.h>
#include<stdbool.h>
#include <windows.h>
#include<stdlib.h>

#define ROWS 11
#define COLS 7
#define TIMES 20
enum State {
    EMPTY = 0,
    WALL = 1,
    PLAYER = 2,
    UP = 3,
    DOWN = 4,
    COIN = 5,
    OBSTACLE_D = 6,
    OBSTACLE_U = 7,
    OBSTACLE_X = 8,
    INVINCIBLE = 9
};
int time = 0;
int map[ROWS][COLS];
int position = 3;
int score = 0;
enum State playerState = PLAYER;
bool quitGame = false;
int gameSpeed = 200;

void initMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = 0;
        }
    }
    for (int j = 0; j < COLS; j += 2) {
        for (int i = 0; i < ROWS; i++) {
            map[i][j] = WALL;
        }
    }
    map[ROWS - 1][position] = PLAYER;
}//初始化我的地图

void printMap() {
    system("cls");
    if (time > TIMES) {
        playerState = PLAYER;
        time = 0;
        map[10][position] = PLAYER;
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            switch (map[i][j]) {
                case WALL:
                    printf("|");
                    break;
                case PLAYER:
                    printf("o");
                    break;
                case UP:
                    printf("u");
                    break;
                case DOWN:
                    printf("d");
                    break;
                case COIN:
                    printf("$");
                    break;
                case OBSTACLE_D:
                    printf("D");
                    break;
                case OBSTACLE_U:
                    printf("U");
                    break;
                case OBSTACLE_X:
                    printf("X");
                    break;
                case INVINCIBLE:
                    printf("*");
                    break;
                default:
                    printf(" ");
                    break;
            }
        }
        if (i == 0) printf(" score:%d", score);
        if (i == ROWS - 1 && playerState != INVINCIBLE)
            printf(" states:%s", playerState == UP ? "up" : playerState == DOWN ? "down" : "standing");
        if (playerState == INVINCIBLE && i == ROWS - 1)printf("states:invincible");
        printf("\n");
    }
}//打印地图

void positionChange(char key) {
    map[ROWS - 1][position] = EMPTY;
    switch (key) {
        case 'a':
            position -= 2;
            if (playerState == INVINCIBLE) {
                break;
            }
            playerState = PLAYER;
            break;
        case 'd':
            position += 2;
            if (playerState == INVINCIBLE) {
                break;
            }
            playerState = PLAYER;
            break;
        case 'w':
            if (playerState == INVINCIBLE) {
                break;
            }
            playerState = UP;
            break;
        case 's':
            if (playerState == INVINCIBLE) {
                break;
            }
            playerState = DOWN;
            break;
        default:
            break;
    }
    if (position < 0 || position >= COLS) {
        quitGame = true;
    }
    if (position < 0 && playerState == INVINCIBLE) {
        position += 2;
        quitGame = false;
    } else if (position >= COLS && playerState == INVINCIBLE) {
        position -= 2;
        quitGame = false;
    }

    if (map[ROWS - 1][position] != INVINCIBLE) {
        map[ROWS - 1][position] = playerState;
    } else {
        map[ROWS - 1][position] = INVINCIBLE;
        playerState = INVINCIBLE;
    }
}

void objectMove() {
    for (int i = ROWS - 1; i >= 0; i--) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == COIN || map[i][j] == OBSTACLE_D || map[i][j] == OBSTACLE_U || map[i][j] == OBSTACLE_X ||
                map[i][j] == INVINCIBLE) {
                map[i + 1][j] = map[i][j];
                map[i][j] = EMPTY;
            }
        }
    }
}

int isColliding(int num) {
    switch (map[ROWS - 1][position]) {
        case COIN:
            score += 5;
            break;
        case OBSTACLE_D:
            if (num != DOWN && playerState != INVINCIBLE) {
                quitGame = true;
            }
            break;
        case OBSTACLE_U:
            if (num != UP && playerState != INVINCIBLE) {
                quitGame = true;
            }
            break;
        case OBSTACLE_X:
            if (playerState != INVINCIBLE) {
                quitGame = true;
            }
            break;
        case INVINCIBLE:
            playerState = INVINCIBLE;
            map[10][position] = INVINCIBLE;
            time = 0;
            break;
        default:
            break;
    }
    return num;
}

bool isPass() {
    return !(map[0][1] == map[0][3] && map[0][1] == map[0][5] && map[0][1] == OBSTACLE_X);
}

void createObject() {
    if (rand() % 10 == 0) {
        int num;
        do {
            num = (rand() % 3) * 2 + 1;
        } while (map[0][num] != EMPTY);
        map[0][num] = COIN;
    } else if (rand() % 15 == 0) {
        int num;
        int obstacle;
        do {
            num = (rand() % 3) * 2 + 1;
        } while (map[0][num] != EMPTY);
        do {
            obstacle = rand() % 3 + 6;
        } while (map[0][num] != EMPTY);
        map[0][num] = obstacle;
    } else if (rand() % 50 == 0) {
        int num;
        do {
            num = (rand() % 3) * 2 + 1;
        } while (map[0][num] != EMPTY);
        map[0][num] = INVINCIBLE;
    }
}//生成障碍物和金币和无敌星
void speedChange() {
    if(score==100) gameSpeed -= 10;
    if(score==250) gameSpeed -= 20;
}

void gameUpdate() {
    speedChange();
    createObject();
    bool continueGame = isPass();
    while (!continueGame) {
        createObject();
        continueGame = isPass();
    }
}


void game() {
    int num = map[ROWS - 1][position];
    objectMove();
    gameUpdate();
    map[ROWS - 1][position] = isColliding(num);
   if (gameSpeed > 0) {
        Sleep(gameSpeed);
    }
}
//游戏开始
bool gameStarted = false;

void printStartScreen() {
    printf("Welcome to the Game!\n");
    printf("Press s to start\n");
}

void handleStartInput() {
    char key;
    do {
        key = _getch();
    } while (key != 's');

    gameStarted = true;
}

void start() {
    printStartScreen();
    handleStartInput();
}

//游戏重置
void resetGame() {
    score = 0;
    position = 3;
    playerState = PLAYER;
    quitGame = false;
    gameSpeed = 200;
    initMap();
}

void printGameOver() {
    printf("\nGame Over! Your final score: %d\n", score);
    printf("Do you want to play again? (Yes/No): \n");
    printf("Press y is play again\n");
    printf("Press n is quit game");
}

void handleGameOverInput() {
    char choice;
    do {
        choice = _getch();
    } while (choice != 'y' && choice != 'n');

    if (choice == 'y') {
        resetGame();
        system("cls");
        start();
    } else {
        quitGame = true;
    }
}
//游戏暂停
bool isPaused = false;

void togglePause() {
    isPaused = !isPaused;
}

void printPaused() {
    printf("\nGame Paused\n");
    printf("Press p to resume\n");
}

void handlePauseInput() {
    char key;
    do {
        key = _getch();
        if (key == 'q') {
            quitGame = true;
        }
    } while (key != 'p' && !quitGame);
}

int main() {
    start();
    initMap();
    while (!quitGame) {
        printMap();
        if (!_kbhit() && isPaused && gameStarted) {
            printPaused();
            handlePauseInput();
            continue;
        }

        if (_kbhit()) {
            char key = _getch();
            if (key == 'q') {
                quitGame = true;
            }
            if (key == 'p' && gameStarted) {
                togglePause();
            } else {
                positionChange(key);
            }
        }
        game();
        if (quitGame) {
            printGameOver();
            handleGameOverInput();
        }
        if (playerState == INVINCIBLE) {
            time++;
        }
    }

    return 0;
}
