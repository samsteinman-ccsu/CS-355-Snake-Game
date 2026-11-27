

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <curses.h>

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
void printSnake(struct snake pSnake);
int detectColision(struct snakeNode *node, int game[30][23]);
struct snakeNode enqueueNode(struct snake *pSnake);
void dequeueNode(struct snake *pSnake, int *x, int *y);
void moveSnake(struct snake *pSnake, int game[30][23], int apples[5][2]);
int generateApple(int x, int y, int game[30][23], int apples[5][2]);


void printSnake(struct snake pSnake) {
    printf("\n----------------Printing Snake----------------\n");

    struct snakeNode *node = pSnake.head;

    while (node != NULL) {
        printf("X: %d, Y: %d, Graphic: %c, Direction: %c\n",
               node->x, node->y, node->graphic, node->direction);

        node = node->next;
    }
}

void printArray(int game[30][23]) {
    printf("\n----------------Printing Gamespace----------------\n");

    for (int y = 0; y < 23; y++) {
        for (int x = 0; x < 30; x++) {
            printf("%d", game[x][y]);
        }
        printf("\n");
    }
}
void printApples(int apples[5][2]){
    printf("\n----------------Printing Gamespace----------------\n");

    for (int i = 0; i < 5; i++) {
        printf("Apple #%d: X->%d, Y->%d\n",i,apples[i][0],apples[i][1]);
    }
}


int detectColision(struct snakeNode *node, int game[30][23]) {
    int item = game[node->x][node->y];
    return item;
}


struct snakeNode enqueueNode(struct snake *pSnake) {
    int x = pSnake->head->x;
    int y = pSnake->head->y;
    char move = pSnake->head->direction;

    if (move == 'n') {
        y--;
    }

    if (move == 's') {
        y++;
    }

    if (move == 'e') {
        x++;
    }

    if (move == 'w') {
        x--;
    }

    struct snakeNode *newNode = malloc(sizeof(struct snakeNode));

    newNode->x = x;
    newNode->y = y;
    newNode->graphic = 'S';
    newNode->direction = move;
    newNode->next = NULL;

    newNode->next = pSnake->head;
    pSnake->head = newNode;

    return *newNode;
}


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


void moveSnake(struct snake *pSnake, int game[30][23], int apples[5][2]) {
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
        // End game: collided with self

    } else if (result == 2) {
        game[newNode.x][newNode.y] = 1;

        int index = generateApple(newNode.x, newNode.y, game, apples);
        game[apples[index][0]][apples[index][1]] = 2;
        // Add new apple (overwrites old apple in apple array)

    } else if (result == -1) {
        // End game: out of bounds
    }
}


int generateApple(int x, int y, int game[30][23], int apples[5][2]) {
    int kill = 0;

    for (int i = 0; i < 5; i++) {
        if (apples[i][0] == x && apples[i][1] == y) {
            kill = i;
        
    }

    int min = 0;
    int max1 = 29;
    int max2 = 22;

    for (int i = 0; i < 100; i++) {

        int newX = (rand() % (max1 - min + 1)) + min;
        int newY = (rand() % (max2 - min + 1)) + min;

        if (game[newX][newY] != 0) {
            continue;
        }

        apples[kill][0] = (rand() % (max1 - min + 1)) + min;
        apples[kill][1] = (rand() % (max2 - min + 1)) + min;

        return kill;
    }
    return (-1);
}
}


int main(int argc, char *argv[]) {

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
    newHead->graphic = 'S';
    newHead->direction = 'e';
    newHead->next = newMid;

    newMid->x = 6;
    newMid->y = 5;
    newMid->graphic = 'S';
    newMid->direction = 'e';
    newMid->next = newTail;

    newTail->x = 5;
    newTail->y = 5;
    newTail->graphic = 'S';
    newTail->direction = 'e';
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

    // Sets seed generator
    

    //initscr();

    while (true) {

        sleep(1);

        moveSnake(sPointer, gameSpace, apples);
        printApples(apples);
        printArray(gameSpace);
    }

    //endwin();

    return 0;
}
