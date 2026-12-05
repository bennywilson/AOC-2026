#include "Common.h"

#include <cstdlib>
#include <cerrno>
#include <climits>
#include <string>
#include <format>
#include <optional>
#include <set>

/**
 *	Output =
 */
void day_5_2()
{
	string input_buf;
	load_inputs_flat("day5", false, input_buf);

	cout << "Day 5 - 2" << endl;
}

// [9] [*9] [/2] [1->9] [oct] [bksp]
int press_button(const int start_val, const string& button)
{
	errno = 0;
	int digit = (int)button[1] - (int)'0';

	if (button[2] == ']' && digit >= 0 && digit <= 9)
	{
		/*int mult = 10;
		while (mult <= start_val) {
			mult *= 10;
		}*/
		return digit + start_val * 10;

	}

	if (button[1] == '*')
	{
		int op2 = button[2] - '0';
		return start_val * op2;
	}
	else if (button[1] == '/')
	{
		int op2 = button[2] - '0';
		return start_val / op2;
	}
	else if (button[2] == '-' && button[3] == '>')
	{
		char op1 = button[1];
		char op2 = button[4];
		string start_val_string = std::to_string(start_val);
		std::replace(start_val_string.begin(), start_val_string.end(), op1, op2);
		return std::stoi(start_val_string);
	
	}
	else if (button[1] == 'o' && button[2] == 'c' && button[3] == 't')
	{
		std::string oct_str = std::format("{:o}", start_val);
		return std::stoi(oct_str);
	}
	else if (button[1] == 'b' && button[2] == 'k' && button[3] == 's' && button[4] == 'p')
	{
		return start_val / 10;
	}
	return -1;
}

/**
 *	Output = 24948
 */
void day_5_1()
{
	string input_buf;
	load_inputs_flat("day5", false, input_buf);

	std::istringstream iss(input_buf);
	std::vector<std::string> tokens;
	std::string token;

	while (iss >> token)
	{
		tokens.push_back(token);
	}

	// Prefill set with all possible first presses
	set<int> h;
	for (auto& t : tokens)
	{
		if (t.length() == 3)
		{
			h.insert(t[1] - '0');
		}
		else if (t[2] == '-')
		{
			h.insert(t[4] - '0');
		}
	}

	// Calculate 2 levels (button presses) of values in the set
	for (int i = 0; i < 2; i++)
	{
		set<int> h2;
		for (auto start_val : h)
		{
			for (const auto& t : tokens)
			{
				int res = press_button(start_val, t);
				//cout << t << ": " << res << endl;
				h2.insert(res);
			}
		}
		h = h2;
	}

	int sum = 0;
	for (auto v : h)
	{
		cout << "-> " << v << endl;
		sum += v;
	}
	cout << sum << endl;
}
