#include "inc/tetris_frontend.h"
#include "inc/tetris_backend.h"


void pause_game(int status) {
    int key = getch();
    while (key != 'f'){
      if (status == 1) mvprintw(10, 50, "press f to start");
      else mvprintw(10, 50, "press f to continue");
      napms(500);
      mvprintw(2, 49, "                   ");
      refresh();
    }
    mvprintw(2, 49, "                   ");
    refresh();
    key = getch();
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

void draw_stats_box(GameInfo_t game, int elapsed_seconds) {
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

  mvprintw(top + 1, left + 2, "SCORE: %d", game.score);
  mvprintw(top + 2, left + 2, "TIME: %02d:%02d", minutes, seconds);
  mvprintw(top + 3, left + 2, "LEVEL: %d", game.level);
}

void print_tetromino(Tetromino shape, int X, int Y) {
  int offset = take_offset(shape.matrix);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        if (Y + i - offset == 0) {
          offset--;
        }
        mvprintw(Y + i - offset, X + j, "#");
      }
    }
  }
}

void clean_tetromino(Tetromino shape, int X, int Y) {
  int offset = take_offset(shape.matrix);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        if (Y + i - offset == 0) {
          offset--;
        }
        mvprintw(Y + i - offset, X + j, " ");
      }
    }
  }
}

void print_next_generation(Tetromino shape) {
  Tetromino next_shape = get_next_Tetromino(shape);
  clean_tetromino(shape, WIDTH + 17, 4);
  print_tetromino(next_shape, WIDTH + 17, 4);
}

void move_right(Game game, int *X, int Y) {
  if (can_move_right(game, X, Y)) {
    clean_tetromino(*game.shape, *X, Y);
    (*X)++;
    print_tetromino(*game.shape, *X, Y);
    refresh();
  }
}

void move_left(Game game, int *X, int Y) {
  if (can_move_left(game, X, Y)) {
    clean_tetromino(*game.shape, *X, Y);
    (*X)--;
    print_tetromino(*game.shape, *X, Y);
    refresh();
  }
}

void turn_right(Game game, int *X, int *Y) {
  int tmp[4][4] = {0};
  // Матрица поворота
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (game.shape->matrix[i][j]) {
        int ni = game.shape->x + (j - game.shape->y);
        int nj = game.shape->y - (i - game.shape->x);
        if (ni >= 0 && ni < 4 && nj >= 0 && nj < 4) {
          tmp[ni][nj] = 1;
        }
      }
    }
  }
  clean_tetromino(*game.shape, *X, *Y);

  if (can_turn(game, &game.shape->center_x, &game.shape->center_y)) {

    // Особый случай для палки
    if (game.shape->index == 0) { // FIX THIS SHIT
      if (game.shape->center_x == 1 && game.shape->center_y == 1) {
        game.shape->center_x = 2; game.shape->center_y = 1;
      } else if (game.shape->center_x == 2 && game.shape->center_y == 1) {
        game.shape->center_x = 2; game.shape->center_y = 2;
      } else if (game.shape->center_x == 2 && game.shape->center_y == 2) {
        game.shape->center_x = 1; game.shape->center_y = 2;
      } else if (game.shape->center_x == 1 && game.shape->center_y == 2) {
        game.shape->center_x = 1; game.shape->center_y = 1;
      }
    }

    copy_shape(game.shape, tmp);
    print_tetromino(*game.shape, *X, *Y);
  } else print_tetromino(*game.shape, *X, *Y);
  refresh();
}

// void turn_left(GameInfo_t game, Tetromino *shape, int *X, int *Y) {
//   int tmp[4][4] = {0};
//   int tmp_x = shape->x;
//   int tmp_y = shape->y;

//   // Особая логика поворота палки против часовой
//   if (shape->index == 0) {
//     if (shape->x == 1 && shape->y == 1) {
//       shape->x = 1; shape->y = 2;
//     } else if (shape->x == 1 && shape->y == 2) {
//       shape->x = 2; shape->y = 2;
//     } else if (shape->x == 2 && shape->y == 2) {
//       shape->x = 2; shape->y = 1;
//     } else if (shape->x == 2 && shape->y == 1) {
//       shape->x = 1; shape->y = 1;
//     }
//   }

//   // Матрица поворота против часовой стрелки
//   for (int i = 0; i < 4; i++) {
//     for (int j = 0; j < 4; j++) {
//       if (shape->matrix[i][j]) {
//         int ni = shape->x - (j - shape->y);
//         int nj = shape->y + (i - shape->x);
//         if (ni >= 0 && ni < 4 && nj >= 0 && nj < 4) {
//           tmp[ni][nj] = 1;
//         }
//       }
//     }
//   }

// clean_tetromino(*shape, *X, *Y);
//   if (can_turn(game, tmp, X, Y)) {
//     copy_shape(shape, tmp);
//     print_tetromino(*shape, *X, *Y);
//   } else if (shape->index == 0) {
//     print_tetromino(*shape, *X, *Y);
//     // Откат позиции палки при невозможности поворота
//     shape->x = tmp_x;
//     shape->y = tmp_y;
//   }
//     refresh();

// }

void print_field_again(Game game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (game.field[i][j]) mvprintw(i + FIELD_Y_OFFSET, j + FIELD_X_OFFSET, "#");
      else mvprintw(i + FIELD_Y_OFFSET, j + FIELD_X_OFFSET, " ");
    }
  }
}

void print_destroied_lines(Game game) {
  int full = 1;
  for (int i = HEIGHT - 1; i >= 0; i--) {
    for (int j = 0; j < WIDTH; j++) {
      if (!game.field[i][j]) full = 0;
      else if (j == WIDTH - 1 && full == 1) {
        for (int x = 0; x < WIDTH / 2; x++) {
          mvprintw(i + 1, x + WIDTH / 2 + 11, " ");
          mvprintw(i + 1, WIDTH / 2 - x + 10, " ");
          refresh();
          napms(300);
        }
      }
    }
  }
}

void print_field(GameInfo_t game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      mvprintw(i + 1, j + 45, "%d", game.field[i][j]);
    }
  }
  refresh();
}
