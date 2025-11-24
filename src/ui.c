/*
 * Project: console-tic-tac-toe
 * File: ui.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Console UI implementation for Tic-Tac-Toe.
 */

#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void clear_input_buffer(void);

void ui_print_welcome(void)
{
    printf("=====================================\n");
    printf("   Console Tic-Tac-Toe (2 Players)\n");
    printf("   Author: Mobin Yousefi\n");
    printf("   GitHub: github.com/mobinyousefi-cs\n");
    printf("=====================================\n\n");
    printf("Instructions:\n");
    printf("  - Board is 3x3.\n");
    printf("  - Players take turns entering row and column indices (1-3).\n");
    printf("  - Player X starts first, then O.\n");
    printf("  - First to align three symbols in a row, column, or diagonal wins.\n\n");
}

void ui_print_board(const Board *board)
{
    if (board == NULL)
    {
        return;
    }

    printf("\n");
    printf("    1   2   3\n");
    printf("  -------------\n");

    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        printf("%d |", r + 1);
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            char cell = board->cells[r][c];
            if (cell == ' ')
            {
                cell = '.';
            }
            printf(" %c |", cell);
        }
        printf("\n");
        printf("  -------------\n");
    }

    printf("\n");
}

void ui_print_game_state(GameState state)
{
    switch (state)
    {
    case GAME_X_WON:
        printf("Player X wins! Congratulations.\n");
        break;
    case GAME_O_WON:
        printf("Player O wins! Congratulations.\n");
        break;
    case GAME_DRAW:
        printf("It's a draw. Well played both players.\n");
        break;
    case GAME_IN_PROGRESS:
    default:
        /* Nothing to print in-progress */
        break;
    }
}

void ui_prompt_move(char player_symbol, int *out_row, int *out_col)
{
    if (out_row == NULL || out_col == NULL)
    {
        return;
    }

    while (1)
    {
        char buffer[128];

        printf("Player %c, enter your move as 'row col' (1-3 1-3): ", player_symbol);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            /* EOF or error: treat as quit */
            printf("\nInput stream closed. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        int row = 0;
        int col = 0;
        int parsed = sscanf(buffer, "%d %d", &row, &col);

        if (parsed == 2 && row >= 1 && row <= 3 && col >= 1 && col <= 3)
        {
            *out_row = row - 1;
            *out_col = col - 1;
            break;
        }

        printf("Invalid input. Please enter two integers between 1 and 3.\n");
    }
}

bool ui_prompt_play_again(void)
{
    while (1)
    {
        char buffer[32];

        printf("Play again? [y/n]: ");

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            printf("\nInput stream closed. Exiting.\n");
            exit(EXIT_FAILURE);
        }

        /* Trim leading spaces */
        char *p = buffer;
        while (*p == ' ' || *p == '\t')
        {
            ++p;
        }

        if (*p == 'y' || *p == 'Y')
        {
            return true;
        }
        if (*p == 'n' || *p == 'N')
        {
            return false;
        }

        printf("Please answer 'y' or 'n'.\n");
        clear_input_buffer();
    }
}

static void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard */
    }
}
