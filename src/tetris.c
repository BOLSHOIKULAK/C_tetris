#include "inc/defines.h"
#include "inc/fsm.h"
#include "inc/tetris_frontend.h"

typedef struct {
  int matrix[4][4];
  int x;
  int y;
  int index;
  int next_figure;
} Tetromino;

int take_offset(int matrix[4][4]) {
  int offset = -1;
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

void clean_tetremino(Tetromino shape, int X, int Y) {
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

void take_random_shape(Tetromino *shape) {
  int tmp[7][4][4] = {{{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
                      {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                      {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};
  shape->index = shape->next_figure;
  shape->next_figure = rand() % 7;
  if (shape->next_figure == shape->index) {
    shape->next_figure = rand() % 7;
  }

  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      shape->matrix[y][x] = tmp[shape->index][y][x];
    }
  }
  Tetromino next_shape;
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      next_shape.matrix[y][x] = tmp[shape->next_figure][y][x];
    }
  }
  clean_tetremino(*shape, WIDTH + 17, 4);
  print_tetromino(next_shape, WIDTH + 17, 4);
  shape->x = 1;
  shape->y = 1;
}

void move_right(int field[HEIGHT][WIDTH], Tetromino shape, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix) - 1;
        int field_x = *X + j - 11;
        if (field_x >= WIDTH - 1 || field[field_y][field_x + 1]) {
          flag = 0;
        }
      }
    }
  }
  if (flag == 1) {
    clean_tetremino(shape, *X, Y);
    (*X)++;
    print_tetromino(shape, *X, Y);
    refresh();
  }
}

void move_left(int field[HEIGHT][WIDTH], Tetromino shape, int *X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix) - 1;
        int field_x = *X + j - 11;
        if (field_x <= 0 || field[field_y][field_x - 1]) {
          flag = 0;
        }
      }
    }
  }
  if (flag == 1) {
    clean_tetremino(shape, *X, Y);
    (*X)--;
    print_tetromino(shape, *X, Y);
    refresh();
  }
}

int can_move_down(int field[HEIGHT][WIDTH], Tetromino shape, int X, int Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape.matrix[i][j]) {
        int field_y = Y + i - take_offset(shape.matrix);
        int field_x = X + j - 11;
        if (Y >= HEIGHT || (field_y >= 0 && field[field_y][field_x])) {
          flag = 0;
        }
      }
    }
  }
  return flag;
}

void lock_shape(int field[HEIGHT][WIDTH], Tetromino shape, int X, int Y) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int field_y = Y + i - take_offset(shape.matrix) - 1;
      int field_x = X + j - 11;
      if (shape.matrix[i][j] && field_y >= 0 && field_y < 20 && field_x >= 0 &&
          field_x < 10) {
        field[field_y][field_x] = shape.matrix[i][j];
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

int can_turn(int field[HEIGHT][WIDTH], Tetromino shape, int tmp[4][4], int *X,
             int *Y) {
  int flag = 1;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (tmp[i][j]) {
        int field_y = *Y + i - take_offset(tmp) - 1;
        int field_x = *X + j - 11;
        if (field_y > HEIGHT || field[field_y][field_x])
          flag = 0;
        else
          clean_tetremino(shape, *X, *Y);
        if (field_x >= WIDTH && flag == 1) *X -= field_x - WIDTH + 1;
        if (field_x <= 0 && flag == 1) *X += j + 1;
        while (field_y < 0 && flag == 1) {
          (*Y)++;
          field_y = *Y + i - take_offset(tmp) - 1;
        }
      }
    }
  }
  return flag;
}

void turn_right(int field[HEIGHT][WIDTH], Tetromino *shape, int *X, int *Y) {
  int tmp[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
  int flag = 1;

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape->matrix[i][j]) {
        int ni = shape->x + (j - shape->y);
        int nj = shape->y - (i - shape->x);
        if (ni >= 0 && ni < 4 && nj >= 0 && nj < 4) {
          tmp[ni][nj] = 1;
        }
      }
    }
  }
  flag = can_turn(field, *shape, tmp, X, Y);
  if (flag == 1 && shape->index == 0) {
    if (shape->x == 1 && shape->y == 1) {
      shape->x = 2;
      shape->y = 1;
    } else if (shape->x == 2 && shape->y == 1) {
      shape->x = 2;
      shape->y = 2;
    } else if (shape->x == 2 && shape->y == 2) {
      shape->x = 1;
      shape->y = 2;
    } else if (shape->x == 1 && shape->y == 2) {
      shape->x = 1;
      shape->y = 1;
    }
  }

  if (flag == 1) {
    clean_tetremino(*shape, *X, *Y);
    copy_shape(shape, tmp);
    print_tetromino(*shape, *X, *Y);
    refresh();
  }
}

