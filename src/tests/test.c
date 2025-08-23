#include <check.h>
#include <unistd.h>
#include "../brick_game/tetris/tetris_backend.h" 
#include "../brick_game/tetris/fsm.h" 
#include "../brick_game/tetris/defines.h" 

// ====== Тесты для get_next_Tetromino ======

START_TEST(test_get_next_Tetromino_all_indices)
{
    int next_matrix[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}
};
    for (int i = 0; i < 7; i++) {
        Tetromino shape = {0};
        shape.index_next_figure = i;

        Tetromino next = get_next_Tetromino(shape);

        // Проверяем центр
        ck_assert_int_eq(next.center_x, 1);
        ck_assert_int_eq(next.center_y, 1);

        // Проверяем матрицу
        for (int y = 0; y < 4; y++)
            for (int x = 0; x < 4; x++)
                ck_assert_int_eq(next.matrix[y][x], next_matrix[i][y][x]);
    }
}
END_TEST

Suite *tetromino_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("Tetromino");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_get_next_Tetromino_all_indices);
    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для take_random_shape ======

START_TEST(test_take_random_shape_once)
{
    int next_matrix[7][4][4] = {
    {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
    {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},
    {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}
};
    Game game = {0};
    Tetromino shape_data = {0};
    game.shape = &shape_data;
    stats_init(&game);
    take_random_shape(&game);

    ck_assert_int_ge(game.shape->index, 0);
    ck_assert_int_le(game.shape->index, 6);
    ck_assert_int_ge(game.shape->index_next_figure, 0);
    ck_assert_int_le(game.shape->index_next_figure, 6);
    ck_assert_int_ne(game.shape->index, game.shape->index_next_figure);
    ck_assert_int_eq(game.shape->center_x, 1);
    ck_assert_int_eq(game.shape->center_y, 1);

    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 4; x++) {
            ck_assert_int_eq(game.shape->matrix[y][x],
                             next_matrix[game.shape->index][y][x]);
            ck_assert_int_eq(game.next[y][x],
                             next_matrix[game.shape->index_next_figure][y][x]);
        }
    free_field(&game);
}
END_TEST

START_TEST(test_take_random_shape_multiple)
{
    Game game = {0};
    Tetromino shape_data = {0};
    game.shape = &shape_data;
    stats_init(&game);

    for (int i = 0; i < 10; i++) {

        take_random_shape(&game);

        ck_assert_int_ge(game.shape->index, 0);
        ck_assert_int_le(game.shape->index, 6);
        ck_assert_int_ge(game.shape->index_next_figure, 0);
        ck_assert_int_le(game.shape->index_next_figure, 6);
        ck_assert_int_eq(game.shape->center_x, 1);
        ck_assert_int_eq(game.shape->center_y, 1);
    }
    free_field(&game);
}
END_TEST

Suite *random_shape_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("RandomShape");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_take_random_shape_once);
    tcase_add_test(tc_core, test_take_random_shape_multiple);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для can_move_right ======

START_TEST(test_can_move_right_free)
{
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[1][1] = 1;  // маленький блок в центре
    Game game = {0};
    game.shape = &shape;

    // копируем поле в game.field
    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = 4, Y = 4;
    ck_assert_int_eq(can_move_right(game, X, Y), 1); // свободно
}
END_TEST

START_TEST(test_can_move_right_edge)
{
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[0][3] = 1; // блок справа фигуры
    Game game = {0};
    game.shape = &shape;

    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = WIDTH - 4 + FIELD_X_OFFSET; // фигура у правой границы
    int Y = 0;
    ck_assert_int_eq(can_move_right(game, X, Y), 0); // не может двигаться
}
END_TEST

START_TEST(test_can_move_right_blocked)
{
    int field[HEIGHT][WIDTH] = {{0}};
    field[5][5] = 1;
    
    Tetromino shape = {0};
    shape.matrix[1][1] = 1; 

    Game game = {0};
    game.shape = &shape;

    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = 4 + FIELD_X_OFFSET - 1;
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_right(game, X, Y), 0);
}
END_TEST

Suite *can_move_right_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("can_move_right");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_can_move_right_free);
    tcase_add_test(tc_core, test_can_move_right_edge);
    tcase_add_test(tc_core, test_can_move_right_blocked);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для can_move_left ======

START_TEST(test_can_move_left_free)
{
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[1][1] = 1;
    Game game = {0};
    game.shape = &shape;

    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = 5 + FIELD_X_OFFSET; 
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_left(game, X, Y), 1); // путь свободен
}
END_TEST

START_TEST(test_can_move_left_blocked)
{
    int field[HEIGHT][WIDTH] = {{0}};
    field[5][5] = 1; // блок слева
    Tetromino shape = {0};
    shape.matrix[1][1] = 1;
    Game game = {0};
    game.shape = &shape;

    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = 6 + FIELD_X_OFFSET - 1; // фигура справа от блока
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_left(game, X, Y), 0); // блок мешает слева
}
END_TEST

START_TEST(test_can_move_left_at_border)
{
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[1][1] = 1;
    Game game = {0};
    game.shape = &shape;

    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;

    int X = FIELD_X_OFFSET - 1; // фигура у левой границы
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_left(game, X, Y), 0); // граница мешает
}
END_TEST

Suite *can_move_left_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("can_move_left");
    tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_can_move_left_free);
    tcase_add_test(tc_core, test_can_move_left_at_border);
    tcase_add_test(tc_core, test_can_move_left_blocked);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для can_move_down ======

