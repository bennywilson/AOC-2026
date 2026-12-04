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

/**
 *	Output = 
 */
void day_4_1()
{
	string input_buf;
	load_inputs_flat("day4", true, input_buf);

	std::istringstream stream(input_buf);
	std::string line;
	std::vector<std::string> lines;

	while (std::getline(stream, line)) {
		lines.push_back(line);
	}

	const char colors[] = { 'r', 'o', 'y', 'g', 'b', 'v' };
	int score = 0;
	for (int i = 0; i < lines.size(); i++)
	{
		AOC_LOG("Line " << i << ": " << lines[i] << "==================================");
		string cur_line = lines[i];

		for (int c = 0; c < 6; c++)
		{
			char wild_char = colors[c];
			AOC_LOG("	Wild char = " << wild_char << endl);

			for (int j = 1; j < cur_line.size(); j++)
			{
				string seg = cur_line.substr(0, j);
				std::replace(seg.begin(), seg.end(), '?', wild_char);

				AOC_LOG("		Seg = " << seg);

				if (seg == "rgb")
				{
					static int breakhere = 0;
					breakhere++;
				}
				int seg_len = (int)seg.length();
				bool matches = true;
				for (int k = j; k < cur_line.size(); k += seg_len)
				{
					string next_seg = cur_line.substr(k, seg_len);
					std::replace(next_seg.begin(), next_seg.end(), '?', wild_char);
					AOC_LOG("			Next seg = " << next_seg);
					if (next_seg != seg)
					{
						if (!is_sub_seq(seg, next_seg))
						{
							matches = false;
						}
						break;
					}
				}

				if (matches)
				{
					score += (int)seg.length();
					AOC_LOG("		Match found! Seg = " << seg << ".  Score = " << seg.length() << "=================================");
					break;
				}
			}
		}
	}
}
