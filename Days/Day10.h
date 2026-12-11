#include "Common.h"


static set<int64_t> v;
static bool valid_cell(Vec2& cell)
{
    if (!cell.valid())
    {
        return false;
    }

    if (g_board[cell.index()] == '#')
    {
        return false;
    }

    if (v.contains(cell.index()))
    {
        return false;
    }

    return true;
}

static int64_t find_shelter(Vec2& start)
{
    queue<pair<Vec2, int64_t>> q;
    v.insert(start.index());
    q.push({ start, 0 });

    while (!q.empty())
    {
        auto [pos, dist] = q.front();
        q.pop();

        if (g_board[pos.index()] == 'S')
        {
            cout << "Found it! [" << start.x << ", " << start.y << "]" << " -> [" << pos.x << ", " << pos.y << "]. dist = " << dist << endl;
            return dist;
        }

        for (int i = 0; i < 4; i++)
        {
            static Vec2 offsets[4] = { Vec2(1, 0), Vec2(-1, 0), Vec2(0, 1), Vec2(0, -1) };
            Vec2 dest = pos+ offsets[i];
            if (valid_cell(dest))
            {
                v.insert(dest.index());
                q.push({dest, dist + 1});
            }
        }
    }

	return 0;
}

/**
 *  Output = 43687987200
 */
static void day_10_1()
{
    cout << "Day10 Part 1\n";

	string mazes[] = { "day10_1", "day10_2", "day10_3", "day10_4", "day10_5"};

	int64_t total_score = 1;

	for (auto maze : mazes)
	{
		load_inputs_2d(maze, 0, g_board, g_board_width, g_board_height, g_board_length);

		vector<Vec2> robot_pos;
		for (int i = 0; i < g_board_length; i++)
		{
			if (g_board[i] == '@')
			{
				int x = i % g_board_width;
				int y = i / g_board_width;
				Vec2 pos(x, y);
				robot_pos.push_back(pos);
			}
		}

		int64_t score = 0;
		for (auto pos : robot_pos)
		{
			score += find_shelter(pos);
		}

		cout << "Score = " << score << endl;
		total_score *= score;

		v.clear();
	}

	cout << "Total score = " << total_score;
}