// Фигура может падать вниз — пусто под ней
START_TEST(test_can_move_down_empty) {
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[1][1] = 1;

    Game game = {0};
    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;
    game.shape = &shape;

    int X = 4 + FIELD_X_OFFSET;
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_down(game, X, Y), 1);
}
END_TEST

// Фигура упирается в дно поля
START_TEST(test_can_move_down_bottom) {
    int field[HEIGHT][WIDTH] = {{0}};
    Tetromino shape = {0};
    shape.matrix[3][1] = 1;

    Game game = {0};
    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;
    game.shape = &shape;

    int X = 4 + FIELD_X_OFFSET;
    int Y = HEIGHT - 4 + FIELD_Y_OFFSET;  // фигура почти внизу

    ck_assert_int_eq(can_move_down(game, X, Y), 0);
}
END_TEST

// Под фигурой блок
START_TEST(test_can_move_down_blocked) {
    int field[HEIGHT][WIDTH] = {{0}};
    field[5][5] = 1; // блок под фигурой

    Tetromino shape = {0};
    shape.matrix[0][0] = 1;

    Game game = {0};
    int *field_ptrs[HEIGHT];
    for (int i = 0; i < HEIGHT; i++) field_ptrs[i] = field[i];
    game.field = field_ptrs;
    game.shape = &shape;

    int X = 5 + FIELD_X_OFFSET;
    int Y = 4 + FIELD_Y_OFFSET;

    ck_assert_int_eq(can_move_down(game, X, Y), 0);
}
END_TEST

Suite *down_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("CanMoveDown");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_can_move_down_empty);
    tcase_add_test(tc_core, test_can_move_down_bottom);
    tcase_add_test(tc_core, test_can_move_down_blocked);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для lock_shape ======

START_TEST(test_lock_shape_O) {
    Game game = {0};
    stats_init(&game);  // game.shape выделяется внутри

    Tetromino t = {0};
    // Квадрат O
    t.matrix[0][0] = 1;
    t.matrix[0][1] = 1;
    t.matrix[1][0] = 1;
    t.matrix[1][1] = 1;

    // Копируем содержимое t в game.shape
    *game.shape = t;

    int X = FIELD_X_OFFSET;
    int Y = FIELD_Y_OFFSET;

    lock_shape(&game, X, Y);

    ck_assert_int_eq(game.field[0][0], 1);
    ck_assert_int_eq(game.field[0][1], 1);
    ck_assert_int_eq(game.field[1][0], 1);
    ck_assert_int_eq(game.field[1][1], 1);

    free_field(&game);
}
END_TEST

START_TEST(test_lock_shape_out_of_bounds) {
    Game game = {0};
    stats_init(&game);

    Tetromino t = {0};
    t.matrix[0][0] = 1;

    // Копируем содержимое t в game.shape
    *game.shape = t;

    int X = FIELD_X_OFFSET + WIDTH + 1;  // заведомо за границей
    int Y = FIELD_Y_OFFSET;

    lock_shape(&game, X, Y);

    // Поле должно остаться пустым
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            ck_assert_int_eq(game.field[i][j], 0);
        }
    }

    free_field(&game);
}
END_TEST

START_TEST(test_lock_shape_bottom) {
    Game game = {0};
    stats_init(&game);

    Tetromino t = {0};
    t.matrix[0][0] = 1;

    // Копируем содержимое t в game.shape
    *game.shape = t;

    int X = FIELD_X_OFFSET;
    int Y = FIELD_Y_OFFSET + HEIGHT - 1;  // нижняя строка

    lock_shape(&game, X, Y);

    ck_assert_int_eq(game.field[HEIGHT - 1][0], 1);

    free_field(&game);
}
END_TEST

// ===== Универсальный тест для всех фигур =====

void fill_tetromino(Tetromino *t, int type) {
    memset(t->matrix, 0, sizeof(t->matrix));
    switch (type) {
        case 0: // I
            for (int j = 0; j < 4; j++) t->matrix[1][j] = 1;
            break;
        case 1: // O
            t->matrix[0][0] = t->matrix[0][1] = 1;
            t->matrix[1][0] = t->matrix[1][1] = 1;
            break;
        case 2: // T
            for (int j = 0; j < 3; j++) t->matrix[0][j] = 1;
            t->matrix[1][1] = 1;
            break;
        case 3: // L
            for (int i = 0; i < 3; i++) t->matrix[i][0] = 1;
            t->matrix[2][1] = 1;
            break;
        case 4: // J
            for (int i = 0; i < 3; i++) t->matrix[i][1] = 1;
            t->matrix[2][0] = 1;
            break;
        case 5: // S
            t->matrix[0][1] = t->matrix[0][2] = 1;
            t->matrix[1][0] = t->matrix[1][1] = 1;
            break;
        case 6: // Z
            t->matrix[0][0] = t->matrix[0][1] = 1;
            t->matrix[1][1] = t->matrix[1][2] = 1;
            break;
    }
}

START_TEST(test_lock_shape_all_figures) {
        for (int type = 0; type < 7; type++) {
            Game game = {0};
            stats_init(&game);

            Tetromino t = {0};
            fill_tetromino(&t, type);
            *game.shape = t;  // копируем фигуру в game.shape

            int X = FIELD_X_OFFSET;
            int Y = FIELD_Y_OFFSET;

            lock_shape(&game, X, Y);

            // сверяем field с матрицей фигуры
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    int fy = Y + i - FIELD_Y_OFFSET;
                    int fx = X + j - FIELD_X_OFFSET;
                    if (fy >= 0 && fy < HEIGHT && fx >= 0 && fx < WIDTH) {
                        ck_assert_int_eq(game.field[fy][fx], t.matrix[i][j]);
                    }
                }
            }

            free_field(&game);
        }
    }
