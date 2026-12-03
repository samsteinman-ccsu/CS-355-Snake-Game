#include <stdio.h>
#include <curses.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int snake_game();
int option_menu();
int push_best();
int get_best();
int get_options();
int get_columns();
int get_rows();
int delay = 250000;


int main(int argc, char* argv[]) {
    int best_score = get_best();
    int selection;
    if (get_rows() < 20 || get_columns() < 10) {
        printf("Please enlarge terminal\n");
        return 1;
    }
    initscr();
    mvaddstr((get_rows()/2)-5, (get_columns()/2)-10, "SNAKE GAME (Q TO QUIT)");
    mvprintw((get_rows()/2)-4, (get_columns()/2)-8, "PERSONAL BEST: %d", best_score);
    mvaddstr((get_rows()/2)-1, (get_columns()/2)-7, "(1) START GAME");
    mvaddstr((get_rows()/2), (get_columns()/2)-7, "(2) OPTIONS");
    mvaddstr((get_rows()/2)+1, (get_columns()/2)-7, "(3) QUIT");
    mvaddstr((get_rows()/2)+4, (get_columns()/2)-9, "SELECT OPTION: ");
    scanw("%d", &selection);
    endwin();

    switch(selection) {
        case 1:
            snake_game();
            break;
        case 2:
            option_menu();
            break;
        case 3:
            return 1;
            break;
        default:
            printf("Invalid option!\n");
            return 1;
    }
    return 0;
}

void draw_border() {
    for (int i=0; i<24; i++) {
        mvaddstr((get_rows()/2)+10, ((get_columns()/2)-12)+i, "#");
        mvprintw((get_rows()/2)-10, ((get_columns()/2)-12)+i, "#");
    }
    for (int i=0; i<20; i++) {
        mvaddstr(((get_rows()/2)-10)+i, ((get_columns()/2)-12), "#");
        mvaddstr(((get_rows()/2)-10)+i, ((get_columns()/2)+12), "#");
    }
    return;
}

int snake_game() {
    clear();
    int alive = 1;
    char direction;
    char next_dir;
    draw_border();
    refresh();
    while (alive) {
        draw_snake(3);
        refresh();
        usleep(delay);

        char key = getch();
        switch (key) {
            case 'q':
            alive = 0;
            break;
            case 'w':
            if (direction != 's') {
                next_dir = 'w';
            } break;
            case 'a':
            if (direction != 'd') {
                next_dir = 'a';
            } break;
            case 's':
            if (direction != 'w') {
                next_dir = 's';
            } break;
            case 'd':
            if (direction != 'a') {
                next_dir = 'd';
            } break;
        }
        char dir = next_dir;

    }
    endwin();
    return 0;
}

int option_menu() {
    printf("Option menu opened");
    return 0;
}

int get_best() {
    char buffer[32];
    int score;
    int fd_score = open("best_score.txt", O_RDONLY);
    if (fd_score == -1) {
        fd_score = open("best_score.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
        close(fd_score);
        return 0;
    }
    while (read(fd_score, buffer, sizeof(buffer)) > 0) {
        score = atoi(buffer);
    }
    close(fd_score);
    return score;
}

int push_best(int score) {
    if (score > get_best()) {
        int fd_score = open("best_score.txt", O_WRONLY);
        char ascii_score[32];
        int len = snprintf(ascii_score, sizeof(ascii_score), "%d", score);
        write(fd_score, ascii_score, len);
        return 0;
    }
    return 1;
}

int get_columns() {
    struct winsize wbuf;

    if (ioctl (0, TIOCGWINSZ, &wbuf) != -1) {
        return wbuf.ws_col;
    } else {
        printf("Column error!\n");
        return -1;
    }
}

int get_rows() {
    struct winsize wbuf;

    if (ioctl (0, TIOCGWINSZ, &wbuf) != -1) {
        return wbuf.ws_row;
    } else {
        printf("Column error!\n");
        return -1;
    }
}

