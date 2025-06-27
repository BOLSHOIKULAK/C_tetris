#include "inc/tetris_frontend.h"

void pause_game() {
    int status = 0;
    if (status % 2 == 0)
        mvprintw(2, 49, "press f to continue");
    else
        mvprintw(2, 49, "                   ");
    refresh();
    status++;
}

void print_rectangle() {
  // Верхняя граница
  mvprintw(0, 10, "\u2554");  // Левый верхний угол
  for (int i = 11; i < WIDTH + 11; i++) {
    move(0, i);
    printw("═");  // ═
  }
  mvprintw(0, WIDTH + 11, "\u2557");  // Правый верхний угол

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
  printw("\u255A");  // Левый нижний угол
  for (int i = 11; i < WIDTH + 11; i++) {
    mvprintw(HEIGHT + 1, i, "═");
  }
  mvprintw(HEIGHT + 1, WIDTH + 11, "\u255D\n");  // Правый нижний угол
}

void draw_next_box() {
  int top = 1;                // строка (смещение вниз)
  int left = 10 + WIDTH + 5;  // смещение от поля

  int box_width = 8;
  int box_height = 6;

  // Верхняя граница
  mvprintw(top, left, "╔");
  for (int i = 1; i < box_width - 1; i++) {
    mvprintw(top, left + i, "═");
  }
  mvprintw(top, left + box_width - 1, "╗");

  // Боковые границы
  for (int i = 1; i < box_height - 1; i++) {
    mvprintw(top + i, left, "║");
    for (int j = 1; j < box_width - 1; j++) {
      mvprintw(top + i, left + j, " ");
    }
    mvprintw(top + i, left + box_width - 1, "║");
  }

  // Нижняя граница
  mvprintw(top + box_height - 1, left, "╚");
  for (int i = 1; i < box_width - 1; i++) {
    mvprintw(top + box_height - 1, left + i, "═");
  }
  mvprintw(top + box_height - 1, left + box_width - 1, "╝");

  // Заголовок
  mvprintw(top - 1, left, "NEXT:");
}

void draw_stats_box(int score, int elapsed_seconds, int level) {
  int top = 8;                // ниже окна следующей фигуры
  int left = 10 + WIDTH + 5;  // смещение от игрового поля

  int box_width = 14;
  int box_height = 5;

  // Верхняя граница
  mvprintw(top, left, "╔");
  for (int i = 1; i < box_width; i++) {
    mvprintw(top, left + i, "═");
  }
  mvprintw(top, left + box_width, "╗");

  // Боковые границы + внутренняя часть
  for (int i = 1; i < box_height - 1; i++) {
    mvprintw(top + i, left, "║");
    for (int j = 1; j < box_width; j++) {
      mvprintw(top + i, left + j, " ");
    }
    mvprintw(top + i, left + box_width, "║");
  }

  // Нижняя граница
  mvprintw(top + box_height - 1, left, "╚");
  for (int i = 1; i < box_width; i++) {
    mvprintw(top + box_height - 1, left + i, "═");
  }
  mvprintw(top + box_height - 1, left + box_width, "╝");

  // Вывод счёта и времени
  int minutes = elapsed_seconds / 60;
  int seconds = elapsed_seconds % 60;

  mvprintw(top + 1, left + 2, "SCORE: %d", score);
  mvprintw(top + 2, left + 2, "TIME: %02d:%02d", minutes, seconds);
  mvprintw(top + 3, left + 2, "LEVEL: %d", level);
}