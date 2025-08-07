#ifndef CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_TETRIS_BACKEND_H
#define CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_TETRIS_BACKEND_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../api/library_specifications.h"
#define HIGH_SCORE_T "terminal/hight_score.txt"

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int **block;
  int type;
  Position place;
  int size;
  int next;
} Block_t;

enum { I, O, T, R, L, Z, S };

int **create_matrix(int row, int column);
void remove_matrix(int **matrix, int row);
int create_block(Block_t *block);
void remove_block(Block_t *block);
int tetramino(Block_t *block);
int spawn(Block_t *block);
bool is_over(GameInfo_t *info);
bool can_rotate(GameInfo_t *info, Block_t *block);
bool can_move_down(GameInfo_t *info, Block_t *block);
bool can_move_left(GameInfo_t *info, Block_t *block);
bool can_move_right(GameInfo_t *info, Block_t *block);
void add_block_to_field(Block_t *block, GameInfo_t *info);
void delete_row_count_combo(GameInfo_t *info);
void move_down(Block_t *block, GameInfo_t *info);
void move_left(Block_t *block, GameInfo_t *info);
void move_right(Block_t *block, GameInfo_t *info);
void rotate_block(Block_t *block, GameInfo_t *info);
bool change_state(Block_t *block, GameInfo_t *info, UserAction_t *action);
void start(GameInfo_t *info, Block_t *block);
void read_from_file(GameInfo_t *info);
#endif  // CPP3_BRICKGAME_V2_0_1_SRC_BRICK_GAME_TETRIS_BACKEND_H
