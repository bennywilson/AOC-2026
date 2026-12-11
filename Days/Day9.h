#include "Common.h"

struct Tile;
static vector<Tile> tiles;

struct Tile
{
    char shape;
    int x, y;

    static void debug_board(int marker = -1)
    {
        for (int i = 0; i < g_board_length; i ++)
        {
            if (i % g_board_width == 0)
            {
                cout << endl;
            }
            if (i == marker)
            {
                cout << "*";
            }
            else
            {
                cout << tiles[i].shape;
            }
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
     
        return false;
    }
};


enum class Dir : int { right, bottom, left, top };

static set<int> visited = { -1 };

static int get_idx(int x, int y)
{
    if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
    {
        return -1;
    }
    return x + y * g_board_width;
}

//#define DO_TRACE

#ifdef DO_TRACE
    #define TRACE_LOG(x) { std::cout << x << '\n'; }
#else
    #define TRACE_LOG(x) { }
#endif

string tab;

int num_blockers = 0;
static bool is_done()
{
    bool done = (int)visited.size() == g_board_length - num_blockers;

    return done;
}

static char can_go_left(int idx)
{
    if (idx == -1)
    {
        return false;
    }
    char shape = tiles[idx].shape;
    return shape == '.' || shape == 'L' || shape == 'F' || shape == '-';
}

static char can_go_right(int idx)
{
    if (idx == -1)
    {
        return false;
    }
    char shape = tiles[idx].shape;
    return shape == '.' || shape == '7' || shape == 'J' || shape == '-';
}

static char can_go_up(int idx)
{
    if (idx == -1)
    {
        return false;
    }
    char shape = tiles[idx].shape;
    return shape == '.' || shape == '7' || shape == 'F' || shape == '|';
}

static char can_go_down(int idx)
{
    if (idx == -1)
    {
        return false;
    }
    char shape = tiles[idx].shape;
    return shape == '.' || shape == 'J' || shape == '|' || shape == 'L';
}


static int64_t trace_circuit(int x, int y, Dir from)
{
    if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
    {
        return 0;
    }


    if (x == 0 && y == 0)
    {
        static int breakhere;
        breakhere++;
    }
    int idx = x + y * g_board_width;
    TRACE_LOG(tab << "Visiting [" << x << ", " << y << "] [" << idx << "]");
    if (visited.contains(idx))
    {
        TRACE_LOG(tab << "already visisted");
        return 0;
    }
    visited.insert(idx);


    tab += "   ";
    if (x ==0 && y == 1)
    {
        static int breakhere = 0;
        breakhere++;
    }
    char s = tiles[idx].shape;
    if (s == '#')
    {
        return 0;
    }
    bool done = is_done();

   /* if (is_done())
    {
        int64_t base_score = 0;
        switch (s)
        {
        case '|': base_score = 2; break;
        case '-': base_score = 3; break;
        case 'F': base_score = 5; break;
        case '7': base_score = 7; break;
        case 'L': base_score = 11; break;
        case 'J': base_score = 13; break;
     //   default: assert(false);
        }

        Tile::debug_board();
        int64_t pos_factor = 1 + (1 * y) + (1000 * x);
        base_score += (base_score * pos_factor);
        g_board[idx] = '*';
        return base_score;
    }*/

#ifdef DO_TRACE
    Tile::debug_board(idx);
#endif
    int left_idx = get_idx(x - 1, y);
    int right_idx = get_idx(x + 1, y);
    int top_idx = get_idx(x, y - 1);
    int bottom_idx = get_idx(x, y + 1);
    bool visited_left = visited.contains(left_idx) || !can_go_left(left_idx);
    bool visited_right = visited.contains(right_idx) || !can_go_right(right_idx);
    bool visited_top = visited.contains(top_idx) || !can_go_up(top_idx);
    bool visited_bottom = visited.contains(bottom_idx) || !can_go_down(bottom_idx);

    static size_t max_val = 0;

    if (visited.size() > max_val)
    {
        max_val = visited.size();
        cout << max_val << endl;
    }
    TRACE_LOG(tab << "Shape = " << s);
    
    /*
        F-7#F7
        L.....
        F..JF.
        L..7..
        F.....
        L-J#LJ
    */

    int64_t score = 0;
    switch (s)
    {
    case '#': {
        break;
        }
        case 'F':
        {
            if (from == Dir::bottom && !visited_right)
            {
                TRACE_LOG(tab << "Going Right");
                score += trace_circuit(x + 1, y, Dir::left);
            }
            else if (from == Dir::right && !visited_bottom)
            {
                TRACE_LOG(tab << "Going down");
                score += trace_circuit(x, y + 1, Dir::top);
            }
            else
            {
          //      assert(false);
            }
            break;
        }
        case '-':
        {
            if (from == Dir::left && !visited_right)
            {
                TRACE_LOG(tab << "Going Right");
                score += trace_circuit(x + 1, y, Dir::left);
            }
            else if (from == Dir::right && !visited_left)
            {
                TRACE_LOG(tab << "Going left");
                score += trace_circuit(x - 1, y, Dir::right);
            }
            break;
        }
        case '|':
        {
            if (from == Dir::bottom && !visited_top)
            {
                TRACE_LOG(tab << "Going up");
                score += trace_circuit(x, y - 1, Dir::bottom);
            }
            else if (from == Dir::top && !visited_bottom)
            {
                TRACE_LOG(tab << "Going down");
                score += trace_circuit(x, y + 1, Dir::top);
            }
            else
            {
           //     assert(0);
            }

            break;
        }
        case '7':
        {
            if (from == Dir::left && !visited_bottom)
            {
                TRACE_LOG(tab << "Going Down");
                score += trace_circuit(x, y + 1, Dir::top);
            }
            else if (from == Dir::bottom && !visited_left)
            {
                TRACE_LOG(tab << "Going left");
                score += trace_circuit(x - 1, y, Dir::right);
            }
            else
            {
             //   assert(0);
            }

            break;
        }
        case 'J':
        {
            if (from == Dir::left && !visited_top)
            {
                TRACE_LOG(tab << "Going Up");
                score += trace_circuit(x, y - 1, Dir::bottom);
            }
            else if (from == Dir::top && !visited_left)
            {
                TRACE_LOG(tab << "Going left");
                score += trace_circuit(x - 1, y, Dir::right);
            }
            else
            {
              //  assert(0);
            }

            break;
        }
        case 'L':
        {
            if (from == Dir::top && !visited_right)
            {
                TRACE_LOG(tab << "Going Right");
                score += trace_circuit(x + 1, y, Dir::left);
            }
            else if (from == Dir::right && !visited_top)
            {
                TRACE_LOG(tab << "Going up");
                score += trace_circuit(x , y - 1, Dir::bottom);
            }
            else
            {
      //          assert(0);
            }
            break;
        }
        case '.':
        {
            if (idx == 7)
            {
                static int breakhere = 0;
                breakhere++;
            }
            // F 7 J L - |
            if (from == Dir::top)
            {
                
                tiles[idx].shape = '|'; if (!visited_bottom) { score += trace_circuit(x, y + 1, Dir::top); if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]") };
                tiles[idx].shape = 'L'; if (!visited_right) { score += trace_circuit(x + 1, y, Dir::left); if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]") };
                tiles[idx].shape = 'J'; if (!visited_left) { score += trace_circuit(x - 1, y, Dir::right);  if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]") };
               // tiles[idx].shape = '.';
            }
            else if (from == Dir::left)
            {
                tiles[idx].shape = '7'; if (!visited_bottom) { score += trace_circuit(x, y + 1, Dir::top); if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]") };
                tiles[idx].shape = 'J'; if (!visited_top) { score += trace_circuit(x, y - 1, Dir::bottom); if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
                tiles[idx].shape = '-'; if (!visited_right) { score += trace_circuit(x + 1, y, Dir::left); if (is_done()) break; TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
           //     tiles[idx].shape = '.';
            }
            else if (from == Dir::right)
            {
                tiles[idx].shape = 'F'; if (!visited_bottom) { score += trace_circuit(x, y + 1, Dir::top); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
                tiles[idx].shape = 'L'; if (!visited_top) { score += trace_circuit(x, y - 1, Dir::bottom); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
                tiles[idx].shape = '-'; if (!visited_left) { score += trace_circuit(x - 1, y, Dir::right); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
         //       tiles[idx].shape = '.';
            }
            else if (from == Dir::bottom)
            {
                tiles[idx].shape = 'F'; if (!visited_right) { score += trace_circuit(x + 1, y, Dir::left); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
                tiles[idx].shape = '7'; if (!visited_left) { score += trace_circuit(x - 1, y, Dir::right); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
                tiles[idx].shape = '|'; if (!visited_top) { score += trace_circuit(x, y - 1, Dir::bottom); if (is_done()) break;TRACE_LOG(tab << "Back to  [" << x << ", " << y << "]"); };
             //   tiles[idx].shape = '.';
            }
            else
            {
                assert(0);
            }
       //     visited.erase(idx);

        }
    }

   if (done)
    {
      // Tile::debug_board();
       // Score
       int64_t score = 0;
       for (int y = 0; y < g_board_height; y++)
       {
           for (int x = 0; x < g_board_width; x++)
           {
               const int idx = x + y * g_board_width;
               char shape = tiles[idx].shape;
               int64_t base_score = 0;
               switch (shape)
               {
               case '|': base_score = 2; break;
               case '-': base_score = 3; break;
               case 'F': base_score = 5; break;
               case '7': base_score = 7; break;
               case 'L': base_score = 11; break;
               case 'J': base_score = 13; break;
           //    case '#': num_blockers++; break;

               }
               int64_t pos_factor = 1 + (1 * y) + (1000 * x);
               score += (base_score * pos_factor);
           }
       }

       cout << "Part 2 score = " << score << endl << endl;
       exit(0);
    }
    visited.erase(idx);
    if (tab.size() > 3)
    {
        tab.resize(tab.size() - 3);
    }
#ifdef DO_TRACE
    Tile::debug_board(idx);
#endif
    TRACE_LOG(tab << "Done here");
    int64_t base_score = 0;
    int was = s;


    switch (tiles[idx].shape)
    {
    case '|': base_score = 2; break;
    case '-': base_score = 3; break;
    case 'F': base_score = 5; break;
    case '7': base_score = 7; break;
    case 'L': base_score = 11; break;
    case 'J': base_score = 13; break;
    default: assert(false);


    }
    int64_t pos_factor = 1 + (1 * y) + (1000 * x);
    base_score += (base_score * pos_factor);
    if (s == '.')
    {
        tiles[idx].shape = '.';
    }
   // getchar();
    return score + base_score;
}

/**
 *  Output = 7975420938
 */
static void day_9()
{
    cout << "Day 9 Part 1\n";
    
    load_inputs_2d("day9", 0, g_board, g_board_width, g_board_height, g_board_length);
   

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

   // Tile::debug_board();

    // Score
    int64_t score = 0;
    for (int y = 0; y < g_board_height; y++)
    {
        for (int x = 0; x < g_board_width; x++)
        {
            const int idx = x + y * g_board_width;
            char shape = tiles[idx].shape;
            int64_t base_score = 0;
            switch (shape)
            {
            case '|': base_score = 2; break;
            case '-': base_score = 3; break;
            case 'F': base_score = 5; break;
            case '7': base_score = 7; break;
            case 'L': base_score = 11; break;
            case 'J': base_score = 13; break;
            case '#': num_blockers++; break;

            }
            int64_t pos_factor = 1 + (1 * y) + (1000 * x);
            score += (base_score * pos_factor);
        }
    }

    cout << "Tracing circuit =========\n";
    Dir from_dir = Dir::left;
    switch (tiles[0].shape)
    {
    case 'F': from_dir = Dir::bottom; break;
    case '7': from_dir = Dir::bottom; break;
    case 'L': from_dir = Dir::top; break;
    case 'J': from_dir = Dir::top; break;
    case '-': from_dir = Dir::left; break;
    case '|': from_dir = Dir::bottom; break;
    }
    cout << "Part 1 score = " << score << endl;

    for (int i = 0; i < g_board_length; i++)
    {
        if (i % g_board_width == 0)
        {
            cout << endl;
        }
        cout << g_board[i];
    }
    int64_t trace_score = trace_circuit(0, 0, from_dir);
    cout << "Part 2 score = " << trace_score << endl;
    Tile::debug_board();

  /*  for (int i = 0; i < g_board_length; i++)
    {
        if (i % g_board_width == 0)
        {
            cout << endl;
        }
        cout << g_board[i];
    }*/

    cout << endl;
    // Part 2

}
