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
			GetLocation(command_string);
		}
		else if (from_offset != string::npos)
		{
			command_type = CommandType::From;
			GetDeltas(command_string);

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

	void GetLocation(string& command_string)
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

	void GetDeltas(string& command_string)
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
		delta[0] = operands[0];
		delta[1] = operands[1];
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
	int position[2] = { INT_MAX, INT_MAX };
	int delta[2] = { INT_MAX, INT_MAX };
	string dependencies[2];
};

/**
 * 
 */
pair<int, int> scan_graph_2(map<string, vector<Command>>& graph, const string& command_name)
{
	pair<int, int> ret(INT_MAX, INT_MAX);
	if (!graph.contains(command_name))
	{
		return ret;
	}

	auto& commands = graph[command_name];

	for (auto& command : commands)
	{
		if (command.command_type == CommandType::At)
		{
			ret = pair(command.position[0], command.position[1]);
			break;
		}
		else if (command.command_type == CommandType::From)
		{
			ret = scan_graph_2(graph, command.dependencies[0]);
			if (abs(ret.first) < INT_MAX && abs(ret.second) < INT_MAX)
			{
				break;
			}
		}
		else if (command.command_type == CommandType::Between)
		{
			auto dependency_1_pos = scan_graph_2(graph, command.dependencies[0]);
			auto dependency_2_pos = scan_graph_2(graph, command.dependencies[1]);
			if (abs(dependency_1_pos.first) < INT_MAX && abs(dependency_1_pos.second) < INT_MAX &&
				abs(dependency_2_pos.first) < INT_MAX && abs(dependency_2_pos.second) < INT_MAX)
			{
				int x = (dependency_1_pos.first + dependency_2_pos.first) / 2;
				int y = (dependency_1_pos.second + dependency_2_pos.second) / 2;
				ret = pair(x, y);
				break;
			}
		}
	}

	if (abs(ret.first) < INT_MAX && abs(ret.second) < INT_MAX)
	{
		if (commands.back().command_type != CommandType::At)
		{
			Command new_command;
			new_command.command_type = CommandType::At;
			new_command.position[0] = ret.first;
			new_command.position[1] = ret.second;
		}
//		commands.resize(1);
	}
	return ret;
}


bool is_valid(pair<int, int> p)
{
	return abs(p.first) < INT_MAX && abs(p.second)< INT_MAX;
}

void day_7_2()
{
	cout << "Day 7 Part 2" << endl;

	string input_buf;
	load_inputs_flat("day7", 0, input_buf);

	string line;
	istringstream input_stream(input_buf);

	// Build commands
	map<string, vector<Command>> command_map;
	while (getline(input_stream, line))
	{
		Command new_command(line);
		command_map[new_command.name].push_back(new_command);
	}

	while (1)
	{
		for (auto& c : command_map)
		{
			scan_graph_2(command_map, c.first);

			for (auto& cl : c.second)
			{				
				if (cl.command_type == CommandType::Between)
				{
					pair<int, int> a = scan_graph_2(command_map, cl.dependencies[0]);
					pair<int, int> b = scan_graph_2(command_map, cl.name);
					pair<int, int> c = scan_graph_2(command_map, cl.dependencies[1]);

					if (!is_valid(a) && is_valid(b) && is_valid(c))
					{
						Command new_command;
						new_command.command_type = CommandType::At;
						new_command.position[0] = 2 * b.first - c.first;
						new_command.position[1] = 2 * b.second - c.second;

						command_map[cl.dependencies[0]].push_back(new_command);
					}
					else if (is_valid(a) && is_valid(b) && !is_valid(c))
					{
						Command new_command;
						new_command.command_type = CommandType::At;
						new_command.position[0] = 2 * b.first - a.first;
						new_command.position[1] = 2 * b.second - a.second;

						command_map[cl.dependencies[1]].push_back(new_command);

					}
				}
				else if (cl.command_type == CommandType::From)
				{
					pair<int, int> a = scan_graph_2(command_map, cl.dependencies[0]);
					pair<int, int> b = scan_graph_2(command_map, cl.name);
					if (!is_valid(a) && is_valid(b))
					{
						Command new_command;
						new_command.command_type = CommandType::At;
						new_command.position[0] = b.first - cl.delta[0];
						new_command.position[1] = b.second - cl.delta[1];
						command_map[cl.dependencies[0]].push_back(new_command);

					}
				}
			}
		}

		string shovel_name = "X";
		auto [shovel_x, shovel_y] = scan_graph_2(command_map, shovel_name);
		if (abs(shovel_x) < INT_MAX)
		{
			static int breakhere = 0;
			breakhere++;
		}
	}
	string shovel_name = "X";
	auto [shovel_x, shovel_y] = scan_graph_2(command_map, shovel_name);
	cout << "X IS at " << shovel_x << " " << shovel_y << endl;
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
		return pair(command.delta[0] + location.first, command.delta[1] + location.second);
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
