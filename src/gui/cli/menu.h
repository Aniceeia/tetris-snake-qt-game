#ifndef CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_MENU_HPP
#define CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_MENU_HPP

#include "snake/snakeView.h"

extern "C" {
#include "tetris/frontend.h"
}

#include <math.h>
#include <ncurses.h>
#include <stdio.h>
#include <time.h>

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

#define WIN_INIT(delay)                       \
  {                                           \
    initscr();                                \
    srand(time(NULL));                        \
    start_color();                            \
    init_pair(1, COLOR_BLACK, COLOR_WHITE);   \
    init_pair(2, COLOR_BLACK, COLOR_GREEN);   \
    init_pair(3, COLOR_BLACK, COLOR_RED);     \
    init_pair(4, COLOR_BLACK, COLOR_BLUE);    \
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK); \
    init_pair(6, COLOR_BLACK, COLOR_CYAN);    \
    noecho();                                 \
    keypad(stdscr, TRUE);                     \
    curs_set(0);                              \
    timeout(delay);                           \
  }

void DrawEndGame();
void DrawCanvas();
#endif  // CPP3_BRICKGAME_V2_0_1_SRC_GUI_CLI_MENU_HPP