/*
 * Project: console-tic-tac-toe
 * File: main.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Application entry point. Orchestrates the game loop, player turns,
 *   and interaction between game logic and console UI.
 */

#include <stdio.h>

#include "game.h"
#include "ui.h"

static void run_single_game(void);

int main(void)
{
    ui_print_welcome();

    while (1)
    {
        run_single_game();

        if (!ui_prompt_play_again())
        {
            printf("Thank you for playing Tic-Tac-Toe. Goodbye!\n");
            break;
        }
    }

    return 0;
}

static void run_single_game(void)
{
    Board board;
    board_init(&board);

    char current_player = 'X';
    GameState state = GAME_IN_PROGRESS;

    while (state == GAME_IN_PROGRESS)
    {
        ui_print_board(&board);

        int row = 0;
        int col = 0;
        ui_prompt_move(current_player, &row, &col);

        if (!board_apply_move(&board, row, col, current_player))
        {
            printf("Cell (%d, %d) is already occupied or invalid. Try again.\n",
                   row + 1, col + 1);
            continue;
        }

        state = board_evaluate(&board);

        if (state == GAME_IN_PROGRESS)
        {
            current_player = (current_player == 'X') ? 'O' : 'X';
        }
    }

    ui_print_board(&board);
    ui_print_game_state(state);
}
