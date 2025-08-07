#include <gtest/gtest.h>

#include "../brick_game/snake/snakeController.h"
#include "../brick_game/snake/snakeModel.h"

// Model
TEST(model, testRandom) {
  s21::Model m;
  s21::Head fruit = m.Random(&fruit);
  EXPECT_FALSE(WIDTH == fruit.x || HEIGHT == fruit.y);
}

TEST(model, testCheckIsEqual) {
  s21::Model m;
  s21::Head fruit = {1, 1};
  std::vector<s21::Head> snake = {{1, 1}};
  EXPECT_TRUE(m.IsEqual(&fruit, &snake));
}

TEST(model, testGenerateApple) {
  s21::Model m;
  s21::Head oldApple = m.GetApple();
  m.GenerateApple();
  s21::Head newApple = m.GetApple();
  EXPECT_NE(newApple.x, oldApple.x);
  EXPECT_NE(newApple.y, oldApple.y);
}

TEST(model, testChangeHighScore) {
  s21::Model m;
  m.GetGamePtr()->score = 100;
  int newHighScore = m.ChangeHightScore();
  EXPECT_EQ(newHighScore, 100);

  m.GetGamePtr()->score = 50;
  newHighScore = m.ChangeHightScore();
  EXPECT_EQ(newHighScore, 100);
}

TEST(model, testReadWriteHighScore) {
  s21::Model m;
  m.GetGamePtr()->score = 100;
  m.ChangeHightScore();
  m.WriteHightScore();
  m.ReadHightScore();
  EXPECT_EQ(m.GetGamePtr()->high_score, 100);
}

TEST(model, testRemoveOldTail) {
  s21::Model m;
  m.RemoveOldTail();
  EXPECT_EQ(m.GetSnake().size(), 3);
}

TEST(model, testIsOver) {
  s21::Model m;
  s21::Head newPoint = {1, 1};
  EXPECT_FALSE(m.IsOver(newPoint));
}

TEST(model, testSnakeEatApple) {
  s21::Model m;
  int score = m.GetGamePtr()->score;
  s21::Head newPoint = m.GetApple();

  m.EatAppleCondition(newPoint);
  EXPECT_EQ(m.GetGamePtr()->score, score + 1);
}

TEST(model, testRotateHeadUp) {
  s21::Model m;
  UserAction_t action = Up;
  m.RotateHead(&action);
  EXPECT_EQ(m.GetSnake()[0].y, m.GetSnake()[1].y - 1);
}

TEST(model, testRotateHeadDown) {
  s21::Model m;
  UserAction_t action = Down;
  m.RotateHead(&action);
  EXPECT_EQ(m.GetSnake()[0].y, m.GetSnake()[1].y + 1);
}

TEST(model, testRotateHeadLeft) {
  s21::Model m;
  UserAction_t action = Left;
  m.RotateHead(&action);
  EXPECT_EQ(m.GetSnake()[0].x, m.GetSnake()[1].x - 1);
}

TEST(model, testRotateHeadRight) {
  s21::Model m;
  UserAction_t action = Right;
  m.RotateHead(&action);
  EXPECT_EQ(m.GetSnake()[1].x, m.GetSnake()[0].x + 1);
}

TEST(model, testSetSnakeHead) {
  s21::Model m;
  s21::Head newPoint = {1, 1};
  m.SetSnakeHead(newPoint);
  EXPECT_EQ(m.GetSnake()[0].x, newPoint.x);
  EXPECT_EQ(m.GetSnake()[0].y, newPoint.y);
}

TEST(model, testEatAppleCondition) {
  s21::Model m;
  s21::Head newPoint = m.GetApple();
  int score = m.GetGamePtr()->score;
  m.EatAppleCondition(newPoint);
  EXPECT_EQ(m.GetGamePtr()->score, score + 1);
}

TEST(model, testGetIsRunning) {
  s21::Model m;
  EXPECT_TRUE(m.IsRunning());
}

// Controller

TEST(controller, testChangeStateUp) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  UserAction_t action = Up;
  c.ChangeState(&action);
  c.GetSnake();

  EXPECT_EQ(c.GetSnake()[0].y, c.GetSnake()[1].y - 1);
}

TEST(controller, testChangeStateDown) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  UserAction_t action = Down;
  c.ChangeState(&action);
  c.GetSnake();

  EXPECT_EQ(c.GetSnake()[0].y, c.GetSnake()[1].y + 1);
}

TEST(controller, testChangeStateLeft) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  UserAction_t action = Left;
  c.ChangeState(&action);
  c.GetSnake();

  EXPECT_EQ(c.GetSnake()[0].x, c.GetSnake()[1].x - 1);
}

TEST(controller, testChangeStateRight) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  UserAction_t action = Right;
  c.ChangeState(&action);
  c.GetSnake();

  EXPECT_EQ(c.GetSnake()[1].x, c.GetSnake()[0].x + 1);
}

TEST(controller, testGetApple) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  EXPECT_EQ(c.GetApple().x, sn.GetApple().x);
  EXPECT_EQ(c.GetApple().y, sn.GetApple().y);
}

TEST(controller, testGetSnake) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  EXPECT_EQ(c.GetSnake()[0].x, sn.GetSnake()[0].x);
  EXPECT_EQ(c.GetSnake()[0].y, sn.GetSnake()[0].y);
}

TEST(controller, testIsRunning) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  EXPECT_TRUE(c.IsRunning());
}

TEST(controller, testGetGame) {
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  EXPECT_EQ(c.GetGame(), sn.GetGamePtr());
}

TEST(controller, testGetAction) {
  UserAction_t action = Start;
  s21::Model sn;
  s21::Controller c = s21::Controller(&sn);
  UserAction_t getAction = *c.GetAction();
  EXPECT_EQ(getAction, action);
}