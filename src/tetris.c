#include "inc/defines.h"
#include "inc/fsm.h"
#include "inc/tetris_frontend.h"
#include "inc/tetris_backend.h"









void falling_lines(GameInfo_t *game, int line) {
  for (int i = line; i > 0; i--) {
    for (int x = 0; x < WIDTH; x++) {
      if (game->field[i - 1][x]) {
        game->field[i][x] = game->field[i - 1][x];
        game->field[i - 1][x] = 0;
        mvprintw(i + 1, x + 11, "#");
        mvprintw(i, x + 11, " ");
        refresh();
      }
    }
  }
}

void destroy(GameInfo_t *game) {
  int full = 0;
  for (int i = HEIGHT - 1; i >= 0; i--) {
    for (int j = 0; j < WIDTH; j++) {
      if (!game->field[i][j]) full = 0;
      else if (j == WIDTH - 1 && full == 1) {
        for (int x = 0; x < WIDTH / 2; x++) {
          napms(300);
          mvprintw(i + 1, x + WIDTH / 2 + 11, " ");
          mvprintw(i + 1, WIDTH / 2 - x + 10, " ");
          refresh();
        }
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
        for (int x = 0; x < WIDTH / 2; x++) {
          game->field[i][x] = 0;
          game->field[i][x + WIDTH / 2] = 0;
          // napms(300);
          // mvprintw(i + 1, x + WIDTH / 2 + 11, " ");
          // mvprintw(i + 1, WIDTH / 2 - x + 10, " ");
          // refresh();
        }
        falling_lines(game, i);
        i++;
      }
    }
  }
  return lines;
}

void print_field(GameInfo_t game) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      mvprintw(i + 1, j + 45, "%d", game.field[i][j]);
    }
  }
  refresh();
}


int game_over(GameInfo_t game) {
  int game_over = 1;
  if (game.field[0][WIDTH / 2]) game_over = 0;
  return game_over;
}

// void handle_signal(Game *game, Signal sig) {
//   switch (game->state) {
//           case START:
//           mvprintw(2, 49, "                   ");
//           case PAUSED:
//               if (sig == SIG_START) {
//                   game->state = MOVING;
//               } else {
//                   pause_game();
//               }
//               break;
//   }
// }

void fill_field(GameInfo_t *game) {
  game->field = calloc(HEIGHT, sizeof(int*));
  for (int i = 0; i < HEIGHT; i++) {
    game->field[i] = calloc(WIDTH, sizeof(int));
  }
}

void free_field(GameInfo_t *game) {
    for (int i = 0; i < HEIGHT; i++) {
    free(game->field[i]);
  }
  free(game->field);
  game->field = NULL;
}


void game() {
  pause_game();
  Tetromino shape;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      shape.matrix[i][j] = 0;
    }
  }

  GameInfo_t game;
  fill_field(&game);
  
  int score = 0;
  shape.next_figure = rand() % 7;
  take_random_shape(&shape);
  print_next_generation(shape);
  time_t start_time = time(NULL);

  int X = 14;
  int Y = 1;
  int Y_before = Y;
  game.level = 1;
  game.speed = 600;

  while (game_over(game)) {
    if (game.level != 10) {
      game.level = score / 600 + 1;
      game.speed = 660 - game.level * 60;
    }
    int elapsed = (int)(time(NULL) - start_time);
    draw_stats_box(game, elapsed);
    print_field(game);
    if (Y != 1 && Y_before != Y) {
      clean_tetromino(shape, X, Y - 1);
      Y_before = Y;
    }
    print_tetromino(shape, X, Y);
    refresh();
    int game_key = getch();
    if (game_key != ERR) {
      if (game_key == 'x') break;
      if (game_key == 'p') pause_game();
      if (game_key == 'q' && shape.index != 3) turn_left(game, &shape, &X, &Y);
      if (game_key == 'e' && shape.index != 3) turn_right(game, &shape, &X, &Y);
      if (game_key == KEY_LEFT) move_left(game, shape, &X, Y);
      if (game_key == KEY_RIGHT) move_right(game, shape, &X, Y);
      if (game_key == KEY_DOWN) {
        clean_tetromino(shape, X, Y);
    hard_drop(game, shape, X, &Y); 
      print_tetromino(shape, X, Y);
      refresh();
      }
    }

    if (can_move_down(game, shape, X, Y)) {
      Y++;
      napms(game.speed);
    } else {
      lock_shape(&game, shape, X, Y);
      Y = 1;
      X = 14;
      take_random_shape(&shape);
      print_next_generation(shape);
      napms(100);
    }
    switch (destroy_lines(&game)) {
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
  free_field(&game);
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
