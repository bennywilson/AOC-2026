#include "Common.h"

/**
 *  Output =
 */
void day_9_2()
{
    cout << "9_2" << endl;

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
}



bool is_valid_tile(int x, int y)
{
    if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
    {
        return false;
    }
    int idx = x + y * g_board_width;
    return g_board[idx] != '#';
}

using Connection = std::pair<int, int>;
struct Tile;
map<char, Tile> tile_map;
vector<Tile> tiles;


struct Tile
{
    char shape;
    int x, y;

    static void debug_board()
    {
        for (int i = 0; i < g_board_length; i ++)
        {
            if (i % g_board_width == 0)
            {
                cout << endl;
            }
            cout << tiles[i].shape;
        }

        cout << endl;

    }
    static int get_board_idx(int _inx, int _iny)
    {
        if (_inx < 0 || _inx >= g_board_width || _iny < 0 || _iny >= g_board_height)
        {
            return -1;
        }

        return _inx + _iny * g_board_width;
    }

    static char get_shape(int x, int y)
    {
        int idx = get_board_idx(x, y);
        if (idx == -1)
        {
            return 'X';
        }

        return tiles[idx].shape;
    }

    static bool valid_and_known(char s)
    {
        return s != '.' && s != 'X' && s != '#';
    }
    static bool matches(char src_shape, int target_shape, bool allow_damaged = true)
    {
        return src_shape == target_shape || (allow_damaged && src_shape == '.');
    }

    static bool has_right_link(char s, bool include_damaged = true)
    {
        return s == 'L' || s == '-' || s == 'F' || (include_damaged && s == '.');
    }

    static bool has_left_link(char s, bool include_damaged = true)
    {
        return s == 'J' || s == '-' || s == '7' || (include_damaged && s == '.');
    }

    static bool has_bottom_link(char s, bool include_damaged = true)
    {
        return s == '7' || s == '|' || s == 'F' || (include_damaged && s == '.');
    }

    static bool has_top_link(char s, bool include_damaged = true)
    {
        return s == '|' || s == 'J' || s == 'L' || (include_damaged && s == '.');
    }
    bool has_shape(char in_shape, bool allow_damaged = true)
    {
        char r = get_shape(x + 1, y);
        char l = get_shape(x - 1, y);
        char b = get_shape(x, y + 1);
        char t = get_shape(x, y - 1);
        if (in_shape == 'F')
        {
            if (!allow_damaged)
            {
                return has_left_link(r, false) && has_top_link(b, false);
            }

            if (has_bottom_link(t) || has_right_link(l))
            {
                return false;
            }

            return has_left_link(r) && has_top_link(b);
        }
        if (in_shape == '7')
        {
            if (!allow_damaged)
            {
                return(has_right_link(l, false) && has_top_link(b, false));
            }

            if (has_bottom_link(t) || has_left_link(r))
            {
                return false;
            }

            return has_right_link(l) && has_top_link(b);
        }

        if (in_shape == 'J')
        {
            if (!allow_damaged)
            {
                return has_right_link(l, false) && has_bottom_link(t, false);

            }

            if (has_top_link(b) || has_left_link(r))
            {
                return false;
            }

            return has_right_link(l) && has_bottom_link(t);
        }

        if (in_shape == 'L')
        {
            if (!allow_damaged)
            {
                return has_left_link(r, false) && has_bottom_link(t, false);
            }

            if (has_top_link(b) || has_right_link(l))
            {
                return false;
            }

            return has_left_link(r) && has_bottom_link(t);

        }

        if (in_shape == '-')
        {
            if (!allow_damaged)
            {
                return has_left_link(r, false) && has_right_link(l, false);
            }

            if (has_top_link(b) || has_bottom_link(t))
            {
                return false;
            }
            return has_left_link(r) && has_right_link(l);

        }

        if (in_shape == '|')
        {
            if (!allow_damaged)
            {
                return has_top_link(b, false) && has_bottom_link(t, false);
            }
            if (has_left_link(r) || has_right_link(l))
            {
                return false;
            }
            return has_top_link(b) && has_bottom_link(t);


        }
     /*   else if (in_shape == '7')
        {
            if (matches(t, '|') || matches(t, '7') || matches(t, 'F') ||
                matches(r, '-') || matches(r, 'J') || matches(r, '7'))
            {
                return false;
            }

            return matches(l, '-') && matches(b, '|');
        }
        else if (in_shape == 'J')
        {
            if (matches(b, '|') || matches(b, 'J') || matches(b, 'L') ||
                matches(r, '-') || matches(r, 'J') || matches(r, '7'))
            {
                return false;
            }

            return matches(l, '-') && matches(t, '|');
        }
        else if (in_shape == 'L')
        {
            if (matches(b, '|') || matches(b, 'J') || matches(b, 'L') ||
                matches(l, '-') || matches(l, 'L') || matches(l, 'F'))
            {
                return false;
            }

            return matches(r, '-') && matches(t, '|');
        }
        else if (in_shape == '-')
        {
            if (matches(b, '|') || matches(b, 'J') || matches(b, 'L') ||
                matches(l, '-') || matches(l, 'L') || matches(l, 'F'))
            {
                return false;
            }

            return matches(r, '-') && matches(t, '|');
        }*/
        return false;
    }
};