END_TEST

Suite *lock_shape_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("lock_shape");
    tc_core = tcase_create("core");

    // Индивидуальные тесты
    tcase_add_test(tc_core, test_lock_shape_O);
    tcase_add_test(tc_core, test_lock_shape_out_of_bounds);
    tcase_add_test(tc_core, test_lock_shape_bottom);

    // Общий тест
    tcase_add_test(tc_core, test_lock_shape_all_figures);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для copy_shape ======

START_TEST(test_copy_shape_simple) {
    Tetromino t = {0};
    int src[4][4] = {
        {1,0,0,0},
        {0,1,0,0},
        {0,0,1,0},
        {0,0,0,1}
    };

    copy_shape(&t, src);

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            ck_assert_int_eq(t.matrix[i][j], src[i][j]);
}
END_TEST

START_TEST(test_copy_shape_all_zeros) {
    Tetromino t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t.matrix[i][j] = 1; // изначально заполняем единицами

    int src[4][4] = {{0}};
    copy_shape(&t, src);

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            ck_assert_int_eq(t.matrix[i][j], 0);
}
END_TEST

Suite *copy_shape_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("CopyShape");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_copy_shape_simple);
    tcase_add_test(tc_core, test_copy_shape_all_zeros);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для rebound ======

// вспомогательная проверка
static void test_rebound_for_type(int type, int start_x, int start_y) {
    Game game = {0};
    stats_init(&game);

    Tetromino t;
    fill_tetromino(&t, type);

    int X = start_x;
    int Y = start_y;

    rebound((const int (*)[4])t.matrix, &X, &Y);

    int was_outside = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (t.matrix[i][j]) {
                int fx0 = start_x + j - FIELD_X_OFFSET;
                int fy0 = start_y + i - FIELD_Y_OFFSET;
                if (fx0 < 0 || fx0 >= WIDTH || fy0 < 0) {
                    was_outside = 1;
                }
            }
        }
    }
    if (was_outside) {
        ck_assert_msg(X != start_x || Y != start_y,
                    "rebound должен изменить X или Y (type=%d, start_x=%d, start_y=%d)",
                    type, start_x, start_y);
    }

    free_field(&game);
}

START_TEST(test_rebound_shift_left_when_out_of_bounds) {
    int tmp[4][4] = {0};

    // Единичка в правом нижнем углу фигуры
    tmp[0][3] = 1;

    int X = WIDTH + FIELD_X_OFFSET;  // специально за границей
    int Y = FIELD_Y_OFFSET;          // нормальная позиция по Y

    rebound(tmp, &X, &Y);

    // После rebound фигура должна вернуться в поле
    ck_assert_msg(X < WIDTH + FIELD_X_OFFSET,
                  "X должно было уменьшиться, но осталось %d", X);
}
END_TEST


START_TEST(test_rebound_all_figures) {
    for (int type = 0; type < 7; type++) {
        // фигура уехала сильно влево и вверх
        test_rebound_for_type(type, -5, -3);
        // фигура уехала сильно вправо
        test_rebound_for_type(type, WIDTH + 5, 0);
        // фигура уехала сильно вверх
        test_rebound_for_type(type, 0, -10);
        // фигура в допустимой позиции (тут X,Y меняться не должны)
        test_rebound_for_type(type, FIELD_X_OFFSET, FIELD_Y_OFFSET);
    }
}
END_TEST

Suite *rebound_suite(void) {
    Suite *s = suite_create("rebound");
    TCase *tc = tcase_create("core");

    tcase_add_test(tc, test_rebound_shift_left_when_out_of_bounds);
    tcase_add_test(tc, test_rebound_all_figures);


    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для can_turn ======

START_TEST(test_can_turn_blocked_by_index) {
    Game game;
    stats_init(&game);

    // фигура с index == 3 -> поворот запрещён
    game.shape->index = 3;
    int tmp[4][4] = {{0}};
    int X = 5, Y = 5;

    int res = can_turn(game, tmp, &X, &Y);
    ck_assert_int_eq(res, 0);

    free_field(&game);
}
END_TEST

START_TEST(test_can_turn_free_space) {
    Game game;
    stats_init(&game);

    game.shape->index = 0; // можно крутить
    int tmp[4][4] = {
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0}
    };
    int X = FIELD_X_OFFSET + 3;
    int Y = FIELD_Y_OFFSET + 3;

    int res = can_turn(game, tmp, &X, &Y);
    ck_assert_int_eq(res, 1);

    free_field(&game);
}
END_TEST

START_TEST(test_can_turn_collision_with_field) {
    Game game = {0};
    stats_init(&game);

    // Ставим в поле занятое место
    int collision_x = 5;
    int collision_y = 5;
    game.field[collision_y][collision_x] = 1;

    // Подготовим фигуру tmp (единичка в левом верхнем углу)
    int tmp[4][4] = {0};
    tmp[0][0] = 1;

    int X = collision_x + FIELD_X_OFFSET;
    int Y = collision_y + FIELD_Y_OFFSET;

    int res = can_turn(game, tmp, &X, &Y);

    ck_assert_int_eq(res, 0); // ожидание: нельзя повернуть

    free_field(&game);
}
END_TEST

START_TEST(test_can_turn_out_of_bounds) {
    Game game;
    stats_init(&game);

    game.shape->index = 0;
    int tmp[4][4] = {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 0, 0, 0}
    };
    int X = FIELD_X_OFFSET + 0;
    int Y = HEIGHT - 1; // фигура выйдет за пределы

    int res = can_turn(game, tmp, &X, &Y);
    ck_assert_int_eq(res, 0);

    free_field(&game);
}
END_TEST

