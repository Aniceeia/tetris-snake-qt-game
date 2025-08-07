#include "library_specifications.h"

/**
 * @brief Updates the UserAction_t structure according to the user's input.
 *
 * This function takes a pointer to a UserAction_t and a boolean as input.
 * If the boolean is true, the function waits for the user to press a key and
 * updates the UserAction_t accordingly. If the boolean is false, the function
 * does nothing. The function supports movement keys, a key for pausing the
 * game, and a key for terminating the game.
 *
 * @param action A pointer to a UserAction_t structure representing the action
 * to take.
 * @param hold A boolean indicating whether to wait for the user to press a key.
 */
void userInput(UserAction_t *action, bool hold) {
  if (hold) {
    switch (getch()) {
      case KEY_UP:
        *action = Up;
        break;
      case KEY_DOWN:
        *action = Down;
        break;
      case KEY_LEFT:
        *action = Left;
        break;
      case KEY_RIGHT:
        *action = Right;
        break;
      case KEY_ENTER:
        *action = Start;
        break;
      case 27:
        *action = Terminate;
        break;
      case KEY_F(8):
        *action = Pause;
        break;
      case ' ':
        *action = Action;
        break;
    }
  }
}

/**
 * @brief Returns the current state of the game.
 *
 * This function returns the current state of the game as a GameInfo_t
 * structure. The state is stored in a static variable, so it is initialized
 * only once.
 *
 * @return The current state of the game as a GameInfo_t structure.
 */
GameInfo_t updateCurrentState() {
  static GameInfo_t info;
  return info;
}
