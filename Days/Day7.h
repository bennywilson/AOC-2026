#include "Common.h"


enum CommandType
{
    At,
    From,
    Between,
};

class Command
{
    string Name;
    int x, y;
    string Dependency_1;
    string Dependency_2;
};

/**
 * 
 */
void day_7_2()
{
    cout << "Day 7 Part 2" << endl;

  
}

/**
 *	Output = ?
 * 
 * A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
 */
void day_7_1()
{
    cout << "Day 7 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day7", 1, input_buf);

    map<int, vector<int>> grid_map;
    string line;
    istringstream input_stream(input_buf);

    while (getline(input_stream, line))
    {
        cout << "a" << endl;
    }
}
