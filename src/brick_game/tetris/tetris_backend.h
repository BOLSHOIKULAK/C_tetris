#ifndef TETRIS_BACKTEND_H
#define TETRIS_BACKTEND_H

#include "defines.h"
#include "fsm.h"

Tetromino get_next_Tetromino(Tetromino shape);

void take_random_shape(Game *game);

int can_move_right(Game game, int X, int Y);

void rebound(const int tmp[4][4], int *X, int *Y);

void falling_lines(Game *game, int line);

int can_move_left(Game game, int X, int Y);

int can_move_down(Game game, int X, int Y);

void lock_shape(Game *game, int X, int Y);

int can_turn(Game game, int tmp[4][4], int *X, int *Y);

void copy_shape(Tetromino *copy, int paste[4][4]);

void hard_drop(Game game, int X, int *Y);

int destroy_lines(Game *game);

int destroy_lines(Game *game);

int End_game(Game *game);

void free_field(Game *game);

void stats_init(Game *game);

void get_key(int key);

void saveMaxScore(int score);

//void print_field(Game game);
#endif