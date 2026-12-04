#include "Common.h"

string g_board;
int32_t g_board_width = 0;
int32_t g_board_height = 0;


void DayThree_2()
{
	ifstream file("./Days/day3_sample.txt");
	//ifstream file("./Days/day3.txt");
	if (!file.is_open())
	{
		return;
	}

	
}


/**
 *	Output = 329
 */
void DayThree_1()
{
//	ifstream file("./Days/day3_sample.txt");
	ifstream file("./Days/day3.txt");
	if (!file.is_open())
	{
		return;
	}

	string line;
	while (std::getline(file, line))
	{
		if (line.size() == 0)
		{
			break;
		}
		g_board += line;
		g_board_width = (int32_t)line.size();

		g_board_height++;
	}

	size_t x = 0;
	size_t y = 0;

#ifdef AOC_DEBUG
	string the_output;
	for (size_t y = 0; y < g_board_height; y++)
	{
		for (size_t x = 0; x < g_board_width; x++)
		{
			the_output += g_board[x + y * g_board_width];
		}
		the_output += '\n';
	}
	AOC_LOG("Board width = " << g_board_width);
	AOC_LOG("Board height = " << g_board_height);
	AOC_LOG("\n");
	AOC_LOG(the_output);
#endif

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
