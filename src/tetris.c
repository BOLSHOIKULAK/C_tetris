#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <locale.h>  
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 20

// typedef struct{
//     int matrix[4][4];
//     int size;
//     int x, y;
// } figure;

// typedef struct {
//     int cells[HEIGHT + 2][WIDTH + 2];
// } Field;

typedef int Shapes[4][4];

void print_rectangle() {
    // Верхняя граница
    mvprintw(0, 10, "\u2554"); // Левый верхний угол
    for (int i = 11; i < WIDTH + 11; i++) {
        move(0, i);
        printw("═"); //═
    }
    mvprintw(0, WIDTH + 11, "\u2557"); // Правый верхний угол

    // Боковые границы
    for (int i = 1; i < HEIGHT + 1; i++) {
        mvprintw(i, 10, "\u2551");
        for (int j = 11; j < WIDTH + 11; j++) { 
            mvprintw(i, j, " ");
        }
        mvprintw(i, WIDTH + 11, "\u2551");
    }

    // Нижняя граница
    move(HEIGHT + 1, 10);
    printw("\u255A"); // Левый нижний угол
    for (int i = 11; i < WIDTH + 11; i++) {
        mvprintw(HEIGHT + 1, i, "═");
    }
    mvprintw(HEIGHT + 1, WIDTH + 11, "\u255D\n"); // Правый нижний угол
}

void print_tetremino(int matrix[4][4], int X, int Y) {
    int tetremino_y = 0;
    int tetremino_x = 0;
    for (int i = 0; i < 4; i++) {
        if (tetremino_x != 0) {
            tetremino_y++;
            tetremino_x = 0;
        }
        for (int j = 0; j < 4; j++) {
            if (matrix[i][j]) {
                mvprintw(Y + tetremino_y, X + j, "#");
                tetremino_x++;
            }
        }
    }
}

void clean_tetremino(int matrix[4][4], int X, int Y) {
    int tetremino_y = 0;
    int tetremino_x = 0;    
    for (int i = 0; i < 4; i++) {
        if (tetremino_x != 0) {
            tetremino_y++;
            tetremino_x = 0;
        }
        for (int j = 0; j < 4; j++) {
            if (matrix[i][j]) {
                mvprintw(Y + tetremino_y, X + j, " ");
                tetremino_x++;
            }
        }
    }
}

void take_shapes(Shapes shape[7]) {
    Shapes tmp[7] = {
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 1, 1, 1}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 1, 0},
        {1, 1, 1, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {1, 1, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 1, 0, 0},
        {1, 1, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 1, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 1, 0, 0},
        {0, 1, 1, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 1, 0, 0},
        {1, 1, 1, 0}
    }
};
    for (int i = 0; i < 7; i++)
        for (int y = 0; y < 4; y++)
            for (int x = 0; x < 4; x++)
                shape[i][y][x] = tmp[i][y][x];
}

void take_random_shape(Shapes shape) {
    Shapes tmp[7];
    take_shapes(tmp);

    //int rand_num = rand() % 7;
    int rand_num = 0;
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            shape[i][j] = tmp[rand_num][i][j];
        }
    }
}

int can_move_down(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    int flag = 1;
    int tetremino_y = 0;
    int tetremino_x = 0;
    for (int i = 0; i < 4; i++) {
        if (tetremino_x != 0){
            tetremino_y++;
            tetremino_x = 0;
        }
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                int field_y = Y + tetremino_y;
                int field_x = X + j - 11;
                if (Y >= HEIGHT || (field_y >= 0 && field[field_y][field_x])) {
                    flag = 0;
                }
                tetremino_x ++;
            }
        }
    }
    return flag;
}

void lock_shape(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    int tetremino_y = 0;
    int tetremino_x = 0;
    for (int i = 0; i < 4; i++) {
        if (tetremino_x != 0){
            tetremino_y++;
            tetremino_x = 0;
        }
        for (int j = 0; j < 4; j++) {
            int field_y = Y + tetremino_y - 1;
            int field_x = X + j - 11;
            if (tetremino[i][j]) {
                if (field_y >= 0 && field_y < 20 && field_x >= 0 && field_x < 10) {
                    field[field_y][field_x] = tetremino[i][j];
                }
                tetremino_x++;
            }
        }
        
    }
}

void print_field(int field[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvprintw(i + 1, j + 35, "%d", field[i][j]);
        }
    }
    refresh();
}


void game() {
    int start = 1;

    while (start) {
        mvprintw(10, 25, "press f to start");
        refresh();
        if (getch() == 'f') start = 0;
        usleep(300000);
        mvprintw(10, 25, "                ");
        refresh();
        usleep(300000);

    }
    Shapes tetremino;
    int field[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = 0;
        }
    }
    take_random_shape(tetremino);
    int X = 15;
    int Y = 1;
    while (1) {
        print_field(field);
        if (Y == 1) clean_tetremino(tetremino, X, Y);
        else clean_tetremino(tetremino, X, Y - 1);
        print_tetremino(tetremino, X, Y);
        refresh();
        int ch = getch();
        if (ch != ERR){
            if (ch == 'x') break;
            if (ch == KEY_LEFT && X > 11) {
                X -= 1;
                clean_tetremino(tetremino, X + 1, Y);
                print_tetremino(tetremino, X, Y);
                refresh();
            }
            if (ch == KEY_RIGHT && X < WIDTH + 8) {
                X += 1;
                clean_tetremino(tetremino, X - 1, Y);
                print_tetremino(tetremino, X, Y);
                refresh();
            }
        }
        if (can_move_down(field, tetremino, X, Y)) {
            Y++;
        } else {
            lock_shape(field, tetremino, X, Y);
            X = 15;
            Y = 1;
            take_random_shape(tetremino);
        }
        usleep(300000);
    }


}

int main(void) {
    srand(time(NULL)); // Значения для rand
    setlocale(LC_ALL, ""); // Чтобы символы Unicode отображались корректно
    initscr(); // Инициализация ncurses
    // raw(); // Отключает ctr+z а так что символы считывает без задержки

    cbreak(); 
    rand(); // Просто первое рандомное значение, чтобы оно не было всегда одинаковым
    keypad(stdscr, TRUE); // Поддержка f клавиш и стрелок
    noecho(); // Ввод с клавиатуры не отображается на экране
    curs_set(FALSE); // Скрываем курсор
    nodelay(stdscr, TRUE); // Чтобы getch() не останавливал выполнение программы

    print_rectangle();
    mvprintw(1, 25 ,"SCORE:");
    refresh();
    game();
    getch();
    endwin(); 
}

