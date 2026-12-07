#include "Common.h"

enum class CommandType : int8_t
{
    At,
    From,
    Between,
};

bool is_caps(string name)
{
	bool is_caps = all_of(name.begin(), name.end(), [](unsigned char c) {return std::isupper(c); });
	return is_caps;
}

struct Command
{
	Command(string& command_string)
	{
		// Name
		name = command_string.substr(0, command_string.find(' '));
		assert(is_caps(name));

		// Get Command type
		size_t at_offset = command_string.find(" is at ");
		size_t from_offset = command_string.find(" from ");
		size_t between_offset = command_string.find(" between ");

		if (at_offset != string::npos)
		{
			command_type = CommandType::At;
			GetCoordinates(command_string);
		}
		else if (from_offset != string::npos)
		{
			command_type = CommandType::From;
			GetCoordinates(command_string);

			from_offset += 6;
			locations[0] = command_string.substr(from_offset);

			//AOC_LOG("(" << locations[0] << ")");
		}
		else if (between_offset != string::npos)
		{
			command_type = CommandType::Between;

			between_offset += 9;

			string between_expr = command_string.substr(between_offset);
			//cout << "substr = (" << between_expr << ") - ";
			
			std::string delimiter = " and ";

			size_t pos = between_expr.find(delimiter);
			if (pos != std::string::npos) {
				locations[0] = between_expr.substr(0, pos);
				locations[1] = between_expr.substr(pos + delimiter.length());

				//std::cout << "(" << location_0 << ", " << location_1 << ")" << endl;
			}
		}
	}

	void GetCoordinates(string& command_string)
	{
		// Get Operand
		regex num_regex(R"(-?\d+(\.\d+)?)");
		sregex_iterator cur_match(command_string.begin(), command_string.end(), num_regex);
		sregex_iterator last_match;

		vector<int> operands;
		while (cur_match != last_match)
		{
			operands.push_back(std::stoi(cur_match->str()));
			cur_match++;
		}

		assert(operands.size() == 2);
		coordinates[0] = operands[0];
		coordinates[1] = operands[1];
	}

	void DebugLog()
	{
		cout << name << " is ";
		switch (command_type)
		{
			case CommandType::At: cout << "at " << coordinates[0] << ", " << coordinates[1]; break;
			case CommandType::From: cout << coordinates[0] << ", " << coordinates[1] << " from " << locations[0]; break;
			case CommandType::Between: cout << "between " << locations[0] << " and " << locations[1]; break;

		}

		cout << endl;
	}

	string name;
	CommandType command_type;
	int coordinates[2];
	string locations[2];
};

/**
 * 
 */
void day_7_2()
{
    cout << "Day 7 Part 2" << endl;

  
}

void day_7_1()
{
    cout << "Day 7 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day7", 1, input_buf);

    string line;
    istringstream input_stream(input_buf);

	// Build commands
	vector<Command> command_list;
    while (getline(input_stream, line))
    {
		Command new_command(line);

		// todo: Add validation check and reject non-shovel commands

		command_list.push_back(new_command);
    }

	cout << "\n\nCommand list =================================\n";
	for (auto command : command_list)
	{
		command.DebugLog();
	}
}
