#ifndef FSM_H
#define FSM_H

#include "defines.h"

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
  STATE_START,
  STATE_SPAWN,
  STATE_MOVE,
  STATE_SHIFTING,
  STATE_ATTACHING,
  STATE_PAUSE,
  STATE_GAMEOVER
} GameState;

typedef struct {
  int matrix[4][4];
  int x;
  int y;
  int center_x;
  int center_y;
  int index;
  int index_next_figure;
  bool turn;
} Tetromino;

typedef struct {
  int **field;
  int **next;
  unsigned long long time;
  Tetromino *shape;
  GameState state;
  UserAction_t action;
  bool newAction;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} Game;

void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState();
unsigned long long current_millis();

void pause_state(Game *game);
void TakeNewGameState(Game *game);
void shift_state(Game *game);
void attach_state(Game *game);
void move_state(Game *game);
Game *getGameState();
#endif