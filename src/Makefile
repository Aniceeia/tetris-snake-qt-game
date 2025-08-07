CC = gcc -std=c11
CPP = gcc -std=c++17
PP = -lstdc++
CFLAGS = -Wall -Werror -Wextra -pedantic
LFLAGS = -lm -lncurses

DIRECTORY = terminal desktop doxygen report 
FILE = tests/*.html brick_game/snake/*.html *.a *.o *.png *.css *.html *.txt *gcda *gcno 
ARCHIVE = BrickGame-2.0.tar.gz 

LCOV = --output-file  report/test.info --no-external --ignore-errors inconsistent,inconsistent
OPEN = open ./report/coverage/index.html

CLI = cli
CPP_SNAKE_MENU = ../gui/cli/menu.cc ../gui/cli/snake/snakeView.cc ../*.o
ALL_LIBS =  ../snake.a ../tetris.a ../library.a

TOUT = testSnake
TFLAGS = -lgtest_main -lgtest

OS := $(shell uname -s)

ifeq ($(OS), Linux)
    TFLAGS = -L/usr/local/lib -lgtest_main -lgtest -lsubunit -lm -pthread -lrt
	LCOV = --output-file  report/test.info --no-external
	OPEN = xdg-open ./report/coverage/index.html
else
    TFLAGS = -L/usr/local/lib -lgtest_main -lgtest -lm -pthread
	LCOV = --output-file  report/test.info --no-external --ignore-errors inconsistent,inconsistent
	OPEN = open ./report/coverage/index.html
endif


all: clean install

install: clean cli desktop

uninstall:
	@(rm -rf desktop terminal)

clean:
	@(rm -rf $(DIRECTORY) $(FILE) $(ARCHIVE) $(CLI) $(TOUT))

dvi:
	@(doxygen)
	@(open doxygen/html/index.html)

dist:
	@(mkdir BrickGame-2.0)
	@(cp -r ./Makefile ./tests ./gui ./brick_game ./Doxyfile BrickGame-2.0)
	@(tar -czf BrickGame-2.0.tar.gz BrickGame-2.0/)
	@(rm -rf BrickGame-2.0)

test: clean snake.a
	@($(CPP) $(CFLAGS) $(TFLAGS) $(PP) --coverage tests/snakeTests.cc snake.a library.a $(LFLAGS) -o $(TOUT))
	@(./$(TOUT))
	
library.a:
	@($(CC) $(CFLAGS) -c brick_game/api/library_specifications.c)
	@(ar rc library.a *.o)
	@(rm -rf *.o)

tetris.a: library.a
	@($(CC) $(CFLAGS) -c brick_game/tetris/*.c)
	@(ar rc tetris.a *.o)
	@(rm -rf *.o)

snake.a: library.a
	@($(CPP) $(CFLAGS) $(PP) -c brick_game/snake/*.cc)
	@(ar rc snake.a *.o)
	@(rm -rf *.o)

#консоль
cli: clean tetris.a snake.a
	@(mkdir terminal)
	@(cd terminal && touch snake_high.txt tetris_high.txt)
	@($(CC) $(CFLAGS) -c gui/cli/tetris/frontend.c)
	@(cd terminal && $(CPP) $(CFLAGS) -g $(CPP_SNAKE_MENU) $(LFLAGS) $(ALL_LIBS) $(PP) -o $(CLI))
	@(rm -rf ../*.o *.o *.a)

#дисктоп
desktop: clean
	@(mkdir desktop)
	@(cd desktop && touch snake_high.txt tetris_high.txt)
	@(cd desktop && qmake ../gui/desktop/Sources/BrickGame.pro)
	@(cd desktop && make > /dev/null)
	@(cd desktop && rm -rf *.o .qmake.stash *.h *.cc Makefile)

#дополнения
clang:
	@(clang-format -i gui/desktop/Sources/*.cc gui/desktop/Sources/*.h)
	@(clang-format -i brick_game/tetris/*.c brick_game/tetris/*.h)
	@(clang-format -i brick_game/snake/*.cc brick_game/snake/*.h)
	@(clang-format -i brick_game/api/*.c brick_game/api/*.h)
	@(clang-format -i gui/cli/snake/*.cc gui/cli/snake/*.h)
	@(clang-format -i gui/cli/tetris/*.c gui/cli/snake/*.h)
	@(clang-format -i gui/cli/*.cc gui/cli/*.h)
	@(clang-format -i tests/*.cc)
	
gcov_report: clean test
	@(mkdir -p report)
	@(lcov --capture  --directory . $(LCOV))
	@(lcov --list report/test.info )
	@(genhtml report/test.info -o report/coverage)
	@($(OPEN))
	@(rm -rf test.info *.gcda *.gcno)

valgrind: test
	valgrind --leak-check=full --track-origins=yes --show-leak-kinds=all -s ./$(TOUT)
