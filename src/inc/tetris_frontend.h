#ifndef TETRIS_FRONTEND_H
#define TETRIS_FRONTEND_H

#include "defines.h"

void print_rectangle();

void pause_game();

void draw_next_box();

void draw_stats_box(int score, int elapsed_seconds, int level);

#endif