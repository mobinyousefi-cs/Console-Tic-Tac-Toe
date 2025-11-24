/*
 * Project: console-tic-tac-toe
 * File: ui.h
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Console user interface helpers: printing board and reading user input.
 */

#ifndef UI_H
#define UI_H

#include "game.h"

/**
 * Print a nice ASCII representation of the board to stdout.
 */
void ui_print_board(const Board *board);

/**
 * Print a welcome banner and short description.
 */
void ui_print_welcome(void);

/**
 * Print the current game status after each move.
 */
void ui_print_game_state(GameState state);

/**
 * Prompt a player for their move.
 *
 * Arguments:
 *   player_symbol - 'X' or 'O'
 *   out_row, out_col - will be filled with zero-based row/col indices
 *
 * The function loops until it reads a syntactically valid input line,
 * but it does not check board occupancy (that is handled in game logic).
 */
void ui_prompt_move(char player_symbol, int *out_row, int *out_col);

/**
 * Ask user whether to play again.
 * Returns true if user wants another game, false otherwise.
 */
bool ui_prompt_play_again(void);

#endif /* UI_H */
