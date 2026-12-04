#include "Common.h"



bool is_sub_seq(const std::string& src, const std::string& sub)
{
	int i = 0;
	for (int j = 0; j < src.length() && i < sub.length(); j++)
	{
		if (sub[i] == src[j])
		{
			i++;
		}
	}
	return i == sub.length();
}

/**
 *	Output =
 */
void day_4_2()
{
	string input_buf;

	load_inputs_flat("day4", true, input_buf);
	//load_inputs_flat("day4", false, input_buf);

}

bool is_wildcard_done(const string line, const std::vector<int>& wild_card_indices)
{
	if (wild_card_indices.size() == 0)
	{
		return true;
	}

	for (auto idx : wild_card_indices)
	{
		if (line[idx] != 'v')
		{
			return false;
		}
	}

	return true;
}

std::unordered_map<char, int> colors =
{
	{'r', 0},
	{'o', 1},
	{'y', 2},
	{'g', 3},
	{'b', 4},
	{'v', 5},
};

std::unordered_map<char, int> colors_map =
{
	{0, 'r'},
	{1, 'o'},
	{2, 'y'},
	{3, 'g'},
	{4, 'b'},
	{5, 'v'},
};

/**
 *	Output = 7904
 */
void day_4_1()
{
	string input_buf;
	load_inputs_flat("day4", false, input_buf);

	// Convert input buf to an array of strings
	std::istringstream stream(input_buf);
	std::string line;
	std::vector<std::string> lines;
	while (std::getline(stream, line))
	{
		lines.push_back(line);
	}

	int64_t total_score = 0;
	for (int i = 0; i < lines.size(); i++)
	{
		AOC_LOG("Line " << i << ": " << lines[i] << "==================================");
		string cur_line = lines[i];

	
		std::vector<int> wild_card_indices;

		// Find wild cards
		for (int w = 0; w < cur_line.size(); w++)
		{
			if (cur_line[w] == '?')
			{
				wild_card_indices.push_back(w);
				cur_line[w] = 'r';
			}
		}

		int num_perms = 0;

		int64_t line_score = INT_MAX;
		do
		{
			AOC_LOG("Cur Line = " << cur_line);
			for (int j = 1; j < cur_line.size(); j++)
			{
				string src_seg = cur_line.substr(0, j);

				//AOC_LOG("  Seg = " << src_seg);

				int seg_len = (int)src_seg.length();
				bool matches = true;
				for (int k = j; k < cur_line.size(); k += seg_len)
				{
					string next_seg = cur_line.substr(k, seg_len);
					//AOC_LOG("			Next seg = " << next_seg);
					if (next_seg != src_seg)
					{
						// Allow partial segments
						if (next_seg.size() >= src_seg.size() || src_seg.compare(0, next_seg.size(), next_seg) != 0)
						{
							matches = false;
						}
						break;
					}
				}

				if (matches)
				{
					if ((int)src_seg.length() < line_score)
					{
						line_score = (int64_t)src_seg.length();
						AOC_LOG("		Match found! lowest score = " << line_score);

					}
					break;
				}
			}
			
			
			if (is_wildcard_done(cur_line, wild_card_indices))
			{
				break;
			}

			// Adder
			int carry = 1;
			for (int sum = 0; sum < wild_card_indices.size(); sum++)
			{
				int digit = colors[cur_line[wild_card_indices[sum]]] + carry;
				if (digit == 6)
				{
					cur_line[wild_card_indices[sum]] = 'r';
					carry = 1;
				}
				else
				{
					cur_line[wild_card_indices[sum]] = colors_map[digit];
					carry = 0;
				}
			}
			
			num_perms++;
		} while (1);

		if (line_score == INT_MAX)
		{
			total_score += cur_line.length();
		}
		else
		{
			total_score += line_score;
		}
	}

	cout << "Total score = " << total_score;
}
