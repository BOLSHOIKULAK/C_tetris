#include "../../brick_game/tetris/defines.h"
#include "../../brick_game/tetris/fsm.h"
#include "tetris_frontend.h"

static void game_loop() {
  time_t start_time = time(NULL);
  time_t pause_start_time = 0;
  int total_pause_time = 0;
  bool is_paused = false;
  while (true) {
    GameInfo_t game = updateCurrentState();
    if (game.pause == PAUSE && !is_paused) {
      pause_start_time = time(NULL);
      is_paused = true;
    }

    if (game.pause != PAUSE && is_paused) {
      total_pause_time += (int)(time(NULL) - pause_start_time);
      is_paused = false;
    }

    int elapsed = (int)(time(NULL) - start_time - total_pause_time);
    if (game.pause != PAUSE) draw_stats_box(game, elapsed);

    if (game.pause == EXIT) {
      clear();
      mvprintw(10, 40, "GAME OVER!");
      refresh();
      napms(1000);
      break;
    }
  }
}

int main(void) {
  WIN_INIT(50);
  print_rectangle();
  draw_next_box();
  refresh();
  game_loop();
  getch();
  endwin();
}
