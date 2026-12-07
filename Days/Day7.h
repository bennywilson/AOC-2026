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
	Command()
	{

	}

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
			dependencies[0] = command_string.substr(from_offset);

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
				dependencies[0] = between_expr.substr(0, pos);
				dependencies[1] = between_expr.substr(pos + delimiter.length());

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
		position[0] = operands[0];
		position[1] = operands[1];
	}

	void DebugLog()
	{
		cout << name << " is ";
		switch (command_type)
		{
			case CommandType::At: cout << "at " << position[0] << ", " << position[1]; break;
			case CommandType::From: cout << position[0] << ", " << position[1] << " from " << dependencies[0]; break;
			case CommandType::Between: cout << "between " << dependencies[0] << " and " << dependencies[1]; break;

		}

		cout << endl;
	}

	string name;
	CommandType command_type;
	int position[2];
	string dependencies[2];
};

/**
 * 
 */
pair<int64_t, int64_t> scan_graph_2(map<string, Command>& graph, string& command_name)
{
	Command& command = graph[command_name];

	if (command.command_type == CommandType::At)
	{
		return pair(command.position[0], command.position[1]);
	}
	else if (command.command_type == CommandType::From)
	{
		auto location = scan_graph_2(graph, command.dependencies[0]);
		return pair(command.position[0] + location.first, command.position[1] + location.second);
	}
	else if (command.command_type == CommandType::Between)
	{
		auto dependency_1_pos = scan_graph_2(graph, command.dependencies[0]);
		auto dependency_2_pos = scan_graph_2(graph, command.dependencies[1]);
		int64_t x = (dependency_1_pos.first + dependency_2_pos.first) / 2;
		int64_t y = (dependency_1_pos.second + dependency_2_pos.second) / 2;
		return pair(x, y);
	}

	return pair(-99999999999, -99999999999);
}


void day_7_2()
{
	cout << "Day 7 Part 2" << endl;

	string input_buf;
	load_inputs_flat("day7", 0, input_buf);

	string line;
	istringstream input_stream(input_buf);

	// Build commandsr
	vector<pair<string, Command>> command_map;
	while (getline(input_stream, line))
	{
		Command new_command(line);
		pair<string, Command> p = { new_command.name, new_command };
		command_map.push_back(p);
	}

	while (1)
	{
		for (auto& c : command_map)
		{
			auto [x, y] = scan_graph_2(command_map, c.second.name);
			if (x > -99999999999 && y > -99999999999)
			{
				//cout << "Setting " << c.second.name);
				c.second.command_type = CommandType::At;
				c.second.position[0] = (int)x;
				c.second.position[1] = (int)y;
			}
		}


		string x_name = "X";
		if (command_map[x_name].command_type == CommandType::At)
		{
			cout << "X at " << command_map[x_name].position[0] << "," << command_map[x_name].position[1] << endl;
			static int breakhere = 0;
			breakhere++;
		}
	}

}

/**
 *	Output = 11864,12266
 */
pair<int, int> scan_graph(map<string, Command>& graph, string& command_name)
{
	Command& command = graph[command_name];

	if (command.command_type == CommandType::At)
	{
		return pair(command.position[0], command.position[1]);
	}
	else if (command.command_type == CommandType::From)
	{
		auto location = scan_graph(graph, command.dependencies[0]);
		return pair(command.position[0] + location.first, command.position[1] + location.second);
	}
	else if (command.command_type == CommandType::Between)
	{
		auto dependency_1_pos = scan_graph(graph, command.dependencies[0]);
		auto dependency_2_pos = scan_graph(graph, command.dependencies[1]);
		int x = (dependency_1_pos.first + dependency_2_pos.first) / 2;
		int y = (dependency_1_pos.second + dependency_2_pos.second) / 2;
		return pair(x, y);
	}

	assert(false);
	return pair(-1, -1);
}

pair<int, int> scan_graph(map<string, Command>& graph, string& command_name)
{
	Command& command = graph[command_name];

	if (command.command_type == CommandType::At)
	{
		return pair(command.position[0], command.position[1]);
	}
	else if (command.command_type == CommandType::From)
	{
		auto location = scan_graph(graph, command.dependencies[0]);
		return pair(command.position[0] + location.first, command.position[1] + location.second);
	}
	else if (command.command_type == CommandType::Between)
	{
		auto dependency_1_pos = scan_graph(graph, command.dependencies[0]);
		auto dependency_2_pos = scan_graph(graph, command.dependencies[1]);
		int x = (dependency_1_pos.first + dependency_2_pos.first) / 2;
		int y = (dependency_1_pos.second + dependency_2_pos.second) / 2;
		return pair(x, y);
	}

	assert(false);
	return pair(-1, -1);
}

void day_7_1()
{
    cout << "Day 7 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day7", 0, input_buf);

    string line;
    istringstream input_stream(input_buf);

	// Build commands
	map<string, Command> command_map;
    while (getline(input_stream, line))
    {
		Command new_command(line);
		command_map[new_command.name] = new_command;
    }

	cout << "\n\nCommand list =================================\n";
	for (auto command : command_map)
	{
		command.second.DebugLog();
	}

	string shovel_name = "SHOVEL";
	auto [shovel_x, shovel_y] = scan_graph(command_map, shovel_name);
	cout << "SHOVEL IS at " << shovel_x << " " << shovel_y << endl;
}
