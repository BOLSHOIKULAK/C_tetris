#include "inc/fsm.h"
#include "inc/tetris_backend.h"
#include "inc/tetris_frontend.h"


void take_key(UserAction_t *action, bool hold) {
    int game_key = getch();
    switch (game_key) {
    case 'x':
      *action = Terminate;
      break;
    case 'p':
      *action = Pause;
      break;
    case 'f':
        *action = Start;
        break;
    case ' ':
      *action = Action;
      break;
    case KEY_LEFT:
      *action = Left;
      break;
    case KEY_RIGHT:
      *action = Right;
      break;
    case KEY_DOWN:
      *action = Down;
      break;
    default:
      *action = Up;
      break;
    }
}

void userInput(UserAction_t action, bool hold, GameState *game_action, GameInfo_t *game, Tetromino shape, int *X, int *Y) {
    if (action == Terminate) *game_action = STATE_GAME_OVER;
        if (action == Pause) pause_game(0);
        if (action == Action && shape.index != 3)
          turn_right(*game, &shape, X, Y);
        if (action == Left) move_left(*game, shape, X, *Y);
        if (action == Right) move_right(*game, shape, X, *Y);
        if (action == Down) {
          clean_tetromino(shape, *X, *Y);
          hard_drop(*game, shape, *X, Y);
          print_tetromino(shape, *X, *Y);
          refresh();
        }
}