#include "Common.h"



/**
 *  Output =
 */
void day_9_2()
{
    cout << "9_2" << endl;

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
}

void debug_board()
{
    for (int i = 0; i < g_board_length; i += g_board_width)
    {
        cout << g_board.substr(i, g_board_width) << endl;
    }

}

/**
 *  Output =
 */
void day_9_1()
{
    cout << "Day 9 Part 1\n";

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
   
    while (1)
    {
        int num_changes = 0;
        for (int y = 0; y < g_board_height; y++)
        {
            for (int x = 0; x < g_board_width; x++)
            {
                const int idx = x + y * g_board_width;
                if (y == 0)
                {
                    if (x == 0)
                    {
                        g_board[idx] = 'F';
                    }
                    else if (x == g_board_width - 1)
                    {
                        g_board[idx] = '7';
                    }
                }
                else if (y == g_board_height - 1)
                {
                    if (x == 0)
                    {
                        g_board[idx] = 'L';
                    }
                    else if (x == g_board_width - 1)
                    {
                        g_board[idx] = 'J';
                    }
                }
            }
        }

        debug_board();
        break;
    }
}
