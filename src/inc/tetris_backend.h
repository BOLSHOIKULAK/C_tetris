#ifndef TETRIS_BACKTEND_H
#define TETRIS_BACKTEND_H

#include "defines.h"
#include "objects.h"
#include "fsm.h"

int take_offset(int matrix[4][4]);

void print_tetromino(Tetromino shape, int X, int Y);

Tetromino get_next_Tetromino(Tetromino shape);

void take_random_shape(Tetromino *shape);

int can_move_right(GameInfo_t game, Tetromino shape, int *X, int Y);

int can_move_left(GameInfo_t game, Tetromino shape, int *X, int Y);

int can_move_down(GameInfo_t game, Tetromino shape, int X, int Y);

void lock_shape(GameInfo_t *game, Tetromino shape, int X, int Y);

int can_turn(GameInfo_t game, int tmp[4][4], int *X, int *Y);

void copy_shape(Tetromino *copy, int paste[4][4]);

void hard_drop(GameInfo_t game, Tetromino shape, int X, int *Y);

int destroy_lines(GameInfo_t *game);

void falling_lines(GameInfo_t *game, int line);

int destroy_lines(GameInfo_t *game);

#endif