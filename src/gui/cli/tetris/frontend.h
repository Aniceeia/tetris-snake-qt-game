#ifndef CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_TETRIS_FRONTEND_H
#define CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_TETRIS_FRONTEND_H

#include "../../../brick_game/tetris/backend.h"

void draw_field(GameInfo_t *info);
void draw_block(Block_t *block);
void draw_next_block(Block_t *block);
void update_screen(Block_t *block, GameInfo_t *info);
int tetris();

#endif //CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_TETRIS_FRONTEND_H
