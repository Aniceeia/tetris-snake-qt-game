#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_API_LIBRARY_SPECIFICATIONS_H
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_API_LIBRARY_SPECIFICATIONS_H

#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>

#define WIDTH 10
#define HEIGHT 20

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

void userInput(UserAction_t *action, bool hold);

GameInfo_t updateCurrentState();

#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_API_LIBRARY_SPECIFICATIONS_H
