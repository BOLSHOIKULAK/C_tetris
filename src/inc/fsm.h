#ifndef FSM_H
#define FSM_H

#include "defines.h"
#include "objects.h"

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

typedef enum {
  STATE_INIT,
  STATE_START,
  STATE_PLAYING,
  STATE_LOCK,
  STATE_LINE_CLEAR,
  STATE_NEXT,
  STATE_GAME_OVER
} GameState;

void take_key(UserAction_t *action, bool hold);
void userInput(UserAction_t action, bool hold, GameState *game_action, GameInfo_t *game, Tetromino shape, int *X, int *Y);

GameInfo_t updateCurrentState();
#endif