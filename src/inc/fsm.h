#ifndef FSM_H
#define FSM_H

#include "defines.h"

typedef enum {
    START,
    SPAWN,
    MOVING,
    SHIFTING,
    ATTACHING,
    GAME_OVER,
    PAUSED
} GameState;

typedef enum {
    SIG_NONE,           // ничего не произошло
    SIG_START,          // запуск игры
    SIG_PAUSE,          // пауза
    SIG_QUIT,           // завершение игры
    SIG_LEFT,           // ← влево
    SIG_RIGHT,          // → вправо
    SIG_DOWN,           // ↓ вниз мнгновенное падение
    SIG_ROTATE_CW,      // поворот по часовой 
    SIG_ROTATE_CCW,     // поворот против часовой 
    SIG_TICK,           // автоматическое падение (тик)
} Signal;

typedef struct {
    int field[HEIGHT][WIDTH];
    int piece[4][4];
    int next_piece[4][4];
    int x, y;
    int score;
    GameState state;
} Game;

#endif