CC = gcc
FLAG_ER = -Wall -Werror -Wextra -std=c11


TETRIS_LIB_C = ./brick_game/tetris/fsm.c ./brick_game/tetris/backend.c
TETRIS_LIB_O = $(BUILD_DIR)/fsm.o $(BUILD_DIR)/backend.o
TETRIS_LIB_H = ./brick_game/tetris/fsm.h ./brick_game/tetris/tetris_backend.h ./brick_game/tetris/defines.h 

CLI_C = ./gui/cli/frontend.c ./gui/cli/tetris.c
CLI_H = ./gui/cli/tetris_frontend.h

TESTS_C = ./tests/test.c
FLAG_TESTS = -lcheck

BUILD_DIR = build
BIN_DIR = bin

ifeq ($(shell uname),Darwin)
	OPEN_CMD=open
endif

ifeq ($(shell uname),Linux)
    FLAG_TESTS += -lsubunit -lm -lrt
    OPEN_CMD = xdg-open
    ADD_LDFLAGS = -lm -lsubunit
endif

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

all: clean uninstall install

install: tetris_lib.a | $(BIN_DIR)
	$(CC) $(FLAG_ER) -o $(BIN_DIR)/Tetris $(CLI_C) $(BUILD_DIR)/tetris_lib.a -lncurses
	make clean

uninstall:
	-rm -f $(BIN_DIR)/Tetris
	-rmdir $(BIN_DIR) 2>/dev/null || true

tetris_lib.a: $(TETRIS_LIB_O) | $(BUILD_DIR)
	ar rcs $(BUILD_DIR)/tetris_lib.a $(TETRIS_LIB_O)
	ranlib $(BUILD_DIR)/tetris_lib.a


$(BUILD_DIR)/%.o: ./brick_game/tetris/%.c | $(BUILD_DIR)
	$(CC) -c $(FLAG_ER) -o $@ $<

dist:
	tar -czf tetris.install.tar.gz ./* 

style_check:
	cp ../materials/linters/.clang-format ./
	clang-format -n gui/cli/* brick_game/tetris/* 
	clang-format -i gui/cli/* brick_game/tetris/*
	rm -rf .clang-format

clean:
	-rm -rf *.html *.gcda *.gcno *.css *.gcov *.info *.out *.cfg *.txt *.o
	-rm -rf $(BUILD_DIR)
	-rm -rf report
	find . -type d -name '*.dSYM' -exec rm -r {} +