Suite *can_turn_suite(void) {
    Suite *s;
    TCase *tc;

    s = suite_create("can_turn");
    tc = tcase_create("Core");

    tcase_add_test(tc, test_can_turn_blocked_by_index);
    tcase_add_test(tc, test_can_turn_free_space);
    tcase_add_test(tc, test_can_turn_collision_with_field);
    tcase_add_test(tc, test_can_turn_out_of_bounds);

    suite_add_tcase(s, tc);
    return s;
}


// ====== Тесты для hard_drop ======

START_TEST(test_hard_drop_on_block)
{
    Game game = {0};
    stats_init(&game);

    Tetromino t = {0};
    t.matrix[0][0] = 1;
    t.x = FIELD_X_OFFSET;
    t.y = FIELD_Y_OFFSET;
    *game.shape = t;

    // создаём блок в поле, который остановит фигуру
    int block_y = 5; // произвольная строка
    int block_x = t.x - FIELD_X_OFFSET;
    game.field[block_y][block_x] = 1;

    int X = t.x;
    int Y = t.y;

    hard_drop(game, X, &Y);

    ck_assert_int_eq(Y + 1, block_y + FIELD_Y_OFFSET); // фигура остановилась над блоком

    free_field(&game);
}
END_TEST

START_TEST(test_hard_drop_to_bottom)
{
    Game game = {0};
    stats_init(&game);

    Tetromino t = {0};
    t.matrix[0][0] = 1;
    t.x = FIELD_X_OFFSET;
    t.y = FIELD_Y_OFFSET;
    *game.shape = t;

    int X = t.x;
    int Y = t.y;

    hard_drop(game, X, &Y);

    ck_assert(Y <= HEIGHT - 1 + FIELD_Y_OFFSET);

    free_field(&game);
}
END_TEST

Suite *hard_drop_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("HardDrop");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_hard_drop_to_bottom);
    tcase_add_test(tc_core, test_hard_drop_on_block);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для falling_lines ======

START_TEST(test_falling_lines_simple)
{
    Game game = {0};
    stats_init(&game);

    // Заполняем поле частично
    game.field[2][0] = 1;
    game.field[1][0] = 2;
    game.field[0][0] = 3;

    int line = 2; // с какой строки начинаем падение
    falling_lines(&game, line);

    ck_assert_int_eq(game.field[2][0], 2); // предыдущая строка спустилась
    ck_assert_int_eq(game.field[1][0], 3); // строка выше сдвинулась
    ck_assert_int_eq(game.field[0][0], 0); // верхняя строка пуста

    free_field(&game);
}
END_TEST

START_TEST(test_falling_lines_empty)
{
    Game game = {0};
    stats_init(&game);

    // всё поле пустое
    int line = 5;
    falling_lines(&game, line);

    // Проверяем, что поле осталось пустым
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            ck_assert_int_eq(game.field[y][x], 0);

    free_field(&game);
}
END_TEST

START_TEST(test_falling_lines_partial)
{
    Game game = {0};
    stats_init(&game);

    // Верхние строки частично заполнены
    game.field[2][0] = 1;  // нижняя строка для падения
    game.field[1][0] = 2;
    game.field[1][1] = 3;
    game.field[0][1] = 4;

    int line = 2; // начинаем падение с 2-й строки
    falling_lines(&game, line);

    // Проверяем сдвиг строк
    ck_assert_int_eq(game.field[2][0], 2); // нижняя строка приняла значение строки выше
    ck_assert_int_eq(game.field[2][1], 3); // элемент сдвинулся
    ck_assert_int_eq(game.field[1][0], 0); // предыдущие строки сдвинулись вниз
    ck_assert_int_eq(game.field[1][1], 4);
    ck_assert_int_eq(game.field[0][0], 0); // верхняя строка пуста
    ck_assert_int_eq(game.field[0][1], 0);

    free_field(&game);
}
END_TEST

Suite *falling_lines_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("FallingLines");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_falling_lines_partial);
    tcase_add_test(tc_core, test_falling_lines_simple);
    tcase_add_test(tc_core, test_falling_lines_empty);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для destroy_lines ======

START_TEST(test_destroy_lines_single)
{
    Game game = {0};
    stats_init(&game);

    // Заполняем одну полную строку
    for (int x = 0; x < WIDTH; x++) {
        game.field[HEIGHT - 1][x] = 1;
    }

    int lines_destroyed = destroy_lines(&game);
    ck_assert_int_eq(lines_destroyed, 1);

    // Строка должна быть очищена
    for (int x = 0; x < WIDTH; x++) {
        ck_assert_int_eq(game.field[HEIGHT - 1][x], 0);
    }

    free_field(&game);
}
END_TEST

START_TEST(test_destroy_lines_multiple)
{
    Game game = {0};
    stats_init(&game);

    // Заполняем несколько строк
    for (int x = 0; x < WIDTH; x++) {
        game.field[HEIGHT - 1][x] = 1;
        game.field[HEIGHT - 2][x] = 1;
    }

    int lines_destroyed = destroy_lines(&game);
    ck_assert_int_eq(lines_destroyed, 2);

    // Проверяем, что эти строки очищены
    for (int x = 0; x < WIDTH; x++) {
        ck_assert_int_eq(game.field[HEIGHT - 1][x], 0);
        ck_assert_int_eq(game.field[HEIGHT - 2][x], 0);
    }

    free_field(&game);
}
END_TEST

