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

struct Tile
{
    array<pair<int, int>, 2> connections;

    bool has_connection(int x, int y, bool skip_damaged = false)
    {
        if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
        {
            return false;
        }
        char t2_char = g_board[x + y * g_board_width];

        if (skip_damaged && t2_char == '.')
        {
            return false;
        }

        Tile t2 = tile_map[t2_char];

        for (int i = 0; i < 2; i++)
        {
            int our_x_delta = connections[i].first - 1;
            int our_y_delta = connections[i].second - 1;

            for (int j = 0; j < 2; j++)
            {
                int their_x_delta = t2.connections[j].first - 1;
                int their_y_delta = t2.connections[j].second - 1;

                if (our_x_delta * their_x_delta < 0 || our_y_delta * their_y_delta < 0)
                {
                    return true;
                }
            }
        }
        return false;
    }

    bool can_connect_left()
    {
        return connections[0].first == 0 || connections[1].first == 0;
    }

    bool can_connect_right()
    {
        return connections[0].first == 2 || connections[1].first == 2;
    }

    bool can_connect_top()
    {
        return connections[0].second == 0 || connections[1].second == 0;
    }

    bool can_connect_bottom()
    {
        return connections[0].second == 2 || connections[1].second == 2;
    }
};

int num_possible(int x, int y)
{
    if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
    {
        return 0;
    }

    char tile = g_board[x + y * g_board_width];
    int possible = 0;
    for (int yy = y - 1; yy <= y + 1; yy += 2)
    {
        if (yy < 0 || yy >= g_board_height)
        {
            continue;
        }

        for (int xx = x - 1; xx <= x + 1; xx += 2)
        {
            if (xx < 0 || xx >= g_board_width)
            {
                continue;
            }
            
            char t2 = g_board[xx + yy * g_board_width];
            if (tile_map[tile].has_connection(xx, yy))
            {
                possible++;
            }
        }
    }

    return possible;
}

char get_tile(int x, int y)
{
    return g_board[x + y * g_board_width];
}

/**
 *  Output =
 */
void day_9_1()
{
    cout << "Day 9 Part 1\n";

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
   
    tile_map['-'] = Tile{ { Connection{0, 1}, Connection{2, 1} } };
    tile_map['|'] = Tile{ { Connection{1, 0}, Connection{1, 2}} };
    tile_map['F'] = Tile{ { Connection{2, 1}, Connection{1, 2}} };
    tile_map['7'] = Tile{ { Connection{0, 1}, Connection{1, 2}} };
    tile_map['L'] = Tile{ { Connection{2, 1}, Connection{1, 0}} };
    tile_map['J'] = Tile{ { Connection{0, 1}, Connection{1, 0}} };
    tile_map['#'] = Tile{ { Connection{1, 1}, Connection{1, 1}} };
    tile_map['.'] = Tile{ { Connection{0, 0}, Connection{2, 2}} };

   for (auto t1 : tile_map)
   {
        for (auto t2 : tile_map)
        {
   //         cout << t1.first << " and " << t2.first << " = " << t1.second.has_connection(t2.second) << endl;
        }
    }
 
   cout << num_possible(1, 0) << endl;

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
                
                if (g_board[idx] != '.')
                {
                    continue;
                }

                if (x == 0 && y == 1)
                {
                    int breakhere = 0;
                    breakhere++;
                }
                int num_possible = 0;
                char shape = 0;

                if (tile_map['.'].has_connection(x - 1, y) && tile_map['.'].has_connection(x + 1, y))
                {
                    if (tile_map['-'].has_connection(x - 1, y, true) && tile_map['-'].has_connection(x + 1, y, true))
                    {
                        g_board[idx] = '-';
                        num_changes++;
                        break;
                    }

                    shape = '-';
                    num_possible++;
                }

                if (tile_map['.'].has_connection(x, y - 1) && tile_map['.'].has_connection(x, y + 1))
                {
                    if (tile_map['|'].has_connection(x, y - 1, true) && tile_map['|'].has_connection(x, y + 1, true))
                    {
                        g_board[idx] = '|';
                        num_changes++;
                        break;
                    }

                    shape = '|';
                    num_possible++;
                }

                if (tile_map['.'].has_connection(x + 1, y) && tile_map['.'].has_connection(x, y + 1))
                {
                    if (tile_map['F'].has_connection(x + 1, y, true) && tile_map['F'].has_connection(x, y + 1, true))
                    {
                        g_board[idx] = 'F';
                        num_changes++;
                        break;
                    }

                    shape = 'F';
                    num_possible++;
                }

                if (tile_map['.'].has_connection(x - 1, y) && tile_map['.'].has_connection(x, y + 1))
                {
                    if (tile_map['7'].has_connection(x - 1, y, true) && tile_map['7'].has_connection(x, y + 1, true))
                    {
                        g_board[idx] = '7';
                        num_changes++;
                        break;
                    }
                    shape = '7';
                    num_possible++;
                }

                if (tile_map['.'].has_connection(x, y - 1) && tile_map['.'].has_connection(x - 1, y))
                {
                    if (tile_map['J'].has_connection(x, y - 1, true) && tile_map['J'].has_connection(x - 1, y, true))
                    {
                        g_board[idx] = 'J';
                        num_changes++;
                        break;
                    }
                    shape = 'J';
                    num_possible++;
                }

                if (tile_map['.'].has_connection(x, y - 1) && tile_map['.'].has_connection(x + 1, y))
                {
                    if (tile_map['L'].has_connection(x, y - 1, true) && tile_map['L'].has_connection(x + 1, y, true))
                    {
                        g_board[idx] = 'L';
                        num_changes++;
                        break;;
                    }
                    shape = 'L';
                    num_possible++;
                }

                if (num_possible == 1)
                {
                    num_changes++;
                    g_board[idx] = shape;
                }
              //  cout << "(" << x << ", " << y << "): " << possible << endl;
            }
        }

      //  debug_board();
      //  break;
    }
    debug_board();
}
