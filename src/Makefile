CC = gcc
FLAG_ER = -Wall -Werror -Wextra -std=c11
COV_FLAGS = -fprofile-arcs -ftest-coverage

BUILD_DIR = build
BIN_DIR = bin

TETRIS_LIB_C = ./brick_game/tetris/fsm.c ./brick_game/tetris/backend.c
TETRIS_LIB_O = $(patsubst ./brick_game/tetris/%.c,$(BUILD_DIR)/%.o,$(TETRIS_LIB_C))
TETRIS_LIB_H = ./brick_game/tetris/fsm.h ./brick_game/tetris/tetris_backend.h ./brick_game/tetris/defines.h 

CLI_C = ./gui/cli/frontend.c ./gui/cli/tetris.c
CLI_H = ./gui/cli/tetris_frontend.h

TESTS_C = ./tests/test.c
FLAG_TESTS = -lcheck -lm -lpthread -lncurses

ifeq ($(shell uname),Darwin)
	OPEN_CMD=open
endif

ifeq ($(shell uname),Linux)
    FLAG_TESTS += -lrt -lsubunit
    OPEN_CMD = xdg-open
endif

all: install uninstall clean

# ----------------------
# Папки
# ----------------------
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# ----------------------
# Объектные файлы (с покрытием)
# ----------------------
$(BUILD_DIR)/%.o: ./brick_game/tetris/%.c | $(BUILD_DIR)
	$(CC) -c $(FLAG_ER) $(COV_FLAGS) -o $@ $<

# ----------------------
# Библиотека (с покрытием)
# ----------------------
$(BUILD_DIR)/tetris_lib.a: $(TETRIS_LIB_O)
	ar rcs $@ $^

all: clean install uninstall

# ----------------------
# Установка игры
# ----------------------
install: $(BUILD_DIR)/tetris_lib.a | $(BIN_DIR)
	$(CC) $(FLAG_ER) $(COV_FLAGS) -o $(BIN_DIR)/Tetris $(CLI_C) $(BUILD_DIR)/tetris_lib.a -lncurses
	./bin/Tetris

uninstall: clean
	-rm -f $(BIN_DIR)/Tetris
	-rm -rf $(BIN_DIR) 

# ----------------------
# Тесты
# ----------------------
test: clean $(BUILD_DIR)/tetris_lib.a | $(BUILD_DIR)
	$(CC) $(FLAG_ER) $(COV_FLAGS) -g $(TESTS_C) -o $(BUILD_DIR)/test $(BUILD_DIR)/tetris_lib.a $(FLAG_TESTS)
	./$(BUILD_DIR)/test
	-rm -rf max_score.txt

# ----------------------
# Отчёт покрытия
# ----------------------
gcov_report: clean $(BUILD_DIR)/tetris_lib.a
	$(CC) $(FLAG_ER) $(COV_FLAGS) -g $(TESTS_C) -o $(BUILD_DIR)/greport $(BUILD_DIR)/tetris_lib.a $(FLAG_TESTS)
	./$(BUILD_DIR)/greport
	lcov -t "tetris" -o $(BUILD_DIR)/tetris.info -c -d .
	genhtml -o ./report $(BUILD_DIR)/tetris.info --exclude "tests/*"
	-rm -rf max_score.txt
	$(OPEN_CMD) report/index.html

dvi:
	$(OPEN_CMD) documents/dvi.html

# ----------------------
# Чистка
# ----------------------
clean:
	-rm -rf *.html *.gcda *.gcno *.css *.gcov *.info *.out *.cfg *.txt *.o
	-rm -rf report
	-rm -rf $(BUILD_DIR)
	find . -type d -name '*.dSYM' -exec rm -r {} +

# ----------------------
# Стиль
# ----------------------
format:
	cp ../materials/linters/.clang-format ./
	clang-format -n gui/cli/* brick_game/tetris/* tests/*
	clang-format -i gui/cli/* brick_game/tetris/* tests/*
	rm -rf .clang-format

# ----------------------
# Архив
# ----------------------
dist:
	tar -czf tetris.install.tar.gz ./*
