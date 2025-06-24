#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <locale.h>  
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 20

typedef int Shapes[4][4];

void pause_game(int index) {
    while (1) {
        if (index == 1) mvprintw(10, 25, "press f to start");
        else mvprintw(10, 24, "press f to continue");
        refresh();
        napms(500);
        mvprintw(10, 24, "                   ");
        refresh();
        if (getch() == 'f') break;
        napms(500);
    }
}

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
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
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


int take_offset(int matrix[4][4]) {
    int offset = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (matrix[i][j]) {
                offset = i;
                break;
            }
        }
    } 
    return offset;
}

void print_tetremino(int tetremino[4][4], int X, int Y) {
    int offset = take_offset(tetremino);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                if (Y + i - offset == 0){
                    offset--;
                }
                mvprintw(Y + i - offset, X + j, "#");
            }
        }
    }
}

void clean_tetremino(int tetremino[4][4], int X, int Y) {
    int offset = take_offset(tetremino);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                if (Y + i - offset == 0){
                    offset--;
                }
                mvprintw(Y + i - offset, X + j, " ");
            }
        }
    }
}

int take_random_shape(Shapes shape, int index) { // убрать индекс
    Shapes tmp[7];
    take_shapes(tmp);

    //int rand_num = rand() % 7;
    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 4; j++){
            shape[i][j] = tmp[index][i][j];
        }
    }
    return index;
}

void move_right(int field[HEIGHT][WIDTH], Shapes tetremino, int *X, int Y) {
    int flag = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                int field_y = Y + i - take_offset(tetremino);
                int field_x = *X + j - 11;
                if (field_x >= WIDTH - 1 || field[field_y][field_x + 1]) {
                    flag = 0;
                }
            }
        }
    }
    if (flag == 1){
        (*X)++;
        clean_tetremino(tetremino, *X - 1, Y);
        print_tetremino(tetremino, *X, Y);
        refresh();
    }
}

void move_left(int field[HEIGHT][WIDTH], Shapes tetremino, int *X, int Y) {
    int flag = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                int field_y = Y + i - take_offset(tetremino);
                int field_x = *X + j - 11;
                if (field_x <= 0 || field[field_y][field_x - 1]) {
                    flag = 0;
                }
            }
        }
    }
    if (flag == 1){
        (*X)--;
        clean_tetremino(tetremino, *X + 1, Y);
        print_tetremino(tetremino, *X, Y);
        refresh();
    }
}

int can_move_down(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    int flag = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetremino[i][j]) {
                int field_y = Y + i - take_offset(tetremino) - 1;
                int field_x = X + j - 11;
                 mvprintw(5, 50, "%d", field_y);

                if (Y > HEIGHT || (field_y >= 0 && field[field_y][field_x])) {
                    flag = 0;
                }
            }
        }
    }
    return flag;
}

void lock_shape(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int field_y = Y + i - take_offset(tetremino) - 1;
            int field_x = X + j - 11;
                mvprintw(7, 50, "%d", field_y);

            if (tetremino[i][j] && field_y >= 0 && field_y < 20 && field_x >= 0 && field_x < 10) {
                field[field_y][field_x] = tetremino[i][j];
            }
        }
        
    }
}

void copy_shape(int tmp[4][4], Shapes shape){
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tmp[j][i] = shape[j][i];
        }
    }
}

void turn_right(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    int tmp[4][4];
    int flag = 1;
    copy_shape(tmp, tetremino);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tmp[j][3 - i] = tetremino[i][j];
        }
    }

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tmp[i][j]) {
                int field_y = Y + i - take_offset(tetremino) - 1;
                int field_x = X + j - 11;
                if (field_x > WIDTH || field_x < 0 || field_y > HEIGHT || field_y < 0 || field[field_y][field_x]) flag = 0;
            }
        }
    }
    if (flag == 1){
        clean_tetremino(tetremino, X, Y);
        copy_shape(tetremino, tmp);
        print_tetremino(tetremino, X, Y);
        refresh();
    }
}

void turn_left(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int Y) {
    int tmp[4][4];
    int flag = 1;
    copy_shape(tmp, tetremino);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tmp[3 - j][i] = tetremino[i][j];
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tmp[i][j]) {
                int field_y = Y + i - take_offset(tetremino) - 1;
                int field_x = X + j - 11;
                if (field_x > WIDTH || field_x < 0 || field_y > HEIGHT || field_y < 0 || field[field_y][field_x]) flag = 0;
            }
        }
    }
    if (flag == 1){
        clean_tetremino(tetremino, X, Y);
        copy_shape(tetremino, tmp);
        print_tetremino(tetremino, X, Y);
        refresh();
    }
}

void hard_drop(int field[HEIGHT][WIDTH], Shapes tetremino, int X, int *Y) {
    clean_tetremino(tetremino, X, *Y);
    while (can_move_down(field, tetremino, X, *Y)){
        (*Y)++;
    }
    print_tetremino(tetremino, X, *Y);
    refresh();
    
}

void fill_field(int field[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = 0;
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

void falling_lines(int field[HEIGHT][WIDTH], int line) {
    for (int i = line; i > 0; i--) {
        for (int x = 0; x < WIDTH; x++) {
            if (field[i - 1][x]){
                field[i][x] = field[i - 1][x];
                field[i - 1][x] = 0;
                mvprintw(i + 1, x + 11, "#");
                mvprintw(i, x + 11, " ");
                refresh();
            }
        }
    }
}

int destroy_lines(int field[HEIGHT][WIDTH]) {
    int lines = 0;
    for (int i = HEIGHT - 1; i >= 0; i--) {
        for (int j = 0; j < WIDTH; j++) {
            if (!field[i][j]) break;
            else if (j == WIDTH - 1) {
                lines++;
                for (int x = 0; x < WIDTH / 2; x++) {
                    field[i][x] = 0;
                    field[i][x + WIDTH / 2] = 0;
                    napms(300);
                    mvprintw(i + 1, x + WIDTH / 2 + 11, " ");
                    mvprintw(i + 1, WIDTH / 2 - x + 10, " ");
                    refresh();
                }
                falling_lines(field, i);
            }
        }
    }
    return lines;
}

void game() {
    pause_game(1);
    int index = 0;
    Shapes tetremino;

    int field[HEIGHT][WIDTH];
    fill_field(field);

    take_random_shape(tetremino, index); // переделать рандом
    index++;
    int X = 14;
    int Y = 1;
    while (1) {
        print_field(field);
        if (Y != 1) clean_tetremino(tetremino, X, Y - 1);
        print_tetremino(tetremino, X, Y);
        refresh();
        int game_key = getch();
        if (game_key != ERR){
            if (game_key == 'x') break;
            if (game_key == 'p') pause_game(0);
            if (index == 7) index = 0;
            if (game_key == 'q') turn_left(field, tetremino, X, Y);
            if (game_key == 'e') turn_right(field, tetremino, X, Y);
            if (game_key == KEY_LEFT) move_left(field, tetremino, &X, Y);
            if (game_key == KEY_RIGHT) move_right(field, tetremino, &X, Y);
            if (game_key == KEY_DOWN) Y++; //hard_drop(field, tetremino, X, &Y);
        }
        
        if (!can_move_down(field, tetremino, X, Y)) {
            lock_shape(field, tetremino, X, Y - 1);
            Y = 1;
            X = 14;
            take_random_shape(tetremino, index);
            index++;
        }
        destroy_lines(field);
        napms(1);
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

