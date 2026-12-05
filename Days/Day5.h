#include "Common.h"

#include <cstdlib>
#include <cerrno>
#include <climits>
#include <string>
#include <format>
#include <optional>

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
	char* digit = nullptr;
	errno = 0;
	long val = std::strtol(button.c_str(), &digit, 10);

	if (digit == button.c_str() || *digit != '\0' || errno == ERANGE || val < INT_MIN || val > INT_MAX)
	{	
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
	
	int mult = 10;
	while (mult <= start_val) {
		mult *= 10;
	}
	return static_cast<int>(val) * mult + start_val;
}

/**
 *	Output =
 */
void day_5_1()
{
	string input_buf;
	load_inputs_flat("day5", true, input_buf);

	std::istringstream iss(input_buf);
	std::vector<std::string> tokens;
	std::string token;

	while (iss >> token)
	{
		tokens.push_back(token);
	}

	for (const auto& t : tokens)
	{
		int start = 9;
		for (const auto& a: tokens)
		{
			cout << " - " << press_button(2, "[bksp]") << endl;
		}
	}

	cout << input_buf << endl;
	cout << "Day 5 - 1" << endl;
}
