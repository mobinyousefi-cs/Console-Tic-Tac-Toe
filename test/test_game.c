/*
 * Project: console-tic-tac-toe
 * File: test_game.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * Created: 2025-11-24
 * License: MIT License (see LICENSE file for details)
 * Description:
 *   Very lightweight tests for core game logic.
 *   Run via: `make test`
 */

#include <stdio.h>

#include "game.h"

static int run_all_tests(void);
static int test_x_wins_row(void);
static int test_o_wins_diagonal(void);
static int test_draw_state(void);

int main(void)
{
    int failed = run_all_tests();

    if (failed == 0)
    {
        printf("All tests passed.\n");
        return 0;
    }

    printf("%d test(s) failed.\n", failed);
    return 1;
}

static int run_all_tests(void)
{
    int failed = 0;

    failed += test_x_wins_row();
    failed += test_o_wins_diagonal();
    failed += test_draw_state();

    return failed;
}

static int test_x_wins_row(void)
{
    Board b;
    board_init(&b);

    b.cells[0][0] = 'X';
    b.cells[0][1] = 'X';
    b.cells[0][2] = 'X';

    GameState s = board_evaluate(&b);

    if (s != GAME_X_WON)
    {
        printf("test_x_wins_row FAILED: expected GAME_X_WON, got %d\n", s);
        return 1;
    }

    printf("test_x_wins_row PASSED\n");
    return 0;
}

static int test_o_wins_diagonal(void)
{
    Board b;
    board_init(&b);

    b.cells[0][0] = 'O';
    b.cells[1][1] = 'O';
    b.cells[2][2] = 'O';

    GameState s = board_evaluate(&b);

    if (s != GAME_O_WON)
    {
        printf("test_o_wins_diagonal FAILED: expected GAME_O_WON, got %d\n", s);
        return 1;
    }

    printf("test_o_wins_diagonal PASSED\n");
    return 0;
}

static int test_draw_state(void)
{
    Board b;
    board_init(&b);

    /*
     * A full board with no winner:
     * X O X
     * X O O
     * O X X
     */
    char pattern[BOARD_SIZE][BOARD_SIZE] = {
        { 'X', 'O', 'X' },
        { 'X', 'O', 'O' },
        { 'O', 'X', 'X' }
    };

    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            b.cells[r][c] = pattern[r][c];
        }
    }

    GameState s = board_evaluate(&b);

    if (s != GAME_DRAW)
    {
        printf("test_draw_state FAILED: expected GAME_DRAW, got %d\n", s);
        return 1;
    }

    printf("test_draw_state PASSED\n");
    return 0;
}
