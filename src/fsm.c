#include "inc/fsm.h"
#include "inc/tetris_backend.h"
#include "inc/tetris_frontend.h"

void TakeNewGameState(Game *game) {
  switch (game->state) {
    case STATE_START:
      game->state = STATE_SPAWN;
      break;
    case STATE_SPAWN:
      print_tetromino(*game->shape, initial_X, initial_Y);
      print_next_generation(*game->shape);
      game->state = STATE_MOVE;
      refresh();
      break;
    case STATE_MOVE:
      if (game->newAction) {
        switch(game->action) {
          case Action: 
            turn_right(*game, &game->shape->x, &game->shape->y);
            break;
          case Left:
            move_left(*game, &game->shape->x, game->shape->y);
            break;
          case Right:
            move_right(*game, &game->shape->x, game->shape->y);
            break;
          case Down:
            clean_tetromino(*game->shape, game->shape->x, game->shape->y);
            game->shape->y++;
            print_tetromino(*game->shape, game->shape->x, game->shape->y);
            //hard_drop(*game, game->shape->x, &game->shape->y);
            break;
          case Pause:
            game->pause = 2;
          case Terminate:
            game->state = STATE_GAMEOVER;
            game->pause = 0;
            TakeNewGameState(game);
            break;
          default:
            break;
        }
      }
      game->newAction = false;
      game->state = STATE_SHIFTING;
      break;
    case STATE_SHIFTING:
      if (can_move_down(*game, game->shape->x, game->shape->y)) {
        // clean_tetromino(*game->shape, game->shape->x, game->shape->y);
        // game->shape->y++;
        // print_tetromino(*game->shape, game->shape->x, game->shape->y);
        game->state = STATE_MOVE;
      }
      else {
        game->state = STATE_ATTACHING;
      }
      refresh();
      break;
    case STATE_ATTACHING:
        lock_shape(game, game->shape->x, game->shape->y);
        game->shape->x = 14;
        game->shape->y = 1;
        take_random_shape(game->shape);
        print_next_generation(*game->shape);
        print_destroied_lines(*game);
        destroy_lines(game);
        print_field_again(*game);
        game->state = STATE_SPAWN;
        refresh();
        break;
    case STATE_GAMEOVER:
      if (End_game(*game)) game->pause = 0;
      break;
    default:
      break;
  }
}

void free_stats(Game *game) {
  for (int i = 0; i < HEIGHT; i++) {
    free(game->field[i]);
  }
  free(game->field);
  free(game->shape);
}

Game *getGameState() {
  static Game game;
  return &game;
}

void userInput(UserAction_t action, bool hold) {
  Game *game = getGameState();
  if (action == Start && game->state == STATE_MOVE) {
    game->pause = 1;
  }
  if (!game->newAction){
    game->newAction = true;
    game->action = action;
  }
  //mvprintw(5, 50, "%c", action);
}

GameInfo_t updateCurrentState() {
  GameInfo_t game_info = {0};
  Game *game = getGameState();

  if (game->state == STATE_GAMEOVER) {
    game_info.pause = EXIT;
  } else if (game->field == NULL) {
    print_rectangle();
    draw_next_box();
    stats_init(game);
    refresh();
  }
  if (game->state != STATE_GAMEOVER) {
    TakeNewGameState(game);
  }

  game_info.field = game->field;
  game_info.score = game->score;
  game_info.high_score = game->high_score;
  game_info.pause = game->pause;
  game_info.speed = game->speed;

  return game_info;
}