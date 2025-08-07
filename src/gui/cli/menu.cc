#include "menu.h"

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
 * @brief Draw the end game window.
 *
 * The end game window is a modal window that is displayed when the game is
 * over. It contains a message indicating that the game is over and an exit
 * message with the ESC code.
 *
 * @details The window is drawn with the following text:
 *
 *     G A M E  O V E R
 *     ------------------
 *     exit. . . . . . . .ESC
 *
 * The window is drawn at the specified coordinates (8, 5).
 */
void DrawEndGame() {
  attron(COLOR_PAIR(1));
  mvprintw(8, 5, "     G A M E  O V E R     ");
  mvprintw(9, 5, "                          ");
  mvprintw(10, 5, "                          ");
  mvprintw(11, 5, "                          ");
  mvprintw(12, 5, " exit. . . . . . . . .ESC ");
  attroff(COLOR_PAIR(1));
  refresh();
}

/**
 * @brief Draw the choice panel.
 *
 * The choice panel is a modal window that is displayed when the game starts.
 * It contains a message indicating that the player must choose a game,
 * and the exit message with the ESC code.
 *
 * @details The window is drawn with the following text:
 *
 *     B R I C K  G A M E
 *     ------------------
 *     tetris. . . . . . . 'T'
 *     snake . . . . . . . 'S'
 *     exit. . . . . . . . .ESC
 *
 * The window is drawn at the specified coordinates (8, 5).
 */
void DrawChoicePanel() {
  attron(COLOR_PAIR(1));
  mvprintw(8, 5, "    B R I C K  G A M E    ");
  mvprintw(10, 5, " tetris. . . . . . . .'T' ");
  mvprintw(11, 5, " snake . . . . . . . .'S' ");
  mvprintw(12, 5, " exit. . . . . . . . .ESC ");
  attroff(COLOR_PAIR(1));
  refresh();
}

int main() {
  s21::Model sn;
  s21::Controller ct = s21::Controller(&sn);
  s21::View vi = s21::View(&ct);
  WIN_INIT(1);
  int ch;
  DrawCanvas();
  DrawChoicePanel();
  while ((ch = getch()) != 27) {
    if (ch == 't' || ch == 'T') {
      clear();
      tetris();
      DrawEndGame();
    }
    if (ch == 's' || ch == 'S') {
      clear();
      vi.GoSnake();
      DrawEndGame();
    }
  }
  endwin();
  return 0;
}
