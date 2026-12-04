#include "Common.h"

string g_board;
int g_board_width = 0;
int g_board_height = 0;
int g_board_length = 0;

char board_val(int x, int y)
{
	if (x < 0 || x >= g_board_width || y < 0 || y >= g_board_height)
	{
		return '0';
	}
	return g_board[x + y * g_board_width];
}

char board_val(int idx)
{
	return g_board[idx];
}

void get_board_pos(int idx, int& x, int& y)
{
	x = idx % g_board_width;
	y = idx / g_board_height;
}

struct TreePair
{
	TreePair(int t1, int t2) :
		tree_1(t1),
		tree_2(t2)
	{
		get_board_pos(tree_1, tree_1_x, tree_1_y);
		get_board_pos(tree_2, tree_2_x, tree_2_y);

		delta_x = tree_1_x - tree_2_x;
		delta_y = tree_1_y - tree_2_y;
	}

	int tree_1;
	int tree_1_x;
	int tree_1_y;

	int tree_2;
	int tree_2_x;
	int tree_2_y;

	int delta_x;
	int delta_y;

};

void load_board(bool load_sample = false)
{
	std::string file_name;
	if (load_sample)
	{
		file_name = "./Days/day3_sample.txt";
	}
	else
	{
		file_name = "./Days/day3.txt";
	}

	ifstream file(file_name);
	assert(file.is_open() && "File not found");

	string line;
	while (std::getline(file, line))
	{
		if (line.size() == 0)
		{
			break;
		}
		g_board += line;
		g_board_width = (int)line.size();

		g_board_height++;
	}

	g_board_length = g_board_width * g_board_height;
#ifdef AOC_DEBUG
	string the_output;
	for (int y = 0; y < g_board_height; y++)
	{
		for (int x = 0; x < g_board_width; x++)
		{
			the_output += board_val(x, y);
		}
		the_output += '\n';
	}

	AOC_LOG("Board width = " << g_board_width);
	AOC_LOG("Board height = " << g_board_height);
	AOC_LOG("Board len = " << g_board_length);
	AOC_LOG("\n");
	AOC_LOG(the_output);
#endif

}

/**
 *	Output = 1622
 */
void day_3_2()
{
	load_board();

	std::vector<TreePair> tree_pairs;

	for (int i = 0; i < g_board_length; i++)
	{
		if (board_val(i) == '#')
		{
			for (int j = i + 1; j < g_board_length; j++)
			{
				if (board_val(j) == '#')
				{
					TreePair new_pair(i, j);
					tree_pairs.push_back(new_pair);
				}
			}
		}
	}

	int num_squares = 0;
	for (int i = 0; i < tree_pairs.size(); i++)
	{
		TreePair pair_1 = tree_pairs[i];
		int delta_x = pair_1.delta_x;
		int delta_y = pair_1.delta_y;

		const int corner_3_x = pair_1.tree_2_x - delta_y;
		const int corner_3_y = pair_1.tree_2_y + delta_x;
		const int corner_4_x = pair_1.tree_1_x - delta_y;
		const int corner_4_y = pair_1.tree_1_y + delta_x;

		char corner_3 = board_val(corner_3_x, corner_3_y);
		char corner_4 = board_val(corner_4_x, corner_4_y);

		if (corner_3 == '#' && corner_4 == '#')
		{
			AOC_LOG("Tree found =====================");
			AOC_LOG("Corner 1 = (" << pair_1.tree_1_x << ", " << pair_1.tree_1_y << ")");
			AOC_LOG("Corner 2 = (" << pair_1.tree_2_x << ", " << pair_1.tree_2_y << ")");
			AOC_LOG("Corner 3 = (" << corner_3_x << ", " << corner_3_y << ")");
			AOC_LOG("Corner 4 = (" << corner_4_x << ", " << corner_4_y << ")");


			num_squares++;
		}

	}

	cout << "# of tree pairs = " << tree_pairs.size() << endl;
	cout << "# of squares = " << num_squares / 2<< endl;

}

/**
 *	Output = 329
 */
void day_3_1()
{
	load_board();

	size_t x = 0;
	size_t y = 0;


	x = 0, y = 0;
	size_t num_squares = 0;
	for (size_t y = 0; y < g_board_height; y++)
	{
		for (size_t x = 0; x < g_board_width; x++)
		{
			const char top_left = g_board[x + y * g_board_width];
			if (top_left != '#')
			{
				continue;
			}

			size_t next_x = x + 1;
			size_t next_y = y + 1;

			while (next_x < g_board_width && next_y < g_board_height)
			{
				const char top_right = g_board[next_x + y * g_board_width];
				const char bottom_left = g_board[x + next_y * g_board_width];
				const char bottom_right = g_board[next_x + next_y * g_board_width];
				if (top_right == '#' && bottom_left == '#' && bottom_right == '#')
				{
					num_squares++;
				}
				next_x++;
				next_y++;
			}
		}
	}
	cout << "Num squares = " << num_squares << endl;
	cout << "==================================" << endl << endl;
}
