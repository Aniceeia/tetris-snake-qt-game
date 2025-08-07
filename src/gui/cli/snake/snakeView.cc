#include "snakeView.h"

/**
 * @brief Function draws the game interface
 *
 * @details This function draws the game field, scores, levels and the snake
 * itself. It also draws the red apple on the field.
 *
 * @return void
 */
void s21::View::DrawGame() {
  std::vector<s21::Head> snake = controller_->GetSnake();
  attron(COLOR_PAIR(1));
  mvprintw(1, 22, " Hight score ");
  mvprintw(2, 22, "     %d       ", game_contr_view_->high_score);
  attroff(COLOR_PAIR(1));
  mvprintw(4, 24, "Score: %d\n", game_contr_view_->score);
  mvprintw(5, 24, "Level: %d\n", game_contr_view_->level);
  DrawCanvas();
  mvprintw(snake.back().y, 2 * snake.back().x, "  ");
  attron(COLOR_PAIR(2));
  for (int i = 0; i < (int)snake.size(); i++) {
    mvprintw(snake[i].y, 2 * snake[i].x, "  ");
  }
  attroff(COLOR_PAIR(2));
  attron(COLOR_PAIR(3));
  s21::Head applePlace = controller_->GetApple();
  mvprintw(applePlace.y, 2 * applePlace.x, "  ");
  attroff(COLOR_PAIR(3));
  refresh();
}

/**
 * @brief Draw the canvas for the Snake game.
 *
 * This function draws the canvas for the Snake game. The canvas is a
 * 20x40 grid of spaces. The top and bottom lines are filled with
 * spaces, and the left, right, and middle lines are filled with
 * vertical lines. The lines are colored blue, except for the top
 * and bottom lines which are colored white. The function also prints
 * the text "F8 - pause" and "ESC - exit" at the bottom of the screen.
 */
void s21::View::DrawCanvas() {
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
  mvprintw(14, 23, "choose  ");
  mvprintw(15, 23, "direction ");
  mvprintw(18, 23, "F8 - pause");
  mvprintw(19, 23, "ESC - exit");
}

/**
 * @brief Clear the snake's trail.
 *
 * This function clears the snake's trail by overwriting each cell
 * of the game field with a space. The function is called when the
 * snake moves to a new position.
 *
 * The function iterates over each cell of the game field and prints
 * a space at its coordinates. The function is used to clear the
 * snake's trail, so it is called after each move of the snake.
 */
void s21::View::ClearTrace() {
  for (int i = 1; i < HEIGHT; i++) {
    for (int j = 1; j < WIDTH; j++) {
      mvprintw(i, 2 * j, "  ");
    }
  }
}
/**
 * @brief Executes the main game loop for the Snake game.
 *
 * @details This function continuously runs the game loop while the game is
 * active. It updates the game state by drawing the current game frame,
 * processing user input, and changing the game's state accordingly. The
 * function returns an integer indicating whether the game has ended due to the
 * snake hitting a boundary or itself.
 *
 * @return int Returns 0 if the game is running, and 1 if the game is over.
 */

int s21::View::GoSnake() {
  int over = 0;
  UserAction_t action = Start;
  while (controller_->IsRunning()) {
    DrawGame();
    userInput(&action, true);
    controller_->ChangeState(&action);
    ClearTrace();
    timeout(controller_->GetGame()->speed);
  }
  if (!controller_->IsRunning()) {
    over = 1;
  }
  return over;
}