START_TEST(test_destroy_lines_none)
{
    Game game = {0};
    stats_init(&game);

    // Поле пустое
    int lines_destroyed = destroy_lines(&game);
    ck_assert_int_eq(lines_destroyed, 0);

    free_field(&game);
}
END_TEST

Suite *destroy_lines_suite(void)
{
    Suite *s;
    TCase *tc_core;

    s = suite_create("DestroyLines");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_destroy_lines_single);
    tcase_add_test(tc_core, test_destroy_lines_multiple);
    tcase_add_test(tc_core, test_destroy_lines_none);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для end_game ======

// Тест: поле пустое, фигура может спавниться
START_TEST(test_end_game_empty_field) {
    Game game = {0};
    stats_init(&game);

    // Создаем фигуру с одним блоком
    Tetromino t = {0};
    t.matrix[0][0] = 1;
    t.x = FIELD_X_OFFSET;
    t.y = FIELD_Y_OFFSET;
    *game.shape = t;

    ck_assert_int_eq(End_game(&game), 1); // игра не окончена

    free_field(&game);
}
END_TEST

// Тест: верхняя ячейка занята, фигура не может спавниться
START_TEST(test_end_game_blocked) {
    Game game = {0};
    stats_init(&game);

    // Верхняя центральная ячейка
    game.field[0][WIDTH / 2] = 1;

    if (!game.shape) {
        game.shape = malloc(sizeof(Tetromino));
        memset(game.shape, 0, sizeof(Tetromino));
    }

    Tetromino t = {0};
    t.matrix[0][0] = 1;
    t.x = WIDTH / 2;
    t.y = 0;
    *game.shape = t;

    ck_assert_int_eq(End_game(&game), 1); // игра окончена

    free_field(&game);
}
END_TEST


// Тест: фигура частично выше поля, верхние блоки не пересекаются с existing
START_TEST(test_end_game_partial_above) {
    Game game = {0};
    stats_init(&game);

    Tetromino t = {0};
    t.matrix[0][0] = 1; // верхний блок
    t.matrix[1][0] = 1; // нижний блок
    t.x = FIELD_X_OFFSET;
    t.y = FIELD_Y_OFFSET - 1; // блок частично вне поля
    *game.shape = t;

    ck_assert_int_eq(End_game(&game), 1); // игра не окончена, верх пустой

    free_field(&game);
}
END_TEST

// Суита для end_game
Suite *end_game_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("EndGame");

    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_end_game_empty_field);
    tcase_add_test(tc_core, test_end_game_blocked);
    tcase_add_test(tc_core, test_end_game_partial_above);

    suite_add_tcase(s, tc_core);

    return s;
}

// Тест: проверка освобождения field и next
START_TEST(test_free_field_basic) {
    Game game = {0};
    stats_init(&game);  // выделяем память для field, next и shape

    free_field(&game);

    ck_assert_ptr_eq(game.field, NULL);
    ck_assert_ptr_eq(game.next, NULL);
    ck_assert_ptr_eq(game.shape, NULL);
}
END_TEST

// Тест: вызов free_field на пустой структуре не ломает
START_TEST(test_free_field_empty) {
    Game game = {0};

    free_field(&game); // ничего не должно произойти
    ck_assert_ptr_eq(game.field, NULL);
    ck_assert_ptr_eq(game.next, NULL);
    ck_assert_ptr_eq(game.shape, NULL);
}
END_TEST

// Суита для free_field
Suite *free_field_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("FreeField");

    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_free_field_basic);
    tcase_add_test(tc_core, test_free_field_empty);

    suite_add_tcase(s, tc_core);

    return s;
}

// ====== Тесты для Stats_init ======

// Тест: корректная инициализация статистики
START_TEST(test_stats_init_values) {
    Game game = {0};
    stats_init(&game);

    ck_assert_int_eq(game.state, STATE_START);
    ck_assert_int_eq(game.level, 1);
    ck_assert_int_eq(game.speed, 800);
    ck_assert_int_eq(game.score, 0);
    ck_assert_int_eq(game.high_score, 0);
    ck_assert_int_eq(game.pause, 1);

    // Проверка newAction
    ck_assert_int_eq(game.newAction, false);

    // Проверка, что выделена память
    ck_assert_ptr_nonnull(game.field);
    ck_assert_ptr_nonnull(game.next);
    ck_assert_ptr_nonnull(game.shape);

    // Проверка поля (каждая строка != NULL)
    for (int i = 0; i < HEIGHT; i++) {
        ck_assert_ptr_nonnull(game.field[i]);
    }

    // Проверка next (каждая строка != NULL)
    for (int i = 0; i < 4; i++) {
        ck_assert_ptr_nonnull(game.next[i]);
    }

    // Проверка координат фигуры
    ck_assert_int_eq(game.shape->x, initial_X);
    ck_assert_int_eq(game.shape->y, initial_Y);

    // Проверка индекса следующей фигуры
    ck_assert_int_ge(game.shape->index_next_figure, 0);
    ck_assert_int_le(game.shape->index_next_figure, 6);

    free_field(&game);
}
END_TEST

// Тест: повторный вызов stats_init
START_TEST(test_stats_init_repeated) {
    Game game = {0};
    stats_init(&game);

    free_field(&game);

    stats_init(&game);
    int second_index = game.shape->index_next_figure;

    // Индекс может совпасть, но в любом случае должен быть валидным
    ck_assert_int_ge(second_index, 0);
    ck_assert_int_le(second_index, 6);

    free_field(&game);
}
END_TEST

// Суита для stats_init
Suite *stats_init_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("StatsInit");

    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_stats_init_values);
    tcase_add_test(tc_core, test_stats_init_repeated);

    suite_add_tcase(s, tc_core);

    return s;
}

