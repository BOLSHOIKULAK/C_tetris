#include "inc/tetris_backend.h"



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
  static int tmp[7][4][4] = {{{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                      {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      next_shape.matrix[y][x] = tmp[shape.index_next_figure][y][x];
    }
  }
  next_shape.center_x = 1;
  next_shape.center_y = 1;
  return next_shape;
}

void take_random_shape(Tetromino *shape) {
  static int tmp[7][4][4] = {{{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                      {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

  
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
  shape->center_x = 1;
  shape->center_y = 1;
}

int can_move_right(Game game, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
        int field_y = Y + i - take_offset(game.shape->matrix) - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        if (field_x >= WIDTH - 1 || game.field[field_y][field_x + 1]) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

int can_move_left(Game game, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
        int field_y = Y + i - take_offset(game.shape->matrix) - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        if (field_x <= 0 || game.field[field_y][field_x - 1]) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

int can_move_down(Game game, int X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
        int field_y = Y + i - take_offset(game.shape->matrix);
        int field_x = X + j - FIELD_X_OFFSET;
        if (Y >= HEIGHT || (field_y >= 0 && game.field[field_y][field_x])) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

void lock_shape(Game *game,  int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int field_y = Y + i - take_offset(game->shape->matrix) - FIELD_Y_OFFSET;
      int field_x = X + j - FIELD_X_OFFSET;
      if (game->shape->matrix[i][j] && field_y >= 0 && field_y < 20 && field_x >= 0 &&
          field_x < 10) {
        game->field[field_y][field_x] = game->shape->matrix[i][j];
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

int can_turn(Game game, int *X, int *Y) {
  int offset = take_offset(game.shape->matrix);
  int flag = 1;

  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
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
        if (game.shape->matrix[i][j]) {
          int field_y = *Y + i - offset - FIELD_Y_OFFSET;
          int field_x = *X + j - FIELD_X_OFFSET;
          if (field_x >= WIDTH) *X -= (field_x - WIDTH + 1);
          if (field_x < 0) *X += -field_x; //FIIIIIX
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

void hard_drop(Game game, int X, int *Y) {
  while (can_move_down(game, X, *Y)) {
    (*Y)++;
  }
}

void falling_lines(Game *game, int line) {
  for (int i = line; i > 0; i--) {
    for (int x = 0; x < WIDTH; x++) {
      if (game->field[i - 1][x]) {
        game->field[i][x] = game->field[i - 1][x];
        game->field[i - 1][x] = 0;
      }
    }
  }
}

int destroy_lines(Game *game) {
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

int End_game(Game game) {
  int game_over = 1;
  if (game.field[0][WIDTH / 2]) game_over = 0;
  return game_over;
}

// void free_field(Game *game) {
//   for (int i = 0; i < HEIGHT; i++) {
//     free(game->field[i]);
//   }
//   free(game->field);
//   game->field = NULL;
// }

void stats_init(Game *game) {
  game->state = STATE_START;
  game->level = 1;
  game->speed = 0;
  game->score = 0;
  game->high_score = 0;
  game->field = calloc(HEIGHT, sizeof(int *));
  for (int i = 0; i < HEIGHT; i++) {
    game->field[i] = calloc(WIDTH, sizeof(int));
  }
  game->state = STATE_START;
  game->newAction = false;
  game->shape = malloc(sizeof(Tetromino));
  game->shape->index_next_figure = rand() % 7;
  take_random_shape(game->shape);
  game->shape->x = initial_X;
  game->shape->y = initial_Y;
}
void get_key(int key) {
  UserAction_t action;

  switch (key) {
    case KEY_LEFT:
      action = Left;
      break;
    case KEY_RIGHT:
      action = Right;
      break;
    case KEY_DOWN:
      action = Down;
      break;
    case 32:
      action = Action;
      break;
    case 113:
      action = Terminate;
      break;
    case 112:
      action = Pause;
      break;
    case 120:
      action = Start;
      break;
    default:
      break;
  }
  userInput(action, false);
}