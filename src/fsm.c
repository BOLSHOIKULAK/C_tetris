#include "inc/fsm.h"

#include "inc/tetris_backend.h"
#include "inc/tetris_frontend.h"

void TakeNewGameState(Game *game) {
  switch (game->state) {
    case STATE_START:
      game->state = STATE_SPAWN;
      break;
    case STATE_SPAWN:
      if (game->shape->index == 0) {
        game->shape->y--;
      }
      print_tetromino(*game->shape, game->shape->x, game->shape->y);
      print_next_generation(*game->shape);
      game->state = STATE_MOVE;
      refresh();
      break;
    case STATE_MOVE:
      get_key(getch());
      pause_state(game);
      move_state(game);
      refresh();
      break;
    case STATE_SHIFTING:
      shift_state(game);
      break;
    case STATE_ATTACHING:
      attach_state(game);
      break;
    case STATE_GAMEOVER:
      game->pause = EXIT;
      break;
    default:
      break;
  }
}

void pause_state(Game *game) {
        if (game->pause == PAUSE) {        
        if (game->action == Start) {
          game->pause = PLAY;
          clear();
          draw_next_box();
          print_rectangle();
          print_field_again(*game);
          print_next_generation(*game->shape);
          game->state = STATE_SHIFTING;
        } else {
          pause_game();
        }
      }
}

void shift_state(Game *game) {
  if (can_move_down(*game, game->shape->x, game->shape->y)) {
    clean_tetromino(*game->shape, game->shape->x, game->shape->y);
    game->shape->y++;
    print_tetromino(*game->shape, game->shape->x, game->shape->y);
    game->state = STATE_MOVE;
  } else {
    if (End_game(*game)) {
      game->state = STATE_GAMEOVER;
      TakeNewGameState(game);
    }
    else game->state = STATE_ATTACHING;
  }
  refresh();
}

void attach_state(Game *game) {
  lock_shape(game, game->shape->x, game->shape->y);
  game->shape->x = initial_X;
  game->shape->y = initial_Y;
  print_next_generation(*game->shape);
  take_random_shape(game);
  print_destroied_lines(*game);
  int lines = destroy_lines(game);
  switch (lines) {
    case 1:
      game->score += 100;
      break;
    case 2:
      game->score += 300;
      break;
    case 3:
      game->score += 700;
      break;
    case 4:
      game->score += 1500;
      break;
    default:
      game->score += 0;
      break;
  }
  print_field_again(*game);
  game->state = STATE_SPAWN;
  refresh();
}

void move_state(Game *game) {
  if (game->newAction) {
    switch (game->action) {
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
        hard_drop(*game, game->shape->x, &game->shape->y);
        refresh();
        break;
      case Start:
        if (game->pause == PAUSE) {
          game->pause = PLAY;
          TakeNewGameState(game);
        }
        break;
      case Pause:
        game->pause = PAUSE;
        game->newAction = false;
        TakeNewGameState(game);
        break;
      case Terminate:
        game->state = STATE_GAMEOVER;
        TakeNewGameState(game);
        break;
      default:
        break;
    }
  }
  game->newAction = false;
  unsigned long long now = current_millis();
  unsigned long long elapse = now - game->time;
  unsigned long long lvlSpeed = game->speed;

  if (game->pause == PLAY && elapse >= lvlSpeed) {
    game->state = STATE_SHIFTING;
    game->time = now;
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
  (void)hold;
  if (game->newAction == false) {
    game->newAction = true;
    game->action = action;
  }
}

unsigned long long current_millis() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long long)(tv.tv_sec) * 1000 + (tv.tv_usec / 1000);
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
  game->level = (int)(game->score / 600) + 1;

  game_info.level = game->level;
  game_info.field = game->field;
  game_info.next = game->next;
  game_info.score = game->score;
  game_info.high_score = game->high_score;
  game_info.pause = game->pause;
  game_info.speed = game->speed;

  return game_info;
}