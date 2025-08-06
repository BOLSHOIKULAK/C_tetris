#include "inc/defines.h"
#include "inc/fsm.h"
#include "inc/tetris_frontend.h"

void game() {
  GameInfo_t game;
  time_t start_time = time(NULL);
  time_t pause_start_time = 0;
  int total_pause_time = 0;
  bool is_paused = false;
  while (true) {
    game = updateCurrentState();
    if (game.pause == PAUSE && !is_paused) {
      pause_start_time = time(NULL);
      is_paused = true;
    }

    if (game.pause != PAUSE && is_paused) {
      total_pause_time += (int)(time(NULL) - pause_start_time);
      is_paused = false;
    }

    int elapsed = (int)(time(NULL) - start_time - total_pause_time);
    if (game.pause != PAUSE) draw_stats_box(game, elapsed);

    if (game.pause == EXIT) {
      clear();
      mvprintw(10, 40, "GAME OVER!");
      refresh();
      napms(1000);
      break;
    }
  }
}

// void game() {
//   Tetromino shape;
//   for (int i = 0; i < 4; i++) {
//     for (int j = 0; j < 4; j++) {
//       shape.matrix[i][j] = 0;
//     }
//   }

//   bool game_over = 1;
//   GameInfo_t game;
//   UserAction_t action;
//   GameState game_action;
//   game_action = STATE_INIT;
//   action = Start;

//   time_t start_time = time(NULL);

//   stats_init(&game, &shape);
//   take_random_shape(&shape);

//   int X = 14;
//   int Y = 1;
//   int Y_before = Y;
//   bool hold = 0;
//   //print_field(game);

//   while (game_action != STATE_GAME_OVER) {
//     switch (game_action) {
//       case STATE_INIT:
//         //pause_game(1);
//         game_action = STATE_START;
//         break;
//       case STATE_START:
//         print_next_generation(shape);
//         if (game.level != 10) {
//           game.level = game.score / 600 + 1;
//           game.speed = 660 - game.level * 60;
//         }
//         int elapsed = (int)(time(NULL) - start_time);
//         draw_stats_box(game, elapsed);
//         game_action = STATE_PLAYING;
//         refresh();
//         break;
//       case STATE_PLAYING:
//         if (Y != 1 && Y_before != Y) {
//           clean_tetromino(shape, X, Y - 1);
//           Y_before = Y;
//         }
//         print_tetromino(shape, X, Y);
//         refresh();
//         take_key(&action, hold);
//         userInput(action, hold, &game_action, &game, shape, &X, &Y);
//         if (can_move_down(game, shape, X, Y)) {
//           Y++;
//           napms(game.speed);
//         } else {
//           game_action = STATE_LOCK;
//         }
//         refresh();
//         break;
//       case STATE_LOCK:
//         lock_shape(&game, shape, X, Y);
//         game_action = STATE_LINE_CLEAR;
//         break;
//       case STATE_LINE_CLEAR:
//         print_destroied_lines(game);
//         switch (destroy_lines(&game)) {
//           case 1:
//             game.score += 100;
//             break;
//           case 2:
//             game.score += 300;
//             break;
//           case 3:
//             game.score += 700;
//             break;
//           case 4:
//             game.score += 1500;
//             break;
//         }
//         print_field_again(game);
//         game_action = STATE_NEXT;
//         break;
//       case STATE_NEXT:
//         Y = 1;
//         X = 14;
//         take_random_shape(&shape);
//         print_next_generation(shape);
//         if (!End_game(game)) {
//           game_action = STATE_GAME_OVER;
//         } else {
//           game_action = STATE_START;
//         }
//         break;

//       case STATE_GAME_OVER:
//         break;
//     }
//   }
// }

// void game() {
//   Tetromino shape;
//   for (int i = 0; i < 4; i++) {
//     for (int j = 0; j < 4; j++) {
//       shape.matrix[i][j] = 0;
//     }
//   }

//   GameInfo_t game;
//   stats_init(&game, &shape);

//   take_random_shape(&shape);
//   print_next_generation(shape);
//   time_t start_time = time(NULL);

//   int X = 14;
//   int Y = 1;
//   int Y_before = Y;

//   while (End_game(game)) {
//     if (Y != 1 && Y_before != Y) {
//       clean_tetromino(shape, X, Y - 1);
//       Y_before = Y;
//     }
//     print_tetromino(shape, X, Y);
//     refresh();
//     int game_key = getch();
//     if (game_key != ERR) {
//       if (game_key == 'x') break;
//       if (game_key == 'p') pause_game(0);
//       if (game_key == 'e' && shape.index != 3) turn_right(game, &shape, &X,
//       &Y); if (game_key == KEY_LEFT) move_left(game, shape, &X, Y); if
//       (game_key == KEY_RIGHT) move_right(game, shape, &X, Y); if (game_key ==
//       KEY_DOWN) {
//         clean_tetromino(shape, X, Y);
//         hard_drop(game, shape, X, &Y);
//         print_tetromino(shape, X, Y);
//         refresh();
//       }
//     }

//     if (can_move_down(game, shape, X, Y)) {
//       Y++;
//       napms(game.speed);
//     } else {
//       lock_shape(&game, shape, X, Y);
//       Y = 1;
//       X = 14;
//       take_random_shape(&shape);
//       print_next_generation(shape);
//       napms(100);
//     }
//     print_destroied_lines(game);
//     switch (destroy_lines(&game)) {
//       case 1:
//         game.score += 100;
//         break;
//       case 2:
//         game.score += 300;
//         break;
//       case 3:
//         game.score += 700;
//         break;
//       case 4:
//         game.score += 1500;
//         break;
//     }
//     print_field_again(game);
//   }
//   free_field(&game);
//   clear();
//   mvprintw(10, 25, "GAME OVER");
//   refresh();
//   napms(1000);
// }

int main(void) {
  WIN_INIT(50);
  print_rectangle();
  draw_next_box();
  refresh();
  rand();
  game();
  getch();
  endwin();
}
