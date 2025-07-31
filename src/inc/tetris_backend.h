#ifndef TETRIS_BACKTEND_H
#define TETRIS_BACKTEND_H

#include "defines.h"
#include "objects.h"
#include "fsm.h"

int take_offset(int matrix[4][4]);

void print_tetromino(Tetromino shape, int X, int Y);

Tetromino get_next_Tetromino(Tetromino shape);

void take_random_shape(Tetromino *shape);

int can_move_right(Game game, int *X, int Y);

int can_move_left(Game game, int *X, int Y);

int can_move_down(Game game, int X, int Y);

void lock_shape(Game *game, int X, int Y);

int can_turn(Game game, int tmp[4][4],int *X, int *Y);

void rebound(Game game, int tmp[4][4],int *X, int *Y);

void copy_shape(Tetromino *copy, int paste[4][4]);

void hard_drop(Game game, int X, int *Y);

int destroy_lines(Game *game);

void falling_lines(Game *game, int line);

int destroy_lines(Game *game);

int End_game(Game game);

void free_field(Game *game);

void stats_init(Game *game);

void get_key(int key);

#endif