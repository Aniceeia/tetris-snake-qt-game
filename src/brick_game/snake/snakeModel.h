#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEMODEL_HPP
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEMODEL_HPP

extern "C" {
#include "../api/library_specifications.h"
}
#include <fstream>
#include <vector>

namespace s21 {
struct Head {
  int x;
  int y;
};
class Model {
 public:
  Model();
  ~Model() {};
  // apple_
  Head Random(Head *apple_);
  bool IsEqual(Head *apple_, std::vector<Head> *snake_);
  void GenerateApple();
  // after game_ over
  int ChangeHightScore();
  void ReadHightScore();
  void WriteHightScore();
  // change direction
  void RotateHead(UserAction_t *action);
  bool IsOver(Head newPoint);
  // RotateHead
  void RemoveOldTail() { snake_.pop_back(); }
  void SetSnakeHead(s21::Head newPoint) {
    snake_.insert(snake_.begin(), newPoint);
  }
  void EatAppleCondition(Head newPoint);
  Head GetApple() { return apple_; }
  std::vector<Head> GetSnake() { return snake_; }
  GameInfo_t *GetGamePtr() { return &game_; }
  bool IsRunning() { return is_running_model_; }

 private:
  Head apple_;
  bool is_running_model_ = true;
  UserAction_t previous_action_ = Start;
  std::vector<Head> snake_ = {{0, 0}};
  GameInfo_t game_ = {0, 0, 0, 0, 0, 250, 0};
  GameInfo_t *game_pointer_ = GetGamePtr();
  const std::string highScoreFile = "terminal/snake_high.txt";
};
}  // namespace s21

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_SNAKE_SNAKEMODEL_HPP