// ====== Тесты для saveMaxScore ======

#define TEST_SCORE_FILE "./max_score.txt"

START_TEST(test_saveMaxScore_creates_file) {
    remove(TEST_SCORE_FILE);

    saveMaxScore(100);

    FILE *f = fopen(TEST_SCORE_FILE, "r");
    ck_assert_ptr_nonnull(f);

    int score;
    char datetime[64];
    fscanf(f, "%d %63[^\n]", &score, datetime);
    fclose(f);

    ck_assert_int_eq(score, 100);
    ck_assert(strlen(datetime) > 0);

    remove(TEST_SCORE_FILE);
}
END_TEST

START_TEST(test_saveMaxScore_does_not_decrease) {
    saveMaxScore(150);

    // пробуем сохранить меньший рекорд
    saveMaxScore(120);

    FILE *f = fopen(TEST_SCORE_FILE, "r");
    ck_assert_ptr_nonnull(f);

    int score;
    char datetime[64];
    fscanf(f, "%d %63[^\n]", &score, datetime);
    fclose(f);

    ck_assert_int_eq(score, 150); // старый рекорд не должен измениться

    remove(TEST_SCORE_FILE);
}
END_TEST

START_TEST(test_saveMaxScore_updates_if_higher) {
    saveMaxScore(200);

    FILE *f = fopen(TEST_SCORE_FILE, "r");
    ck_assert_ptr_nonnull(f);

    int score;
    char datetime[64];
    fscanf(f, "%d %63[^\n]", &score, datetime);
    fclose(f);

    ck_assert_int_eq(score, 200);
    ck_assert(strlen(datetime) > 0);

    remove(TEST_SCORE_FILE);
}
END_TEST

Suite *max_score_suite(void) {
    Suite *s = suite_create("MaxScore");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_saveMaxScore_creates_file);
    tcase_add_test(tc, test_saveMaxScore_does_not_decrease);
    tcase_add_test(tc, test_saveMaxScore_updates_if_higher);

    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для get_key ======

START_TEST(test_get_key_left) {
    Game *game = getGameState();
    stats_init(game);

    get_key(KEY_LEFT);

    game = getGameState();
    ck_assert_int_eq(game->action, Left);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_right) {
    Game *game = getGameState();
    stats_init(game);

    get_key(KEY_RIGHT);

    game = getGameState();
    ck_assert_int_eq(game->action, Right);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_down) {
    Game *game = getGameState();
    stats_init(game);

    get_key(KEY_DOWN);

    game = getGameState();
    ck_assert_int_eq(game->action, Down);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_space) {
    Game *game = getGameState();
    stats_init(game);

    get_key(32); // пробел

    game = getGameState();
    ck_assert_int_eq(game->action, Action);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_q) {
    Game *game = getGameState();
    stats_init(game);

    get_key(113); // 'q'

    game = getGameState();
    ck_assert_int_eq(game->action, Terminate);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_p) {
    Game *game = getGameState();
    stats_init(game);

    get_key(112); // 'p'

    game = getGameState();
    ck_assert_int_eq(game->action, Pause);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_x) {
    Game *game = getGameState();
    stats_init(game);

    get_key(120); // 'x'

    game = getGameState();
    ck_assert_int_eq(game->action, Start);

    free_field(game);
}
END_TEST

START_TEST(test_get_key_default) {
    Game *game = getGameState();
    stats_init(game);

    get_key(999); // что-то другое

    game = getGameState();
    ck_assert_int_eq(game->action, Up);

    free_field(game);
}
END_TEST

Suite *get_key_suite(void) {
    Suite *s;
    TCase *tc;

    s = suite_create("get_key");
    tc = tcase_create("Core");

    tcase_add_test(tc, test_get_key_left);
    tcase_add_test(tc, test_get_key_right);
    tcase_add_test(tc, test_get_key_down);
    tcase_add_test(tc, test_get_key_space);
    tcase_add_test(tc, test_get_key_q);
    tcase_add_test(tc, test_get_key_p);
    tcase_add_test(tc, test_get_key_x);
    tcase_add_test(tc, test_get_key_default);

    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для pause_state ======

void draw_next_box() {}
void print_rectangle() {}
void print_field_again(Game game) {(void)game;}
void print_next_generation(Tetromino *shape) {(void)shape;}
void pause_game() {}
void clean_tetromino(Tetromino *t) {(void)t;}
void move_left(Game *game) {(void)game;}
void move_right(Game *game) {(void)game;}
void turn_right(Game *game) {(void)game;}
void print_destroied_lines(int n) {(void)n;}
void print_tetromino(const Tetromino *t) {(void)t;}


START_TEST(test_pause_state_resume) {
    Game game = {0};
    stats_init(&game);

    Tetromino shape = {0};
    *game.shape = shape;

    game.pause = PAUSE;
    game.action = Start;
    game.state = 0;

    pause_state(&game);

    ck_assert_int_eq(game.pause, PLAY);              // должен выйти из паузы
    ck_assert_int_eq(game.state, STATE_SHIFTING);    // состояние обновлено
    free_field(&game);
}
END_TEST

START_TEST(test_pause_state_keep_paused) {
    Game game = {0};
    Tetromino shape = {0};
    game.shape = &shape;

    game.pause = PAUSE;
    game.action = Left;  // любое, кроме Start
    game.state = 0;

    pause_state(&game);

    ck_assert_int_eq(game.pause, PAUSE); // остаётся на паузе
    ck_assert_int_eq(game.state, 0);     // состояние не меняется
}
END_TEST

START_TEST(test_pause_state_not_in_pause) {
    Game game = {0};
    Tetromino shape = {0};
    game.shape = &shape;

    game.pause = PLAY;
    game.action = Start;
    game.state = 0;

    pause_state(&game);

    ck_assert_int_eq(game.pause, PLAY); // без изменений
    ck_assert_int_eq(game.state, 0);    // без изменений
}
END_TEST

Suite *pause_state_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("PauseState");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_pause_state_resume);
    tcase_add_test(tc_core, test_pause_state_keep_paused);
    tcase_add_test(tc_core, test_pause_state_not_in_pause);

    suite_add_tcase(s, tc_core);

    return s;
}

