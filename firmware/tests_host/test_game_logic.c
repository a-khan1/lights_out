/* Host side tests for include/game_logic.h. Build and run with: make -C tests_host */
#include <stdio.h>
#include <stdint.h>
#include "../include/game_logic.h"

#define ROWS 3
#define COLS 3

static int failures = 0;

#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } } while (0)

static uint16_t bit(uint8_t r, uint8_t c) { return (uint16_t)(1u << (r * COLS + c)); }

static void test_center_move(void) {
    uint16_t g = game_logic_apply_move(0, 1, 1, ROWS, COLS);
    uint16_t want = bit(1,1) | bit(0,1) | bit(2,1) | bit(1,0) | bit(1,2);
    CHECK(g == want, "center move toggles the cell and four neighbours");
}

static void test_corner_move(void) {
    uint16_t g = game_logic_apply_move(0, 0, 0, ROWS, COLS);
    CHECK(g == (bit(0,0) | bit(1,0) | bit(0,1)), "top left corner toggles three cells");
    g = game_logic_apply_move(0, 2, 2, ROWS, COLS);
    CHECK(g == (bit(2,2) | bit(1,2) | bit(2,1)), "bottom right corner toggles three cells");
}

static void test_edge_move(void) {
    uint16_t g = game_logic_apply_move(0, 0, 1, ROWS, COLS);
    CHECK(g == (bit(0,1) | bit(0,0) | bit(0,2) | bit(1,1)), "top edge toggles four cells");
}

static void test_move_twice_is_identity(void) {
    for (uint8_t r = 0; r < ROWS; r++)
        for (uint8_t c = 0; c < COLS; c++) {
            uint16_t start = 0x0155;
            uint16_t g = game_logic_apply_move(start, r, c, ROWS, COLS);
            g = game_logic_apply_move(g, r, c, ROWS, COLS);
            CHECK(g == start, "applying the same move twice restores the grid");
        }
}

static void test_moves_commute(void) {
    uint16_t a = game_logic_apply_move(game_logic_apply_move(0, 0, 0, ROWS, COLS), 2, 1, ROWS, COLS);
    uint16_t b = game_logic_apply_move(game_logic_apply_move(0, 2, 1, ROWS, COLS), 0, 0, ROWS, COLS);
    CHECK(a == b, "move order does not matter");
}

static void test_out_of_range_ignored(void) {
    CHECK(game_logic_apply_move(0x0042, ROWS, 0, ROWS, COLS) == 0x0042, "row out of range is ignored");
    CHECK(game_logic_apply_move(0x0042, 0, COLS, ROWS, COLS) == 0x0042, "column out of range is ignored");
}

static void test_never_sets_bits_outside_grid(void) {
    for (uint8_t r = 0; r < ROWS; r++)
        for (uint8_t c = 0; c < COLS; c++)
            CHECK((game_logic_apply_move(0, r, c, ROWS, COLS) & ~0x01FFu) == 0, "no bits above the nine cells");
}

static void test_scramble_is_solvable(void) {
    /* Any grid built from moves on a solved grid is undone by repeating those moves. */
    const uint8_t moves[5][2] = {{0,1},{2,2},{1,0},{1,1},{0,2}};
    uint16_t g = 0;
    for (int i = 0; i < 5; i++) g = game_logic_apply_move(g, moves[i][0], moves[i][1], ROWS, COLS);
    CHECK(g != 0, "scramble produced an unsolved grid");
    for (int i = 4; i >= 0; i--) g = game_logic_apply_move(g, moves[i][0], moves[i][1], ROWS, COLS);
    CHECK(g == 0, "repeating the scramble moves solves the grid");
}

int main(void) {
    test_center_move();
    test_corner_move();
    test_edge_move();
    test_move_twice_is_identity();
    test_moves_commute();
    test_out_of_range_ignored();
    test_never_sets_bits_outside_grid();
    test_scramble_is_solvable();
    if (failures) { printf("%d check(s) failed\n", failures); return 1; }
    printf("All game logic tests passed\n");
    return 0;
}
