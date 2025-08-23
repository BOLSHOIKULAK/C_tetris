#include "tetris_backend.h"

Tetromino get_next_Tetromino(Tetromino shape) {
  Tetromino next_shape = {0};
  static int tmp[7][4][4] = {
      {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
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

void take_random_shape(Game *game) {
  static int tmp[7][4][4] = {
      {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

  game->shape->index = game->shape->index_next_figure;
  game->shape->index_next_figure = rand() % 7;

  if (game->shape->index_next_figure == game->shape->index) {
    game->shape->index_next_figure = rand() % 7;
  }

  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      game->shape->matrix[y][x] = tmp[game->shape->index][y][x];
    }
  }

  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      game->next[y][x] = tmp[game->shape->index_next_figure][y][x];
    }
  }

  game->shape->center_x = 1;
  game->shape->center_y = 1;
}

int can_move_right(Game game, int X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
        int field_y = Y + i - FIELD_Y_OFFSET;
        int field_x = X + j - FIELD_X_OFFSET;
        if (field_x >= WIDTH - 1 || game.field[field_y][field_x + 1]) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

int can_move_left(Game game, int X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (game.shape->matrix[i][j]) {
        int field_y = Y + i - FIELD_Y_OFFSET;
        int field_x = X + j - FIELD_X_OFFSET;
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
        int field_y = Y + i - FIELD_Y_OFFSET;
        int field_x = X + j - FIELD_X_OFFSET;
        if (field_y == HEIGHT - 1 ||
            (field_y >= 0 && game.field[field_y + 1][field_x])) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

void lock_shape(Game *game, int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int field_y = Y + i - FIELD_Y_OFFSET;
      int field_x = X + j - FIELD_X_OFFSET;
      if (game->shape->matrix[i][j] && field_y >= 0 && field_y < 20 &&
          field_x >= 0 && field_x < 10) {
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
void rebound(const int tmp[4][4], int *X, int *Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tmp[i][j]) {
        int field_y = *Y + i - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        while (field_x >= WIDTH) {
          (*X)--;
          field_x = *X + j - FIELD_X_OFFSET;
        }
        while (field_x < 0) {
          (*X)++;
          field_x = *X + j - FIELD_X_OFFSET;
        }
        while (field_y < 0) {
          (*Y)++;
          field_y = *Y + i - FIELD_Y_OFFSET;
        }
      }
    }
  }
}

int can_turn(Game game, int tmp[4][4], int *X, int *Y) {
  int flag = 1;
  if (game.shape->index == 3) flag = 0;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (tmp[i][j]) {
        int field_y = *Y + i - FIELD_Y_OFFSET;
        int field_x = *X + j - FIELD_X_OFFSET;
        if (field_y >= HEIGHT ||
            (field_y >= 0 && game.field[field_y][field_x])) {
          flag = 0;
        }
      }
    }
  }

  if (flag) {
    rebound(tmp, X, Y);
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

int End_game(Game *game) {
  Tetromino *shape = game->shape;
  int flag = 1;
  for (int i = 0; i < 4 && flag; i++) {
    for (int j = 0; j < 4 && flag; j++) {
      if (shape->matrix[i][j]) {
        int y = shape->y + i - FIELD_Y_OFFSET;
        int x = shape->x + j - FIELD_X_OFFSET;
        if (y >= 0 && game->field[y][x]) {
          flag = 0;  // место занято
        }
      }
    }
  }
  return flag;
}

void free_field(Game *game) {
  if (game->field != NULL) {
    for (int i = 0; i < HEIGHT; i++) {
      free(game->field[i]);
    }
    free(game->field);
    game->field = NULL;
  }

  if (game->next != NULL) {
    for (int i = 0; i < 4; i++) {
      free(game->next[i]);
    }
    free(game->next);
    game->next = NULL;
  }

  if (game->shape != NULL) {
    free(game->shape);
    game->shape = NULL;
  }
}

void stats_init(Game *game) {
  game->state = STATE_START;
  game->level = 1;
  game->speed = 800;
  game->score = 0;
  game->high_score = 0;
  game->pause = 1;
  game->time = current_millis();

  game->field = calloc(HEIGHT, sizeof(int *));
  for (int i = 0; i < HEIGHT; i++) {
    game->field[i] = calloc(WIDTH, sizeof(int));
  }

  game->next = calloc(4, sizeof(int *));
  for (int i = 0; i < 4; i++) {
    game->next[i] = calloc(4, sizeof(int));
  }

  game->state = STATE_START;
  game->newAction = false;

  game->shape = malloc(sizeof(Tetromino));

  if (game->shape != NULL) game->shape->index_next_figure = rand() % 7;

  take_random_shape(game);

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
      action = Up;
      break;
  }
  userInput(action, false);
}

void saveMaxScore(int score) {
  const char *filename = "./max_score.txt";
  int old_score = 0;

  // Читаем текущий рекорд
  FILE *file = fopen(filename, "r");
  if (file) {
    fscanf(file, "%d", &old_score);
    fclose(file);
  }

  // Если новый счет меньше или равен рекорду, ничего не делаем
  if (score <= old_score) return;

  // Открываем файл для записи
  file = fopen(filename, "w");
  if (!file) return;

  // Получаем текущее время
  time_t t = time(NULL);
  struct tm *tm_info = localtime(&t);
  char time_str[64];
  strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

  // Записываем новый рекорд с временем
  fprintf(file, "%d %s\n", score, time_str);
  fclose(file);
}

// void print_field(Game game) {
//   for (int i = 0; i < HEIGHT; i++){
//     for (int j = 0; j < WIDTH; j++){
//       if (game.field[i][j] == 1) {
//         printf("1");
//       } else {
//         printf("0");
//       }
//     }
//     printf("\n");
//   }
//   printf("\n");
// }
