#include "Common.h"

int64_t press_button(const int64_t start_val, const string& button)
{
	errno = 0;
	int64_t digit = (int64_t)button[1] - (int64_t)'0';

	// Digit pressed
	if (button[2] == ']' && digit >= 0 && digit <= 9)
	{
		return digit + start_val * 10;

	}

	// Command pressed
	if (button[1] == '*')
	{
		int64_t op2 = button[2] - '0';
		return start_val * op2;
	}
	else if (button[1] == '/')
	{
		int64_t op2 = button[2] - '0';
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

	assert(false);

	return -1;
}

int64_t press_button_clip(const int64_t start_val, const string& button)
{
	int64_t ret_val = press_button(start_val, button);
	if (ret_val <= 9999)
	{
		return ret_val;
	}
	return start_val;
}

/**
 *	Output = 37933554
 */
void day_5_2()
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

	//cout << press_button_clip(8192, "[*2]") << endl;

	// Prefill set with all possible first presses
	set<int64_t> h;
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

	// Calculate levels until no more new entries are added
	while(1)
	{
		set<int64_t> h2;
		for (auto start_val : h)
		{
			for (const auto& t : tokens)
			{
				int64_t res = press_button_clip(start_val, t);
				//cout << t << ": " << res << endl;
				h2.insert(res);
			}
		}

		if (h.size() == h2.size())
		{
			break;
		}
		h = h2;
	}

	int64_t sum = 0;
	for (auto v : h)
	{
		//cout << "-> " << v << endl;
		sum += v;
	}
	cout << sum << endl;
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
	set<int64_t> h;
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
	for (int64_t i = 0; i < 2; i++)
	{
		set<int64_t> h2;
		for (auto start_val : h)
		{
			for (const auto& t : tokens)
			{
				int64_t res = press_button(start_val, t);
				//cout << t << ": " << res << endl;
				h2.insert(res);
			}
		}
		h = h2;
	}

	int64_t sum = 0;
	for (auto v : h)
	{
		cout << "-> " << v << endl;
		sum += v;
	}
	cout << sum << endl;
}
