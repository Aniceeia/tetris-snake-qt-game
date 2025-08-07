#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEVIEW_HPP
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEVIEW_HPP

#include "../../../brick_game/snake/snakeController.h"

namespace s21 {
class View {
 public:
  View(Controller *c)
      : controller_(c), game_contr_view_(c ? c->GetGame() : nullptr) {};
  void DrawGame();
  void ClearTrace();
  void DrawCanvas();
  int GoSnake();

 private:
  Controller *controller_;
  GameInfo_t *game_contr_view_;
};
}  // namespace s21

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEVIEW_HPP