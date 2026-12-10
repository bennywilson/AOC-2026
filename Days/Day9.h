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
struct Tile
{
    array<pair<int, int>, 2> connections;

    bool has_connection(const Tile& t2)
    {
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
};

map<char, Tile> tile_map;
/**
 *  Output =
 */
void day_9_1()
{
    cout << "Day 9 Part 1\n";

    load_inputs_2d("day9", 1, g_board, g_board_width, g_board_height, g_board_length);
   
    map<char, Tile> tile_map;
    tile_map['-'] = Tile{ { Connection{0, 1}, Connection{2, 1} } };
    tile_map['|'] = Tile{ { Connection{1, 0}, Connection{1, 2}} };
    tile_map['F'] = Tile{ { Connection{2, 1}, Connection{1, 2}} };
    tile_map['7'] = Tile{ { Connection{0, 1}, Connection{1, 2}} };
    tile_map['L'] = Tile{ { Connection{2, 1}, Connection{1, 0}} };
    tile_map['J'] = Tile{ { Connection{0, 1}, Connection{1, 0}} };
    tile_map['#'] = Tile{ { Connection{1, 1}, Connection{1, 1}} };
   // cout << "- and | " << tile_map['7'].has_connection(tile_map['7']) << endl;
   for (auto t1 : tile_map)
   {
        for (auto t2 : tile_map)
        {
            cout << t1.first << " and " << t2.first << " = " << t1.second.has_connection(t2.second) << endl;
        }
    }
   // cout << "- and | " << tile_map['-'].has_connection(tile_map['|']) << endl;
 //   cout << "- and | " << tile_map['|'].has_connection(tile_map['-']) << endl;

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
                
                if (x == 1 && y == 0)
                {
                    cout << "(0,1)" << endl;
                }
                // Skip obstructions
                if (g_board[idx] == '#' || g_board[idx] != '.')
                {
                    continue;
                }

                int num_possibilities = 0;
                char node = 0;

                if (is_valid_tile(x, y - 1) &&
                    is_valid_tile(x, y + 1) &&
                    !is_valid_tile(x - 1, y - 1) &&
                    !is_valid_tile(x + 1, y + 1))
                {
                    node = '|';
                    num_possibilities++;
                }

                if (is_valid_tile(x - 1, y) &&
                    is_valid_tile(x + 1, y) &&
                    !is_valid_tile(x, y - 1) &&
                    !is_valid_tile(x, y + 1))
                {
                    node = '-';
                    num_possibilities++;
                }
                if (is_valid_tile(x + 1, y) &&
                    is_valid_tile(x, y + 1) &&
                    !is_valid_tile(x - 1, y) &&
                    !is_valid_tile(x, y - 1))
                {
                    node = 'F';
                    num_possibilities++;
                }

                if (is_valid_tile(x - 1, y) &&
                    is_valid_tile(x, y + 1) &&
                    !is_valid_tile(x + 1, y) &&
                    !is_valid_tile(x, y - 1))
                {
                    node = '7';
                    num_possibilities++;
                }
                if (is_valid_tile(x, y - 1) &&
                    is_valid_tile(x + 1, y) &&
                    !is_valid_tile(x, y + 1) &&
                    !is_valid_tile(x - 1, y))
                {
                    node = 'L';
                    num_possibilities++;
                }
                if (is_valid_tile(x, y - 1) &&
                    is_valid_tile(x - 1, y) &&
                    !is_valid_tile(x, y + 1) &&
                    !is_valid_tile(x + 1, y))
                {
                    node = 'J';
                    num_possibilities++;
                }

                if (num_possibilities == 1)
                {
                    g_board[idx] = node;
                    num_changes++;
                }
            }
        }

      //  debug_board();
      //  break;
    }
 //   debug_board();
}