// ====== Тесты для getGameState ======

START_TEST(test_getGameState_not_null) {
    Game *g = getGameState();
    ck_assert_ptr_nonnull(g);
}
END_TEST

START_TEST(test_getGameState_same_instance) {
    Game *g1 = getGameState();
    Game *g2 = getGameState();
    ck_assert_ptr_eq(g1, g2); // всегда один и тот же объект
}
END_TEST

Suite *suite_getGameState(void) {
    Suite *s = suite_create("getGameState");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, test_getGameState_not_null);
    tcase_add_test(tc, test_getGameState_same_instance);
    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для current_millis ======

START_TEST(test_current_millis_increases_sleep) {
    unsigned long long t1 = current_millis();

    // Спим ровно 1 секунду
    sleep(1);

    unsigned long long t2 = current_millis();

    // Ожидаем прирост хотя бы ~900 мс, чтобы учесть планировщик/джиттер
    ck_assert_msg(t2 >= t1 + 900, "expected ~1000ms growth, got: t1=%llu, t2=%llu (delta=%lld)", t1, t2, (long long)(t2 - t1));
}
END_TEST

START_TEST(test_current_millis_reasonable_value) {
    unsigned long long t = current_millis();
    ck_assert_uint_gt(t, 1000ULL * 1000ULL); // должно быть больше 1970 года
}
END_TEST

Suite *suite_current_millis(void) {
    Suite *s = suite_create("current_millis");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, test_current_millis_increases_sleep);
    tcase_add_test(tc, test_current_millis_reasonable_value);
    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для updateCurrentState ======

START_TEST(test_updateCurrentState_init_field) {
    Game *g = getGameState();
    memset(g, 0, sizeof(Game));
    g->state = STATE_START;

    GameInfo_t info = updateCurrentState();

    ck_assert_ptr_eq(info.field, g->field);
    ck_assert_int_eq(info.level, g->level);
}
END_TEST

START_TEST(test_updateCurrentState_gameover) {
    Game *g = getGameState();
    memset(g, 0, sizeof(Game));
    g->state = STATE_GAMEOVER;

    GameInfo_t info = updateCurrentState();

    ck_assert_int_eq(info.pause, EXIT);
}
END_TEST

START_TEST(test_updateCurrentState_score_highscore) {
    Game *g = getGameState();
    stats_init(g);
    g->state = STATE_START;
    g->score = 1200;
    g->high_score = 1000;

    GameInfo_t info = updateCurrentState();
    g = getGameState();

    ck_assert_int_eq(info.high_score, 1200);
    ck_assert_int_eq(info.level, 3); // (1200/600)+1
    free_field(g);
}
END_TEST

Suite *suite_updateCurrentState(void) {
    Suite *s = suite_create("updateCurrentState");
    TCase *tc = tcase_create("core");
    tcase_add_test(tc, test_updateCurrentState_init_field);
    tcase_add_test(tc, test_updateCurrentState_gameover);
    tcase_add_test(tc, test_updateCurrentState_score_highscore);
    suite_add_tcase(s, tc);
    return s;
}

// ====== Тесты для move_state ======

START_TEST(test_move_state_action_turn) {
    Tetromino t = {0};
    Game g = { .shape = &t, .action = Action, .newAction = true, .pause = 0 };
    move_state(&g);
    ck_assert(!g.newAction);
}
END_TEST

START_TEST(test_move_state_left) {
    Tetromino t = {0};
    Game g = { .shape = &t, .action = Left, .newAction = true, .pause = 0 };
    move_state(&g);
    ck_assert(!g.newAction);
}
END_TEST

START_TEST(test_move_state_right) {
    Tetromino t = {0};
    Game g = { .shape = &t, .action = Right, .newAction = true, .pause = 0 };
    move_state(&g);
    ck_assert(!g.newAction);
}
END_TEST

START_TEST(test_move_state_start_pause) {
    Game g = {0};
    g.pause = PAUSE;
    g.state = STATE_START;
    g.action = Start;
    g.newAction = true;

    move_state(&g);

    ck_assert_int_eq(g.pause, PLAY);
}
END_TEST

START_TEST(test_move_state_pause) {
    Game g = {0};
    g.pause = PLAY;
    g.state = STATE_MOVE;
    g.action = Pause;
    g.newAction = true;

    move_state(&g);

    ck_assert_int_eq(g.pause, PAUSE);
}
END_TEST

START_TEST(test_move_state_terminate) {
    Tetromino t = {0};
    Game g = { .shape = &t, .action = Terminate, .newAction = true, .pause = 0 };
    move_state(&g);
    ck_assert(!g.newAction);
    ck_assert(g.state == STATE_GAMEOVER);
}
END_TEST

START_TEST(test_move_state_timer_shift) {
    Game g = {0};
    g.pause = PLAY;
    g.state = STATE_MOVE;
    g.speed = 1;                         // иначе условие не сработает
    g.time = current_millis() - 1000;    // гарантированно "старое" время

    move_state(&g);

    ck_assert_int_eq(g.state, STATE_SHIFTING);
}
END_TEST

