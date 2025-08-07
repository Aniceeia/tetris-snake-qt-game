#include "frontend.h"
/**
 * @brief Draw the canvas for the menu screen.
 *
 * This function draws the canvas for the menu screen. The canvas is
 * a 20x40 grid of spaces. The top and bottom lines are filled with
 * spaces, and the left, right, and middle lines are filled with
 * vertical lines. The lines are colored blue, except for the top
 * and bottom lines which are colored white. The function also prints
 * the text "F8 - pause" and "ESC - exit" at the bottom of the screen.
 */
void DrawCanvas() {
  attron(COLOR_PAIR(4));
  mvprintw(0, 0, "                                   ");
  mvprintw(20, 0, "                                   ");
  int rows = 0;
  for (int i = 0; i <= HEIGHT; i++) {
    mvprintw(rows, 0, "  ");

    mvprintw(rows, 20, "  ");
    mvprintw(rows, 35, "  ");
    rows++;
  }
  attroff(COLOR_PAIR(4));
  mvprintw(18, 23, "F8 - pause");
  mvprintw(19, 23, "ESC - exit");
}

/**
 * @brief Draw the game field.
 *
 * This function draws the game field, score, high score, level and the pause
 * message. It also draws the next field and the field in the game window.
 *
 * @details The function takes a pointer to the GameInfo_t struct as an
 * argument. This struct contains the game state and the necessary information
 * for drawing. The function draws the game field, score, high score, level and
 * the pause message. It also draws the next field and the field in the game
 * window.
 */
void draw_field(GameInfo_t *info) {
  attron(COLOR_PAIR(1));
  mvprintw(1, 22, " Hight score ");
  if (info->high_score < 100)
    mvprintw(2, 22, "     %d       ", info->high_score);
  if (info->high_score >= 100)
    mvprintw(2, 22, "     %d     ", info->high_score);
  attroff(COLOR_PAIR(1));
  if (info->pause == 1) {
    attron(COLOR_PAIR(5));
    mvprintw(14, 22, "  P A U S E  ");
    attroff(COLOR_PAIR(5));
  } else {
    mvprintw(7, 22, "             ");
    mvprintw(8, 22, "             ");
    mvprintw(9, 22, "             ");
    mvprintw(10, 22, "             ");
    mvprintw(11, 22, "             ");
    mvprintw(14, 22, "             ");
  }
  mvprintw(4, 24, "Score:%d\n", info->score);
  mvprintw(5, 24, "Level:%d\n", info->level);
  attron(COLOR_PAIR(6));
  mvprintw(7, 22, "   N E X T   ");
  mvprintw(12, 22, "   N E X T   ");
  attroff(COLOR_PAIR(6));
  DrawCanvas();
  for (int i = 1; i < HEIGHT; i++) {
    for (int j = 1; j < WIDTH; j++) {
      if (info->field[i][j]) {
        attron(COLOR_PAIR(4));
        mvprintw(i, j * 2, "  ");
        attroff(COLOR_PAIR(4));
      } else {
        mvprintw(i, j * 2, "  ");
      }
    }
  }
}

/**
 * @brief Draws the block in the game window.
 *
 * This function draws the block in the game window using the colors
 * specified by the block's type. The block is drawn in the correct
 * position on the field, taking into account the block's position
 * and size.
 */
void draw_block(Block_t *block) {
  for (int i = 0; i < block->size; i++) {
    for (int j = 0; j < block->size; j++) {
      if (block->block[i][j]) {
        attron(COLOR_PAIR(6));
        mvprintw(block->place.y + i, (block->place.x + j) * 2, "  ");
        attroff(COLOR_PAIR(6));
      }
    }
  }
}

/**
 * @brief Draws the next block on the screen.
 *
 * This function calculates the size and shape of the next block
 * based on the block type and draws it on the screen in the
 * designated area. The block is represented by a 4x4 grid, and
 * the function uses ncurses functions to render it with the
 * appropriate color. The block's display position is adjusted
 * based on its type to ensure proper alignment.
 *
 * @param block Pointer to the block structure containing the
 * next block type and other relevant information.
 */

void draw_next_block(Block_t *block) {
  int size = 0;
  int next[4][4] = {0};
  if (block->next == I) {
    size = 4;
    next[1][0] = next[1][1] = next[1][2] = next[1][3] = 1;
  } else if (block->next == O) {
    size = 2;
    next[0][0] = next[0][1] = next[1][0] = next[1][1] = 1;
  } else if (block->next == T) {
    size = 3;
    next[0][0] = next[0][1] = next[0][2] = next[1][1] = 1;
  } else if (block->next == R) {
    size = 3;
    next[0][0] = next[1][0] = next[1][1] = next[1][2] = 1;
  } else if (block->next == L) {
    size = 3;
    next[0][2] = next[1][0] = next[1][1] = next[1][2] = 1;
  } else if (block->next == Z) {
    size = 3;
    next[0][0] = next[0][1] = next[1][1] = next[1][2] = 1;
  } else if (block->next == S) {
    size = 3;
    next[1][0] = next[1][1] = next[0][1] = next[0][2] = 1;
  }
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (next[i][j]) {
        int width = 16;
        int height = 1;
        if (block->next == I || block->next == T) {
          width = 15;
        }
        attron(COLOR_PAIR(4));
        mvprintw(i + HEIGHT / 2 - height, 2 * j + WIDTH + width, "  ");
        attroff(COLOR_PAIR(4));
      }
    }
  }
}

/**
 * @brief Update the screen with new block and game field positions.
 *
 * This function redraws the game field and current block on the screen.
 * It also draws the next block on the screen.
 * @param block Pointer to the current block.
 * @param info Pointer to the game information.
 */
void update_screen(Block_t *block, GameInfo_t *info) {
  draw_field(info);
  draw_block(block);
  draw_next_block(block);
  refresh();
}

/**
 * @brief Main function of Tetris game
 * @return 0 on success, non-zero value on error
 */
int tetris() {
  int over = 0;
  GameInfo_t info = {0, 0, 0, 0, 0, 200, 0};
  Block_t block = {0};
  UserAction_t action = Start;
  bool is_running = true;
  start(&info, &block);
  read_from_file(&info);
  while (is_running) {
    update_screen(&block, &info);
    timeout(info.speed);
    userInput(&action, true);
    is_running = change_state(&block, &info, &action);
    if (!info.pause) {
      move_down(&block, &info);
    }
    action = Start;
    if (is_over(&info)) {
      is_running = false;
      over = 1;
    }
  }
  remove_matrix(info.field, HEIGHT);
  remove_block(&block);

  return over;
}
