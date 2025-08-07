#include "snakeController.h"

/**
 * @brief Changes the state of the game according to the given user action_.
 *
 * @details This function takes a pointer to a UserAction_t as input and changes
 * the state of the game accordingly. The possible actions are Up, Down, Left,
 * Right to change the direction of the model_, Start to start the game,
 * Terminate to end the game, Pause to pause the game, and Action to take a
 * specific action_ in the game. If the given action_ is not one of the above,
 * the function does nothing.
 *
 * @param[in] action_ A pointer to a UserAction_t representing the action_ to
 * take.
 */
void s21::Controller::ChangeState(UserAction_t *action_) {
  if (*action_ == Up || *action_ == Down || *action_ == Left ||
      *action_ == Right) {
    model_->RotateHead(action_);
  }
  if (*action_ == Start) {
    game_pointer_->pause = 0;
  }
  if (*action_ == Terminate) {
    is_running_ = false;
  }
  if (*action_ == Pause) {
    game_pointer_->pause = !game_pointer_->pause;
  }
  if (*action_ == Action) {
    game_pointer_->pause = 0;
  }
}
