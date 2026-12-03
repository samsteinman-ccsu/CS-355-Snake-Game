#include <stdio.h>
#include <curses.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <curses.h>












//snake structs
struct snakeNode {
    int x;
    int y;
    char graphic;
    char direction;
    struct snakeNode *next;
};

struct snake {
    struct snakeNode *head;
    int length;
};

// Function prototypes

int snake_game();
int option_menu();
int push_best(int score);
int get_best();
int get_options();
int get_columns();
int get_rows();

void printSnake(struct snake pSnake);
int detectColision(struct snakeNode *node, int game[30][23]);
struct snakeNode enqueueNode(struct snake *pSnake);
void dequeueNode(struct snake *pSnake, int *x, int *y);
void moveSnake(struct snake *pSnake, int game[30][23], int apples[5][2], int *alive);
int generateApple(int x, int y, int game[30][23], int apples[5][2]);
void drawGame(struct snake *pSnake, int apples[5][2],int topLeft[2]);


//globals
int delay = 250000;




//Landon - used during dev
// iterates over linked listed and prints details, used to verify functionaility
void printSnake(struct snake pSnake) {
    printf("\n----------------Printing Snake----------------\n");

    struct snakeNode *node = pSnake.head;

    while (node != NULL) {
        printf("X: %d, Y: %d, Graphic: %c, Direction: %c\n",
               node->x, node->y, node->graphic, node->direction);

        node = node->next;
    }
}
//Landon - used during dev
// iterates over game array, verifies snake and apple were working before integrating with sams code
void printArray(int game[30][23]) {
    printf("\n----------------Printing Gamespace----------------\n");

    for (int y = 0; y < 23; y++) {
        for (int x = 0; x < 30; x++) {
            printf("%d", game[x][y]);
        }
        printf("\n");
    }
}
//Landon - used during dev
// iterates over apples array, verifies apple generation
void printApples(int apples[5][2]){
    printf("\n----------------Printing Gamespace----------------\n");

    for (int i = 0; i < 5; i++) {
        printf("Apple #%d: X->%d, Y->%d\n",i,apples[i][0],apples[i][1]);
    }
}

//Landon
// detects if the newNode created collides with something via the game array
int detectColision(struct snakeNode *node, int game[30][23]) {
    int item = game[node->x][node->y];
    return item;
}

//Landon
//add a new node to the snake
struct snakeNode enqueueNode(struct snake *pSnake) {
    int x = pSnake->head->x;
    int y = pSnake->head->y;
    pSnake->head->graphic = 'o';
    char move = pSnake->head->direction;

    if (move == 'w') {
        y--;
    }

    if (move == 's') {
        y++;
    }

    if (move == 'd') {
        x++;
    }

    if (move == 'a') {
        x--;
    }

    struct snakeNode *newNode = malloc(sizeof(struct snakeNode));

    newNode->x = x;
    newNode->y = y;
    newNode->graphic = '$';
    newNode->direction = move;
    newNode->next = NULL;

    newNode->next = pSnake->head;
    pSnake->head = newNode;

    return *newNode;
}

//Landon
//removes a node from the snake
void dequeueNode(struct snake *pSnake, int *x, int *y) {
    struct snakeNode *node = pSnake->head;

    

    while (node->next->next != NULL) {
        node = node->next;
    
    
    }
    *x = node->next->x;
    *y = node->next->y;
    free(node->next);
    node->next = NULL;
}

//Landon
//moves the snake, detections and alters game array
void moveSnake(struct snake *pSnake, int game[30][23], int apples[5][2], int *alive) {
    struct snakeNode newNode = enqueueNode(pSnake);

    int result;

    if (newNode.x < 30 && newNode.x >= 0 &&
        newNode.y < 23 && newNode.y >= 0) {

        result = detectColision(&newNode, game);

    } else {
        result = -1;
    }

    if (result == 0) {
        int toDelX;
        int toDelY;

        dequeueNode(pSnake, &toDelX, &toDelY);

        game[newNode.x][newNode.y] = 1;
        game[toDelX][toDelY] = 0;

    } else if (result == 1) {
        push_best(pSnake->length - 3);
        *alive = 0;

    } else if (result == 2) {
        game[newNode.x][newNode.y] = 1;
        pSnake->length++;
        int index = generateApple(newNode.x, newNode.y, game, apples);
        game[apples[index][0]][apples[index][1]] = 2;
        // Add new apple (overwrites old apple in apple array)

    } else if (result == -1) {
        push_best(pSnake->length - 3);
        *alive = 0;    }
}