void turn_left(int field[HEIGHT][WIDTH], Tetromino *shape, int *X, int *Y) {
  int tmp[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
  int flag = 1;
  int tmp_x = shape->x;
  int tmp_y = shape->y;
  if (shape->index == 0 && shape->x == 1 && shape->y == 1) {
    shape->x = 1;
    shape->y = 2;
  } else if (shape->index == 0 && shape->x == 1 && shape->y == 2) {
    shape->x = 2;
    shape->y = 2;
  } else if (shape->index == 0 && shape->x == 2 && shape->y == 2) {
    shape->x = 2;
    shape->y = 1;
  } else if (shape->index == 0 && shape->x == 2 && shape->y == 1) {
    shape->x = 1;
    shape->y = 1;
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (shape->matrix[i][j]) {
        int ni = shape->x - (j - shape->y);
        int nj = shape->y + (i - shape->x);
        if (ni >= 0 && ni < 4 && nj >= 0 && nj < 4) {
          tmp[ni][nj] = 1;
        }
      }
    }
  }

  flag = can_turn(field, *shape, tmp, X, Y);

  if (flag == 0 && shape->index == 0) {
    shape->x = tmp_x;
    shape->y = tmp_y;
  }

  if (flag == 1) {
    clean_tetremino(*shape, *X, *Y);
    copy_shape(shape, tmp);
    print_tetromino(*shape, *X, *Y);
    refresh();
  }
}

void hard_drop(int field[HEIGHT][WIDTH], Tetromino shape, int X, int *Y) {
  clean_tetremino(shape, X, *Y);
  while (can_move_down(field, shape, X, *Y)) {
    (*Y)++;
  }
  print_tetromino(shape, X, *Y);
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
      mvprintw(i + 1, j + 45, "%d", field[i][j]);
    }
  }
  refresh();
}

void falling_lines(int field[HEIGHT][WIDTH], int line) {
  for (int i = line; i > 0; i--) {
    for (int x = 0; x < WIDTH; x++) {
      if (field[i - 1][x]) {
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
      if (!field[i][j])
        break;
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
        i++;
      }
    }
  }
  return lines;
}

int game_over(int field[HEIGHT][WIDTH]) {
  int game_over = 1;
  if (field[0][WIDTH / 2]) game_over = 0;
  return game_over;
}

void handle_signal(Game *game, Signal sig) {
  switch (game->state) {
          case START:
          mvprintw(2, 49, "                   ");
          case PAUSED:
              if (sig == SIG_START) {
                  game->state = MOVING;
              } else {
                  pause_game();
              }
              break;
  }
}
void game() {
  pause_game();
  Tetromino shape;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      shape.matrix[i][j] = 0;
    }
  }

  int field[HEIGHT][WIDTH];
  int score = 0;
  fill_field(field);
  shape.next_figure = rand() % 7;
  take_random_shape(&shape);
  time_t start_time = time(NULL);

  int X = 14;
  int Y = 1;
  int Y_before = Y;
  int level = 1;
  int speed = 600;

  while (game_over(field)) {
    if (level != 10) {
      level = score / 600 + 1;
      speed = 660 - level * 60;
    }
    int elapsed = (int)(time(NULL) - start_time);
    draw_stats_box(score, elapsed, level);
    print_field(field);
    if (Y != 1 && Y_before != Y) {
      clean_tetremino(shape, X, Y - 1);
      Y_before = Y;
    }
    print_tetromino(shape, X, Y);
    refresh();
    int game_key = getch();
    if (game_key != ERR) {
      if (game_key == 'x') break;
      if (game_key == 'p') pause_game(0);
      if (game_key == 'q' && shape.index != 3) turn_left(field, &shape, &X, &Y);
      if (game_key == 'e' && shape.index != 3)
        turn_right(field, &shape, &X, &Y);
      if (game_key == KEY_LEFT) move_left(field, shape, &X, Y);
      if (game_key == KEY_RIGHT) move_right(field, shape, &X, Y);
      if (game_key == KEY_DOWN) hard_drop(field, shape, X, &Y);
    }

    if (can_move_down(field, shape, X, Y)) {
      Y++;
      napms(speed);
    } else {
      lock_shape(field, shape, X, Y);
      Y = 1;
      X = 14;
      take_random_shape(&shape);
      napms(speed / 2);
    }
    switch (destroy_lines(field)) {
      case 1:
        score += 100;
        break;
      case 2:
        score += 300;
        break;
      case 3:
        score += 700;
        break;
      case 4:
        score += 1500;
        break;
    }
  }
  clear();
  mvprintw(10, 25, "GAME OVER");
  refresh();
  napms(1000);
}

int main(void) {
  // raw(); // Отключает ctr+z а так что символы считывает без задержки

  WIN_INIT(50);
  print_rectangle();
  draw_next_box();
  refresh();
  game();
  getch();
  endwin();
}
