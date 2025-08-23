#ifndef DEFINES_H
#define DEFINES_H

#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define WIN_INIT(ms)       \
  {                        \
    (void)rand();          \
    srand(time(NULL));     \
    setlocale(LC_ALL, ""); \
    initscr();             \
    noecho();              \
    nodelay(stdscr, TRUE); \
    curs_set(0);           \
    keypad(stdscr, TRUE);  \
    timeout(ms);           \
  }
// srand(time(NULL)) - Значения для rand
// setlocale(LC_ALL, "") - Чтобы символы Unicode отображались корректно
// initscr() - Инициализация ncurses
// rand() - Первое значение для rand
// keypad(stdscr, TRUE) - Поддержка f клавиш и стрелок
// noecho() - Ввод с клавиатуры не отображается на экране
// curs_set(0) - Скрываем курсор
// nodelay(stdscr, TRUE) - Чтобы getch() не останавливал выполнение программы

#define WIDTH 10
#define HEIGHT 20

#define EXIT 0
#define PLAY 1
#define PAUSE 2
#define MAX_LEVEL 10

#define initial_X 14
#define initial_Y 1
#define FIELD_X_OFFSET 11  // поле начинается с X = 11 (0 индекс = 11 на экране)
#define FIELD_Y_OFFSET 1   // поле начинается с Y = 1  (0 индекс = 1 на экране)

#endif