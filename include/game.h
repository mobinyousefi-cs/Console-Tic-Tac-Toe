/*
 * Project: console-tic-tac-toe
 * File: game.h
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Core game logic for Tic-Tac-Toe: board representation, move validation,
 *   and win/draw detection.
 */

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define BOARD_SIZE 3

typedef enum
{
    GAME_IN_PROGRESS = 0,
    GAME_DRAW,
    GAME_X_WON,
    GAME_O_WON
} GameState;

typedef struct
{
    char cells[BOARD_SIZE][BOARD_SIZE];
} Board;

/**
 * Initialize the board by filling all cells with space (' ').
 */
void board_init(Board *board);

/**
 * Reset the board to its initial empty state.
 */
void board_reset(Board *board);

/**
 * Check whether a given move (row, col) is within bounds and currently empty.
 *
 * Rows and columns are zero-based.
 */
bool board_is_valid_move(const Board *board, int row, int col);

/**
 * Apply a move for a given player symbol ('X' or 'O') at (row, col).
 * Returns true on success, false if move is invalid.
 */
bool board_apply_move(Board *board, int row, int col, char player_symbol);

/**
 * Evaluate the board:
 *   - GAME_X_WON if player 'X' has a winning line
 *   - GAME_O_WON if player 'O' has a winning line
 *   - GAME_DRAW if the board is full and no one has won
 *   - GAME_IN_PROGRESS otherwise
 */
GameState board_evaluate(const Board *board);

/**
 * Check whether the board has any empty cells remaining.
 */
bool board_has_empty_cells(const Board *board);

#endif /* GAME_H */
