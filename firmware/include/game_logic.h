#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
/*
Pure game logic for Lights Out. No hardware access, so it can be unit tested on a PC.
The grid is a bitmask where bit (row * cols + col) is one cell and 1 means the light is on.
*/
#include <stdint.h>

static inline uint16_t game_logic_toggle(uint16_t grid, uint8_t r, uint8_t c,
                                         uint8_t rows, uint8_t cols) {
    if (r >= rows || c >= cols) return grid;
    return (uint16_t)(grid ^ (1u << (r * cols + c)));
}

/* Toggle the chosen cell and its up, down, left and right neighbours. */
static inline uint16_t game_logic_apply_move(uint16_t grid, uint8_t r, uint8_t c,
                                             uint8_t rows, uint8_t cols) {
    if (r >= rows || c >= cols) return grid;
    grid = game_logic_toggle(grid, r, c, rows, cols);
    if (r > 0)        grid = game_logic_toggle(grid, (uint8_t)(r - 1), c, rows, cols);
    if (r < rows - 1) grid = game_logic_toggle(grid, (uint8_t)(r + 1), c, rows, cols);
    if (c > 0)        grid = game_logic_toggle(grid, r, (uint8_t)(c - 1), rows, cols);
    if (c < cols - 1) grid = game_logic_toggle(grid, r, (uint8_t)(c + 1), rows, cols);
    return grid;
}

#endif
