#include "Common.h"
#include <iostream>
#include <string>
#include <cctype>

enum class AccOp : int8_t
{
	none,
	add,
	subtract
};

enum class AccComp : int8_t
{
	none,
	less,
	greater
};

struct AccCommand
{
	AccCommand() :
		op(AccOp::none),
		comp(AccComp::none) {}

	AccOp op;
	AccComp comp;
	vector<int64_t> nums;
};

static string get_op(AccOp op)
{
	switch (op)
	{
		case AccOp::add: return "+"; break;
		case AccOp::subtract: return "-"; break;
		case AccOp::none: return "None"; break;
	}
	assert(0);
	return "none";
}

static string get_comp(AccComp comp)
{
	switch (comp)
	{
		case AccComp::greater: return ">"; break;
		case AccComp::less: return "<"; break;
		case AccComp::none: return "none"; break;
	}

	assert(0);
	return "none";
}

static vector<AccCommand> commands;

static vector<int64_t> get_nums(string& str)
{
	vector<int64_t> nums;

	for (int i = 0; i < str.size(); i++)
	{
		char c = str[i];
		if (std::isdigit(c) || (c == '-' && i < str.size() - 1 && str[i+1] != ' '))
		{
			int j = i + 1;
			while (j < str.size() && str[j] != ' ')
			{
				j++;
			}

			string substr = str.substr(i, j - i);
			//cout << "substr = [" << substr << "]" << endl;
			char* end = 0;
			int64_t n = strtoll(&str[i], &end, 10);
			nums.push_back(n);
			i = j + 1;
		}
	}

	assert(nums.size() > 0);
	return nums;
}

int64_t run_acc(int64_t val)
{
	for (auto command : commands)
	{
		if (command.comp == AccComp::none)
		{
			if (command.op == AccOp::add)
			{
				val = command.nums[0] + val;
			}
			else if (command.op == AccOp::subtract)
			{
				val = command.nums[0] - val;
			}
			else
			{
				assert(0);
			}
		}
		else if (command.op == AccOp::add)
		{
			if (command.comp == AccComp::greater)
			{
				if (val > command.nums[1])
				{
					val = command.nums[0] + val;
				}
			}
			else if (command.comp == AccComp::less)
			{
				if (val < command.nums[1])
				{
					val = command.nums[0] + val;
				}
			}
			else
			{
				assert(0);
			}
		}
		else if (command.op == AccOp::subtract)
		{
			if (command.comp == AccComp::greater)
			{
				if (val > command.nums[1])
				{
					val = command.nums[0] - val;
				}
			}
			else if (command.comp == AccComp::less)
			{
				if (val < command.nums[1])
				{
					val = command.nums[0] - val;
				}
			}
			else
			{
				assert(0);
			}
		}
	}

	return val; 
}

/**
 *  Output = 136497791
 */
static void day_11_1()
{
	cout << "Day11 Part 1\n";

	string input_buf;
	load_inputs_flat("day11", 0, input_buf);

	string line;

	istringstream input_stream(input_buf);

	while (getline(input_stream, line))
	{
		line = line.substr(line.find("=") + 2);
		AccCommand command;
		if (line.find(" + ") != string::npos)
		{
			command.op = AccOp::add;
		}
		else if (line.find(" - ") != string::npos)
		{
			command.op = AccOp::subtract;
		}
		else
		{
			assert(0);
		}

		if (line.find(" > ") != string::npos)
		{
			command.comp = AccComp::greater;
		}
		else if (line.find(" < ") != string::npos)
		{
			command.comp = AccComp::less;
		}

		command.nums = get_nums(line);
		commands.push_back(command);
		cout << "Line " << line << ".	[op = " << get_op(command.op) << "]	[comp = " << get_comp(command.comp) << "]	[Nums = ";
		for (auto n : command.nums)
		{
			cout << n << ",";
		}
		cout << "]\n";
		cout << endl;
	}

	cout << "run_acc() on 2026 returns " << run_acc(2026) << endl;
	cout << "run_acc() on 412 returns " << run_acc(412) << endl;


	for (int64_t i = 0; i < INT64_MAX; i++)
	{
		int64_t v = run_acc(i);
		if (v == 2026)
		{
			cout << "[" << i << "] = " << v << endl;
		}
	}
}