/**
 *  Output =
 */
void day_9_1()
{
    cout << "Day 9 Part 1\n";

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
   
   /* ['-'] = Tile{{Connection{0, 1}, Connection{2, 1}}};
    tile_map['|'] = Tile{ { Connection{1, 0}, Connection{1, 2}} };
    tile_map['F'] = Tile{ { Connection{2, 1}, Connection{1, 2}} };
    tile_map['7'] = Tile{ { Connection{0, 1}, Connection{1, 2}} };
    tile_map['L'] = Tile{ { Connection{2, 1}, Connection{1, 0}} };
    tile_map['J'] = Tile{ { Connection{0, 1}, Connection{1, 0}} };
    tile_map['#'] = Tile{ { Connection{1, 1}, Connection{1, 1}} };*/
//    tile_map['.'] = Tile{ { Connection{0, 0}, Connection{2, 2}} };

    for (int i = 0; i < g_board_length; i++)
    {
        int x = i % g_board_width;
        int y = i / g_board_width;
        Tile tile;
        tile.shape = g_board[i];
        tile.x = x;
        tile.y = y;
        tiles.push_back(tile);
    }


   // Tile::debug_board(); return;
   // debug_board();
    cout << "\n\n";
    int num_changes = -1;
    while (num_changes != 0)
    {
        num_changes = 0;
        for (int y = 0; y < g_board_height; y++)
        {
            for (int x = 0; x < g_board_width; x++)
            {
                const int idx = x + y * g_board_width;
                
                if (tiles[idx].shape != '.')
                {
                    continue;
                }

                if (x == 8 && y == 6)
                {
                    int breakhere = 0;
                    breakhere++;
                }
                int num_possible = 0;
                char shape = 0;

                // F --------------------------------
                if (tiles[idx].has_shape('F', false))
                {
                    tiles[idx].shape = 'F';
                    num_changes++;
                }
                if (tiles[idx].has_shape('F'))
                {
                    shape = 'F';
                    num_possible++;
                }


                // 7 --------------------------------
                if (tiles[idx].has_shape('7', false))
                {
                    tiles[idx].shape = '7';
                    num_changes++;
                    continue;
                }
                if (tiles[idx].has_shape('7'))
                {
                    shape = '7';
                    num_possible++;
                }

                // L --------------------------------
                if (tiles[idx].has_shape('L', false))
                {
                    tiles[idx].shape = 'L';
                    num_changes++;
                    continue;
                }
                if (tiles[idx].has_shape('L'))
                {
                    shape = 'L';
                    num_possible++;
                }

                // J --------------------------------
                if (tiles[idx].has_shape('J', false))
                {
                    tiles[idx].shape = 'J';
                    num_changes++;
                    continue;
                }
                if (tiles[idx].has_shape('J'))
                {
                    shape = 'J';
                    num_possible++;
                }

                // - --------------------------------
                if (tiles[idx].has_shape('-', false))
                {
                    tiles[idx].shape = '-';
                    num_changes++;
                    continue;
                }
                if (tiles[idx].has_shape('-'))
                {
                    shape = '-';
                    num_possible++;

                }

                // | --------------------------------
                if (tiles[idx].has_shape('|', false))
                {
                    tiles[idx].shape = '|';
                    num_changes++;
                    continue;
                }
                if (tiles[idx].has_shape('|'))
                {
                    shape = '|';
                    num_possible++;

                }
                if (num_possible == 1)
                {
                    num_changes++;
                    tiles[idx].shape = shape;
                }
            }

          //  Tile::debug_board();
        }
      //  debug_board();
      //  break;
    }

    Tile::debug_board();

    // Score
    int score = 0;
    for (int y = 0; y < g_board_height; y++)
    {
        for (int x = 0; x < g_board_width; x++)
        {
            const int idx = x + y * g_board_width;
            char shape = tiles[idx].shape;
            int base_score = 0;
            switch (shape)
            {
            case '|': base_score = 2; break;
            case '-': base_score = 3; break;
            case 'F': base_score = 5; break;
            case '7': base_score = 7; break;
            case 'L': base_score = 11; break;
            case 'J': base_score = 13; break;

            }
            int pos_factor = 1 + (1 * y) + (1000 * x);
            score += (base_score * pos_factor);
        }
    }

    cout << "Final score = " << score << endl;
}
