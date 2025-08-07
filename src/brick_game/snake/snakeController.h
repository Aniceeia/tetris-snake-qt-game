#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKECONTROLLER_HPP
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKECONTROLLER_HPP

#include "snakeModel.h"

namespace s21 {
class Controller {
 public:
  Controller(s21::Model *m)
      : model_(m),
        game_pointer_(m ? m->GetGamePtr() : nullptr),
        is_running_(true) {}
  void ChangeState(UserAction_t *action_);
  Head GetApple() { return model_->GetApple(); }
  std::vector<s21::Head> GetSnake() { return model_->GetSnake(); }
  bool IsRunning() { return model_->IsRunning(); }
  GameInfo_t *GetGame() { return model_->GetGamePtr(); }
  UserAction_t *GetAction() { return &action_; }

 private:
  UserAction_t action_ = Start;
  Model *model_;
  GameInfo_t *game_pointer_;
  bool is_running_ = true;
};
}  // namespace s21

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKECONTROLLER_HPP