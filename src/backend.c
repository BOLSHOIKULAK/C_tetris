#include "inc/tetris_backend.h"

static const int tmp[7][4][4] = {{{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                      {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

int take_offset(int matrix[4][4]) {
  int offset = -1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (matrix[i][j]) {
        offset = i;
      }
    }
  }
  return offset;
  // Ищет последнюю строку не нулевую строку
  // Нужен чтобы блоки не застрявали в поле и отрисовывались нормально в начале
}

Tetromino get_next_Tetromino(Tetromino shape) {
  Tetromino next_shape;
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      next_shape.matrix[y][x] = tmp[shape.index_next_figure][y][x];
    }
  }
  return next_shape;
}

void take_random_shape(Tetromino *shape) {

  shape->index = shape->index_next_figure;
  shape->index_next_figure = rand() % 7;
  if (shape->index_next_figure == shape->index) {
    shape->index_next_figure = rand() % 7;
  }

  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      shape->matrix[y][x] = tmp[shape->index][y][x];
    }
  }
  shape->x = 1;
  shape->y = 1;
}

int can_move_right(GameInfo_t game, Tetromino shape, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix) - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        if (field_x >= WIDTH - 1 || game.field[field_y][field_x + 1]) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

int can_move_left(GameInfo_t game, Tetromino shape, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix) - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        if (field_x <= 0 || game.field[field_y][field_x - 1]) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

int can_move_down(GameInfo_t game, Tetromino shape, int X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix);
        int field_x = X + j - FIELD_X_OFFSET;
        if (Y >= HEIGHT || (field_y >= 0 && game.field[field_y][field_x])) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

void lock_shape(GameInfo_t *game, Tetromino shape, int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int field_y = Y + i - take_offset(shape.matrix) - FIELD_Y_OFFSET;
      int field_x = X + j - FIELD_X_OFFSET;
      if (shape.matrix[i][j] && field_y >= 0 && field_y < 20 && field_x >= 0 &&
          field_x < 10) {
        game->field[field_y][field_x] = shape.matrix[i][j];
      }
    }
  }
}

void copy_shape(Tetromino *copy, int paste[4][4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      copy->matrix[i][j] = paste[i][j];
    }
  }
}

int can_turn(GameInfo_t game, int tmp[4][4], int *X, int *Y) {
  int offset = take_offset(tmp);
  int flag = 1;

  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (tmp[i][j]) {
        int field_y = *Y + i - offset - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;

        if (field_y >= HEIGHT || field_x >= WIDTH || field_x < 0 || 
            (field_y >= 0 && game.field[field_y][field_x])) {
          flag = 0;
        }
      }
    }
  }

  if (flag) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (tmp[i][j]) {
          int field_y = *Y + i - offset - FIELD_Y_OFFSET;
          int field_x = *X + j - FIELD_X_OFFSET;
          if (field_x >= WIDTH) *X -= (field_x - WIDTH + 1);
          if (field_x < 0) *X += -field_x;
          while (field_y < 0) {
            (*Y)++;
            field_y = *Y + i - offset - FIELD_Y_OFFSET;
          }
        }
      }
    }
  }

  return flag;
}

void hard_drop(GameInfo_t game, Tetromino shape, int X, int *Y) {
  while (can_move_down(game, shape, X, *Y)) {
    (*Y)++;
  }
}

void falling_lines(GameInfo_t *game, int line) {
  for (int i = line; i > 0; i--) {
    for (int x = 0; x < WIDTH; x++) {
      if (game->field[i - 1][x]) {
        game->field[i][x] = game->field[i - 1][x];
        game->field[i - 1][x] = 0;
      }
    }
  }
}

int destroy_lines(GameInfo_t *game) {
  int lines = 0;
  for (int i = HEIGHT - 1; i >= 0; i--) {
    for (int j = 0; j < WIDTH; j++) {
      if (!game->field[i][j])
        break;
      else if (j == WIDTH - 1) {
        lines++;
        for (int x = 0; x < WIDTH; x++) {
          game->field[i][x] = 0;
        }
        falling_lines(game, i);
        i++;
      }
    }
  }
  return lines;
}