//Landon
// generates a new apple and overwrites the eaten apple
int generateApple(int x, int y, int game[30][23], int apples[5][2]) {
    int kill = -1;

    for (int i = 0; i < 5; i++) {
        if (apples[i][0] == x && apples[i][1] == y) {
            kill = i;
            break;
        }
    }

    if (kill == -1) {
        return -1;
    }

    for (int i = 0; i < 100; i++) {
        int newX = rand() % 30;
        int newY = rand() % 23;

        if (game[newX][newY] != 0) {
            continue;
        }

        apples[kill][0] = newX;
        apples[kill][1] = newY;

        return kill;
    }

    return -1;
}

//Sam
// main - initializes screen, menu, and calls the actual game
int main(int argc, char* argv[]) {

    int running = 1;

    while (running) {

        initscr();
        cbreak();
        noecho();
        curs_set(0);
        keypad(stdscr, TRUE);

        // Make sure menu input blocks until a key is pressed
        nodelay(stdscr, FALSE);
        timeout(-1);

        int best_score = get_best();
        int selection;

        clear();

        mvaddstr((get_rows()/2)-5, (get_columns()/2)-10,
                 "SNAKE GAME (Q TO QUIT)");

        mvprintw((get_rows()/2)-4, (get_columns()/2)-8,
                 "PERSONAL BEST: %d", best_score);

        mvaddstr((get_rows()/2)-1, (get_columns()/2)-7,
                 "(1) START GAME");

        mvaddstr((get_rows()/2), (get_columns()/2)-7,
                 "(2) OPTIONS");

        mvaddstr((get_rows()/2)+1, (get_columns()/2)-7,
                 "(3) QUIT");

        mvaddstr((get_rows()/2)+4, (get_columns()/2)-9,
                 "SELECT OPTION: ");

        refresh();

        selection = getch();

        endwin();

        switch(selection) {

            case '1':
                snake_game();
                break;

            case '2':
                option_menu();
                break;

            case '3':
            case 'q':
                running = 0;
                break;

            default:
                break;
        }
    }

    return 0;
}
//Sam
// creates the border and captures the topleft for justifying the snake game
void draw_border(int toReturn[2]) {
    toReturn[0] = (get_columns() / 2) - 12; // X
    toReturn[1] = (get_rows() / 2) - 10;    // Y

    for (int i = 0; i < 32; i++) {
        mvaddch(toReturn[1] + 25, toReturn[0] + i, '#');
        mvaddch(toReturn[1], toReturn[0] + i, '#');
    }

    for (int i = 0; i < 25; i++) {
        mvaddch(toReturn[1] + i, toReturn[0], '#');
        mvaddch(toReturn[1] + i, toReturn[0] + 32, '#');
    }
}
//Landon and Sam
// draws the snake list and apple array to the screen via curses library
void drawGame(struct snake *pSnake, int apples[5][2], int topLeft[2]) {
    struct snakeNode *node = pSnake->head;

    while (node != NULL) {
        mvaddch(topLeft[1] + node->y + 1,
                topLeft[0] + node->x + 1,
                node->graphic);

        node = node->next;
    }

    for (int i = 0; i < 5; i++) {
        mvaddch(topLeft[1] + apples[i][1] + 1,
                topLeft[0] + apples[i][0] + 1,
                '@');
    }

    refresh();
}

