#include "../../brick_game/tetris/tetris_backend.h"
#include "tetris_frontend.h"

void pause_game() {
  clear();
  napms(100);
  mvprintw(3, 20, "PAUSE");
  mvprintw(5, 15, "PRESS X TO CONTINUE");
  refresh();
  napms(100);
}

void print_rectangle() {
#ifdef __linux__
  const char *tl = "+", *tr = "+", *bl = "+", *br = "+";
  const char *h = "-", *v = "|";
#else
  const char *tl = "╔", *tr = "╗", *bl = "╚", *br = "╝";
  const char *h = "═", *v = "║";
#endif

  // Верхняя граница
  mvprintw(0, 10, "%s", tl);
  for (int i = 11; i < WIDTH + 11; i++) {
    mvprintw(0, i, "%s", h);
  }
  mvprintw(0, WIDTH + 11, "%s", tr);

  // Боковые границы
  for (int i = 1; i < HEIGHT + 1; i++) {
    mvprintw(i, 10, "%s", v);
    for (int j = 11; j < WIDTH + 11; j++) {
      mvprintw(i, j, " ");
    }
    mvprintw(i, WIDTH + 11, "%s", v);
  }

  // Нижняя граница
  mvprintw(HEIGHT + 1, 10, "%s", bl);
  for (int i = 11; i < WIDTH + 11; i++) {
    mvprintw(HEIGHT + 1, i, "%s", h);
  }
  mvprintw(HEIGHT + 1, WIDTH + 11, "%s", br);
}

void draw_next_box() {
#ifdef __linux__
  const char *tl = "+", *tr = "+", *bl = "+", *br = "+";
  const char *h = "-", *v = "|";
#else
  const char *tl = "╔", *tr = "╗", *bl = "╚", *br = "╝";
  const char *h = "═", *v = "║";
#endif

  int top = 1;
  int left = 10 + WIDTH + 5;

  int box_width = 8;
  int box_height = 6;

  // Верхняя граница
  mvprintw(top, left, "%s", tl);
  for (int i = 1; i < box_width - 1; i++) {
    mvprintw(top, left + i, "%s", h);
  }
  mvprintw(top, left + box_width - 1, "%s", tr);

  // Боковые границы
  for (int i = 1; i < box_height - 1; i++) {
    mvprintw(top + i, left, "%s", v);
    for (int j = 1; j < box_width - 1; j++) {
      mvprintw(top + i, left + j, " ");
    }
    mvprintw(top + i, left + box_width - 1, "%s", v);
  }

  // Нижняя граница
  mvprintw(top + box_height - 1, left, "%s", bl);
  for (int i = 1; i < box_width - 1; i++) {
    mvprintw(top + box_height - 1, left + i, "%s", h);
  }
  mvprintw(top + box_height - 1, left + box_width - 1, "%s", br);

  mvprintw(top - 1, left, "NEXT:");
}

void draw_stats_box(GameInfo_t game, int elapsed_seconds) {
#ifdef __linux__
  const char *tl = "+", *tr = "+", *bl = "+", *br = "+";
  const char *h = "-", *v = "|";
#else
  const char *tl = "╔", *tr = "╗", *bl = "╚", *br = "╝";
  const char *h = "═", *v = "║";
#endif

  int top = 8;
  int left = 10 + WIDTH + 5;

  int box_width = 14;
  int box_height = 5;

  // Верхняя граница
  mvprintw(top, left, "%s", tl);
  for (int i = 1; i < box_width; i++) {
    mvprintw(top, left + i, "%s", h);
  }
  mvprintw(top, left + box_width, "%s", tr);

  // Боковые границы
  for (int i = 1; i < box_height - 1; i++) {
    mvprintw(top + i, left, "%s", v);
    for (int j = 1; j < box_width; j++) {
      mvprintw(top + i, left + j, " ");
    }
    mvprintw(top + i, left + box_width, "%s", v);
  }

  // Нижняя граница
  mvprintw(top + box_height - 1, left, "%s", bl);
  for (int i = 1; i < box_width; i++) {
    mvprintw(top + box_height - 1, left + i, "%s", h);
  }
  mvprintw(top + box_height - 1, left + box_width, "%s", br);

  int minutes = elapsed_seconds / 60;
  int seconds = elapsed_seconds % 60;

  mvprintw(top + 1, left + 2, "SCORE: %d", game.score);
  mvprintw(top + 2, left + 2, "TIME: %02d:%02d", minutes, seconds);
  mvprintw(top + 3, left + 2, "LEVEL: %d", game.level);
}

void print_tetromino(Tetromino shape, int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        mvprintw(Y + i, X + j, "#");
      }
    }
  }
}

void clean_tetromino(Tetromino shape, int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        mvprintw(Y + i, X + j, " ");
      }
    }
  }
}

void print_next_generation(Tetromino shape) {
  Tetromino next_shape = get_next_Tetromino(shape);
  draw_next_box();
  print_tetromino(next_shape, WIDTH + 17, 3);
}

void move_right(Game game, int *X, int Y) {
  if (can_move_right(game, *X, Y)) {
    clean_tetromino(*game.shape, *X, Y);
    (*X)++;
    print_tetromino(*game.shape, *X, Y);
    refresh();
  }
}

void move_left(Game game, int *X, int Y) {
  if (can_move_left(game, *X, Y)) {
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
        int ni = game.shape->center_x + (j - game.shape->center_y);
        int nj = game.shape->center_y - (i - game.shape->center_x);
        if (ni >= 0 && ni < 4 && nj >= 0 && nj < 4) {
          tmp[ni][nj] = 1;
        }
      }
    }
  }

  clean_tetromino(*game.shape, *X, *Y);

  if (can_turn(game, tmp, &game.shape->x, &game.shape->y)) {
    // Особый случай для палки
    if (game.shape->index == 0) {
      if (game.shape->center_x == 1 && game.shape->center_y == 1) {
        game.shape->center_x = 2;
        game.shape->center_y = 1;
      } else if (game.shape->center_x == 2 && game.shape->center_y == 1) {
        game.shape->center_x = 2;
        game.shape->center_y = 2;
      } else if (game.shape->center_x == 2 && game.shape->center_y == 2) {
        game.shape->center_x = 1;
        game.shape->center_y = 2;
      } else if (game.shape->center_x == 1 && game.shape->center_y == 2) {
        game.shape->center_x = 1;
        game.shape->center_y = 1;
      }
    }

    copy_shape(game.shape, tmp);
    print_tetromino(*game.shape, *X, *Y);
  } else
    print_tetromino(*game.shape, *X, *Y);
  refresh();
}

void print_field_again(Game game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (game.field[i][j])
        mvprintw(i + FIELD_Y_OFFSET, j + FIELD_X_OFFSET, "#");
      else
        mvprintw(i + FIELD_Y_OFFSET, j + FIELD_X_OFFSET, " ");
    }
  }
}

void print_destroied_lines(Game game) {
  for (int i = HEIGHT - 1; i >= 0; i--) {
    int full = 1;
    for (int j = 0; j < WIDTH; j++) {
      if (!game.field[i][j]) {
        full = 0;
        continue;
      } else if (j == WIDTH - 1 && full == 1) {
        for (int x = 0; x < WIDTH / 2; x++) {
          mvprintw(i + 1, x + WIDTH / 2 + 11, " ");
          mvprintw(i + 1, WIDTH / 2 - x + 10, " ");
          refresh();
          napms(150);
        }
      }
    }
  }
}