#include "snakeModel.h"

/**
 * @brief Constructs a Model object.
 *
 * @details Initializes the snake_ game_ model by reading the high score from a
 * file, setting the initial position of the snake_ in the center of the game_
 * field, and generating the first apple_.
 */

s21::Model::Model() {
  ReadHightScore();
  snake_ = {
      {WIDTH / 2, HEIGHT / 2},
      {WIDTH / 2 + 1, HEIGHT / 2},
      {WIDTH / 2 + 2, HEIGHT / 2},
      {WIDTH / 2 + 3, HEIGHT / 2},
  };
  GenerateApple();
};

/**
 * Generates a new random position for the apple_ within the game_ field.
 * The position is set to the provided apple_ pointer and returned.
 * The x-coordinate is in the range [1, WIDTH-1] and the y-coordinate
 * is in the range [1, HEIGHT-1].
 *
 * @param apple_ A pointer to the apple_'s current position.
 * @return The new randomly generated position for the apple_.
 */
s21::Head s21::Model::Random(s21::Head *apple_) {
  return *apple_ = {rand() % (WIDTH - 1) + 1, rand() % (HEIGHT - 1) + 1};
}

/**
 * Checks whether the apple_'s position is equal to any of the snake_'s body
 * parts.
 *
 * @param apple_ A pointer to the apple_'s current position.
 * @param snake_ A pointer to the snake_'s body parts.
 * @return true if the apple_ is equal to any of the snake_'s body parts, false
 * otherwise.
 */
bool s21::Model::IsEqual(s21::Head *apple_, std::vector<s21::Head> *snake_) {
  bool equal = false;
  for (const auto &part : *snake_) {
    if (part.x == apple_->x && part.y == apple_->y) {
      equal = true;
    }
  }
  return equal;
}

/**
 * Generates a new random position for the apple_ within the game_ field.
 * The position is set to the Model's apple_ member and returned.
 * The x-coordinate is in the range [1, WIDTH-1] and the y-coordinate
 * is in the range [1, HEIGHT-1].
 * The function ensures that the apple_ is not equal to any of the snake_'s body
 * parts.
 *
 */
void s21::Model::GenerateApple() {
  apple_ = Random(&apple_);
  while (IsEqual(&apple_, &snake_)) {
    apple_ = Random(&apple_);
  }
}

/**
 * Updates the high score if the current score is higher and returns the high
 * score. The high score is stored in the game_pointer_ member of the class.
 *
 * @return The current high score.
 */
int s21::Model::ChangeHightScore() {
  if (game_pointer_->score > game_pointer_->high_score) {
    game_pointer_->high_score = game_pointer_->score;
  }
  return game_pointer_->high_score;
}

/**
 * Reads the current high score from a file and stores it in the game_pointer_
 * member of the class. The file path is defined by the highScoreFile constant.
 * If the file does not exist or the read operation fails, the high score
 * remains unchanged.
 */
void s21::Model::ReadHightScore() {
  std::ifstream File(highScoreFile, std::ios_base::binary);
  if (File) {
    File.read(reinterpret_cast<char *>(&(game_pointer_->high_score)),
              sizeof(game_pointer_->high_score));
    File.close();
  }
}

/**
 * Writes the current high score to a file.
 * The file path is defined by the highScoreFile constant.
 * If the file does not exist or the write operation fails, the high score
 * remains unchanged.
 */
void s21::Model::WriteHightScore() {
  std::ofstream File(highScoreFile, std::ios_base::binary);
  if (File) {
    File.write(reinterpret_cast<const char *>(&(game_.high_score)),
               sizeof(game_.high_score));
    File.close();
  }
}

/**
 * Checks if the game_ is over.
 * The game_ is over if the snake_'s head collides with any part of its body
 * or if the snake_'s head hits the edge of the playing field.
 * If the game_ is over, the high score is updated if the current score is
 * higher.
 *
 * @param newPoint The current position of the snake_'s head.
 * @return true if the game_ is over, false otherwise.
 */
bool s21::Model::IsOver(s21::Head newPoint) {
  bool over = false;
  for (const auto &part : snake_) {
    if (part.x == newPoint.x && part.y == newPoint.y) {
      game_pointer_->high_score = ChangeHightScore();
      WriteHightScore();
      over = true;
    }
  }
  if (snake_[0].x == 0 || snake_[0].y == 0 || snake_[0].x == WIDTH ||
      snake_[0].y == HEIGHT) {
    game_pointer_->high_score = ChangeHightScore();
    WriteHightScore();
    over = true;
  }
  return over;
}

/**
 * If the snake_'s head collides with an apple_, the snake_ eats the apple_.
 * When the snake_ eats an apple_, the snake_'s length increases by one and the
 * game_ score increases by one. The level of the game_ increases by one each
 * time the snake_ scores five points. The game_ speed increases by 20
 * milliseconds each time the snake_ scores five points. If the snake_ does not
 * collide with an apple_, the snake_'s tail is removed.
 */
void s21::Model::EatAppleCondition(s21::Head newPoint) {
  if (newPoint.x == apple_.x && newPoint.y == apple_.y) {
    game_pointer_->score += 1;
    if (game_pointer_->score % 5 == 0) {
      game_pointer_->level += 1;
      game_pointer_->speed -= 20;
    }
    GenerateApple();
  } else {
    RemoveOldTail();
  }
}

/**
 * @brief Rotates the snake_'s head based on the given user action.
 *
 * @details This function updates the snake_'s head position in the direction
 * specified by the user action, unless the action is opposite to the
 * previous_action_ direction, in which case the snake_ continues in its current
 * direction. The function checks if the new head position results in a game_
 * over condition or an apple_ being eaten. If the snake_'s head collides with
 * its body or the boundary, the game_ ends. If the snake_ eats an apple_, its
 * length increases, and the game_ score is updated.
 *
 * @param[in] action A pointer to a UserAction_t representing the direction
 * to move the snake_'s head.
 */

void s21::Model::RotateHead(UserAction_t *action) {
  Head newPoint = snake_.front();
  if (*action == Up && previous_action_ != Down) {
    newPoint.y--;
  } else if (*action == Down && previous_action_ != Up) {
    newPoint.y++;
  } else if (*action == Left && previous_action_ != Right) {
    newPoint.x--;
  } else if (*action == Right && previous_action_ != Left) {
    newPoint.x++;
  } else {
    *action = previous_action_;
    return;
  }
  previous_action_ = *action;
  if (!IsOver(newPoint)) {
    SetSnakeHead(newPoint);
    EatAppleCondition(newPoint);
  } else {
    is_running_model_ = false;
  }
}