Suite *move_state_suite(void) {
    Suite *s = suite_create("MoveState");
    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_move_state_action_turn);
    tcase_add_test(tc_core, test_move_state_left);
    tcase_add_test(tc_core, test_move_state_right);
    //tcase_add_test(tc_core, test_move_state_down);
    tcase_add_test(tc_core, test_move_state_start_pause);
    tcase_add_test(tc_core, test_move_state_pause);
    tcase_add_test(tc_core, test_move_state_terminate);
    tcase_add_test(tc_core, test_move_state_timer_shift);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для shift_state ======

// Тест: фигура может двигаться вниз
START_TEST(test_shift_state_can_move_down) {
    Game game = {0};

    // Создаем поле
    game.field = malloc(sizeof(int*) * HEIGHT);
    for (int i = 0; i < HEIGHT; i++) {
        game.field[i] = calloc(WIDTH, sizeof(int));
    }

    Tetromino t = {0};
    t.x = 5;
    t.y = 5;
    game.shape = &t;

    shift_state(&game);

    ck_assert_int_eq(game.shape->y, 6);
    ck_assert_int_eq(game.state, STATE_MOVE);

    for (int i = 0; i < HEIGHT; i++) free(game.field[i]);
    free(game.field);
}
END_TEST

// Тест: фигура не может двигаться вниз, игра продолжается
START_TEST(test_shift_state_attach) {
    Game game = {0};

    stats_init(&game);
   
    game.shape->matrix[1][1] = 1;
    game.shape->x = 5 + FIELD_X_OFFSET;
    game.shape->y = HEIGHT - 1;

    shift_state(&game);

    ck_assert_int_eq(game.state, STATE_ATTACHING);

    free_field(&game);
}
END_TEST

Suite *shift_state_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("shift_state");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_shift_state_can_move_down);
    tcase_add_test(tc_core, test_shift_state_attach);

    suite_add_tcase(s, tc_core);
    return s;
}

// ====== Тесты для attach_state ======

START_TEST(test_attach_state_no_lines) {
    Game game = {0};
    stats_init(&game);
    Tetromino shape = {0};
    *game.shape = shape;
    game.state = STATE_SHIFTING;
    game.score = 0;

    // Фигура на произвольных координатах
    game.shape->x = 5;
    game.shape->y = 10;

    // Поле пустое → нет линий
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game.field[y][x] = 0;
        }
    }

    attach_state(&game);

    ck_assert_int_eq(game.shape->x, initial_X);
    ck_assert_int_eq(game.shape->y, initial_Y);
    ck_assert_int_eq(game.score, 0);
    ck_assert_int_eq(game.state, STATE_SPAWN);

    free_field(&game);
}
END_TEST

START_TEST(test_attach_state_one_line) {
    Game game = {0};
    stats_init(&game);
    Tetromino shape = {0};
    *game.shape = shape;
    game.score = 0;

    // Заполним одну линию целиком
    for (int x = 0; x < WIDTH; x++) {
        game.field[HEIGHT - 1][x] = 1;
    }

    attach_state(&game);

    ck_assert_int_eq(game.score, 100);   // одна линия
    ck_assert_int_eq(game.state, STATE_SPAWN);
    free_field(&game);
}
END_TEST

START_TEST(test_attach_state_four_lines) {
    Game game = {0};
    stats_init(&game);
    Tetromino shape = {0};
    *game.shape = shape;
    game.score = 0;

    // Заполним последние 4 линии
    for (int y = HEIGHT - 4; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game.field[y][x] = 1;
        }
    }

    attach_state(&game);

    ck_assert_int_eq(game.score, 1500);   // четыре линии
    ck_assert_int_eq(game.state, STATE_SPAWN);

    free_field(&game);
}
END_TEST

Suite *attach_state_suite(void) {
    Suite *s = suite_create("attach_state");
    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_attach_state_no_lines);
    tcase_add_test(tc_core, test_attach_state_one_line);
    tcase_add_test(tc_core, test_attach_state_four_lines);

    suite_add_tcase(s, tc_core);
    return s;
}

int main(void)
{
    int number_failed;
    SRunner *sr;

    srand(42);

    sr = srunner_create(tetromino_suite());
    srunner_add_suite(sr, random_shape_suite());
    srunner_add_suite(sr, can_move_right_suite());
    srunner_add_suite(sr, can_move_left_suite());
    srunner_add_suite(sr, down_suite());
    srunner_add_suite(sr, lock_shape_suite());
    srunner_add_suite(sr, copy_shape_suite());
    srunner_add_suite(sr, rebound_suite());
    srunner_add_suite(sr, can_turn_suite());
    srunner_add_suite(sr, hard_drop_suite()); 
    srunner_add_suite(sr, falling_lines_suite()); 
    srunner_add_suite(sr, destroy_lines_suite()); 
    srunner_add_suite(sr, end_game_suite());
    srunner_add_suite(sr, free_field_suite());
    srunner_add_suite(sr, max_score_suite());
    srunner_add_suite(sr, get_key_suite());
    srunner_add_suite(sr, pause_state_suite());
    srunner_add_suite(sr, suite_getGameState());
    srunner_add_suite(sr, suite_current_millis());
    srunner_add_suite(sr, suite_updateCurrentState());
    srunner_add_suite(sr, move_state_suite());
    srunner_add_suite(sr, shift_state_suite());
    srunner_add_suite(sr, attach_state_suite());
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? 0 : 1;
}
