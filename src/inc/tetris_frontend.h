#ifndef TETRIS_FRONTEND_H
#define TETRIS_FRONTEND_H

#include "defines.h"
#include "objects.h"
#include "fsm.h"


void print_rectangle();

void pause_game(int status);

void draw_next_box();

void draw_stats_box(GameInfo_t game, int elapsed_seconds);

void print_tetromino(Tetromino shape, int X, int Y);

void clean_tetromino(Tetromino shape, int X, int Y);

void print_next_generation(Tetromino shape);

void move_right(Game game, int *X, int Y);

void move_left(Game game, int *X, int Y);

void turn_right(Game game, int *X, int *Y);

// void turn_left(GameInfo_t game, Tetromino *shape, int *X, int *Y);

void print_field_again(Game game);

void print_destroied_lines(Game game);

void print_field(GameInfo_t game);

#endif