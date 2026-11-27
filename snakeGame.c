#include <stdio.h>
#include <stdlib.h>

struct snakeNode {
    int x; 
    int y;
    char graphic; //whatever character to draw to screen
    char direction; // n (North), s (South), e (East), w (West)
    struct snakeNode *next;
};


struct snake {
    struct snakeNode *head;
    struct snakeNode *tail;
    int length;
};

void printSnake(struct snake pSnake){
    printf("\n----------------Printing Snake----------------\n");
    struct snakeNode *node = pSnake.head;
    while(node != NULL){
        printf("X: %d, Y: %d, Graphic: %c, Direction: %c\n",node->x, node->y, node->graphic, node->direction);
        node = node->next;
    }
   
    return;
}



void enqueueNode(struct snake *pSnake){
    int x = pSnake->head->x;
    int y = pSnake->head->y;
    char move = pSnake->head->direction;
    if (move == 'n'){
        y--;
    }
    if (move == 's'){
        y++;
    }
    if (move == 'e'){
        x++;
    }
    if (move == 'w'){
        x--;
    }
    struct snakeNode *newNode = malloc(sizeof(struct snakeNode));
    
    newNode->x=x;
    newNode->y=y;
    newNode->graphic = 'S';
    newNode->direction = move;
    newNode->next = NULL;

    newNode->next = pSnake->head;
    pSnake->head = newNode;
}

void dequeueNode(struct snake *pSnake){
    struct snakeNode *node = pSnake->head;
    while(node->next->next != NULL){
        node = node->next;    
    }
    free(node->next);
    node->next = NULL;
}

void moveSnake(struct snake *pSnake){
    enqueueNode(pSnake);
    dequeueNode(pSnake);
}

void addBody(struct snake *pSnake){
    enqueueNode(pSnake);
    }

int main (int argc, char *argv[]){

    struct snakeNode *newHead = malloc(sizeof(struct snakeNode));

    if (newHead == NULL) {
        perror("malloc failed");
        return 1;
    }

    newHead->x = 5;
    newHead->y = 5;
    newHead->graphic = 'S';
    newHead->direction = 'n';
    newHead->next = NULL;

    struct snake newSnake = {
        .head = newHead,
        .tail = newHead,
        .length = 1,
    };
    printSnake(newSnake);
    addNode(*newSnake);
    printSnake(newSnake);
    moveSnake(*newSnake);
    printSnake(newSnake);
    moveSnake(*newSnake);
    printSnake(newSnake);
    addNode(*newSnake);
    printSnake(newSnake);

    
}
