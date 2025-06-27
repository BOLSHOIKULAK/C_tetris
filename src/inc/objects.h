#ifndef OBJECTS_H
#define OBJECTS_H

typedef struct {
  int matrix[4][4];
  int x;
  int y;
  int index;
  int next_figure;
} Tetromino;

#endif