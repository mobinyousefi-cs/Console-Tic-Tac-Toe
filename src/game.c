/*
 * Project: console-tic-tac-toe
 * File: game.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Implementation of Tic-Tac-Toe core game logic.
 */

#include "game.h"

#include <stddef.h>

static bool has_winning_line_for(const Board *board, char symbol);

void board_init(Board *board)
{
    if (board == NULL)
    {
        return;
    }

    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            board->cells[r][c] = ' ';
        }
    }
}

void board_reset(Board *board)
{
    board_init(board);
}

bool board_is_valid_move(const Board *board, int row, int col)
{
    if (board == NULL)
    {
        return false;
    }

    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
    {
        return false;
    }

    return board->cells[row][col] == ' ';
}

bool board_apply_move(Board *board, int row, int col, char player_symbol)
{
    if (board == NULL)
    {
        return false;
    }

    if (!board_is_valid_move(board, row, col))
    {
        return false;
    }

    board->cells[row][col] = player_symbol;
    return true;
}

bool board_has_empty_cells(const Board *board)
{
    if (board == NULL)
    {
        return false;
    }

    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            if (board->cells[r][c] == ' ')
            {
                return true;
            }
        }
    }

    return false;
}

GameState board_evaluate(const Board *board)
{
    if (board == NULL)
    {
        return GAME_IN_PROGRESS;
    }

    if (has_winning_line_for(board, 'X'))
    {
        return GAME_X_WON;
    }

    if (has_winning_line_for(board, 'O'))
    {
        return GAME_O_WON;
    }

    if (!board_has_empty_cells(board))
    {
        return GAME_DRAW;
    }

    return GAME_IN_PROGRESS;
}

static bool has_winning_line_for(const Board *board, char symbol)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        bool row_win = true;
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            if (board->cells[r][c] != symbol)
            {
                row_win = false;
                break;
            }
        }
        if (row_win)
        {
            return true;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; ++c)
    {
        bool col_win = true;
        for (int r = 0; r < BOARD_SIZE; ++r)
        {
            if (board->cells[r][c] != symbol)
            {
                col_win = false;
                break;
            }
        }
        if (col_win)
        {
            return true;
        }
    }

    // Check main diagonal
    bool main_diag_win = true;
    for (int i = 0; i < BOARD_SIZE; ++i)
    {
        if (board->cells[i][i] != symbol)
        {
            main_diag_win = false;
            break;
        }
    }
    if (main_diag_win)
    {
        return true;
    }

    // Check anti-diagonal
    bool anti_diag_win = true;
    for (int i = 0; i < BOARD_SIZE; ++i)
    {
        if (board->cells[i][BOARD_SIZE - 1 - i] != symbol)
        {
            anti_diag_win = false;
            break;
        }
    }
    if (anti_diag_win)
    {
        return true;
    }

    return false;
}
