#include "Common.h"


void day_8_2()
{
	cout << "Day 8 Part 2" << endl;

	string input_buf;
	load_inputs_flat("day8", 0, input_buf);
}


/**
 *  Output =
 */
void day_8_1()
{
    cout << "Day 8 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day8", 0, input_buf);

    string line;
    std::vector<string> lines;
    istringstream input_stream(input_buf);

    string seed;
    int password_start;
    int password_length;

    while (getline(input_stream, line))
    {
        line = line.substr(line.find(":") + 2);
        lines.push_back(line);
    }

    assert(lines.size() == 3);
    seed = lines[0];
    password_start = std::stoi(lines[1]);
    password_length = std::stoi(lines[2]);

    cout << "Seed: " << seed << endl;
    cout << "Password start: " << password_start << endl;
    cout << "Password length: " << password_length << endl;

    int n = 1;
    while (seed.length() < password_start + password_length)
    {
        string prefix = seed.substr(n-1, n);
        std::reverse(prefix.begin(), prefix.end());
        seed.append(prefix);

        AOC_LOG("Step " << n);
        AOC_LOG(seed);
        n++;
    }

    string password = seed.substr(password_start - 1, password_length);
    cout << "Password = " << password;
}