//Landon and Sam - combination of our functions
// initiliazes game variables and starts game loop
int snake_game() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    int alive = 1;
    char direction = 'd';
    char next_dir = 'd';

    int topLeft[2];

    clear();
    draw_border(topLeft);
    refresh();

    // set up gameSpace

    struct snakeNode *newHead = malloc(sizeof(struct snakeNode));

    struct snakeNode *newMid = malloc(sizeof(struct snakeNode));

    struct snakeNode *newTail = malloc(sizeof(struct snakeNode));

    if (newHead == NULL) {
        perror("malloc failed");
        return 1;
    }

    /*
        gamespace key
        0 - empty
        1 - snake
        2 - apple
    */

    // Game space: 30 columns x 23 rows
    int gameSpace[30][23] = {0};

    newHead->x = 7;
    newHead->y = 5;
    newHead->graphic = '$';
    newHead->direction = 'd';
    newHead->next = newMid;

    newMid->x = 6;
    newMid->y = 5;
    newMid->graphic = 'o';
    newMid->direction = 'd';
    newMid->next = newTail;

    newTail->x = 5;
    newTail->y = 5;
    newTail->graphic = 'o';
    newTail->direction = 'd';
    newTail->next = NULL;

    struct snake newSnake = {
        .head = newHead,
        .length = 1,
    };

    struct snake *sPointer = &newSnake;

    gameSpace[5][5] = 1;
    gameSpace[6][5] = 1;
    gameSpace[7][5] = 1;

    // Five apples, each with an x and y coordinate
    int apples[5][2] = {0};

    int min = 0;
    int max1 = 29;
    int max2 = 22;
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        apples[i][0] = (rand() % (max1 - min + 1)) + min;
        apples[i][1] = (rand() % (max2 - min + 1)) + min;
        gameSpace[apples[i][0]][apples[i][1]]=2;
    }


    while (alive) {
    char key = getch();

    switch (key) {
        case 'q':
            alive = 0;
            break;

        case 'w':
            if (direction != 's') {
                next_dir = 'w';
            }
            break;

        case 'a':
            if (direction != 'd') {
                next_dir = 'a';
            }
            break;

        case 's':
            if (direction != 'w') {
                next_dir = 's';
            }
            break;

        case 'd':
            if (direction != 'a') {
                next_dir = 'd';
            }
            break;
    }

    if (!alive) {
        break;
    }

    direction = next_dir;
    sPointer->head->direction = direction;

    moveSnake(sPointer, gameSpace, apples, &alive);

    clear();
    draw_border(topLeft);
    drawGame(sPointer, apples, topLeft);

    usleep(delay);
}
    endwin();
    return 0;
}
//Sam
// generates option menu
int option_menu() {
    clear();
    int selection;
    mvaddstr((get_rows()/2)-5, (get_columns()/2)-2, "(1)EASY");
    mvprintw((get_rows()/2)-4, (get_columns()/2)-3, "(2)MEDIUM");
    mvaddstr((get_rows()/2)-3, (get_columns()/2)-2, "(3)HARD");
    mvaddstr((get_rows()/2)-2, (get_columns()/2)-9, "SELECT OPTION: ");
    refresh();
    nodelay(stdscr, FALSE);
    timeout(-1);

    selection = getch();

    switch(selection) {
        case 1:
            delay = 500000000;
            break;
        case 2:
            delay = 250000000;
            break;
        case 3:
            delay = 1250;
            break;
        default:
            printf("Invalid option!\n");
            return 1;
    }
    return 0;
}
//Sam
// reads the best score file 
int get_best() {
    FILE *file = fopen("best_score.txt", "r");

    if (file == NULL) {
        return 0;
    }

    int score = 0;

    if (fscanf(file, "%d", &score) != 1) {
        score = 0;
    }

    fclose(file);

    return score;
}
//Sam
// writes to the best score file
int push_best(int score) {
    int best = get_best();

    if (score <= best) {
        return 1;
    }

    FILE *file = fopen("best_score.txt", "w");

    if (file == NULL) {
        perror("Could not save best score");
        return -1;
    }

    if (fprintf(file, "%d\n", score) < 0) {
        fclose(file);
        return -1;
    }

    fclose(file);

    return 0;
}
//Sam
//gets column size
int get_columns() {
    struct winsize wbuf;

    if (ioctl (0, TIOCGWINSZ, &wbuf) != -1) {
        return wbuf.ws_col;
    } else {
        printf("Column error!\n");
        return -1;
    }
}
//Sam
//gets row size
int get_rows() {
    struct winsize wbuf;

    if (ioctl (0, TIOCGWINSZ, &wbuf) != -1) {
        return wbuf.ws_row;
    } else {
        printf("Column error!\n");
        return -1;
    }
}

