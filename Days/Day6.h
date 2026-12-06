#include "Common.h"


/**
 *	Output =
 */
void day_6_2()
{
	string input_buf;
	load_inputs_flat("day5", true, input_buf);

	cout << "day_6_2" << endl;
}


/**
 *	Output = 
 */
void day_6_1()
{
	cout << "Day 6 Part 1" << endl;

	string input_buf;
	load_inputs_flat("day6", true, input_buf);

    unordered_map<int, vector<int>> grid_map;
    string line;
    istringstream input_stream(input_buf);

    while (std::getline(input_stream, line))
    {
        istringstream ls(line);

        // Get key and dash
        int key;
        char dash;
        ls >> key >> dash;

        auto& grid_entry = grid_map[key];
        
        // Get values
        string tok;
        while (getline(ls, tok, ','))
        {
            grid_entry.push_back(std::stoi(tok));
        }

#ifdef AOC_DEBUG
        string debug_vals;
        for (int i = 0; i < grid_entry.size(); i++)
        {
            int val = grid_entry[i];
            debug_vals += to_string(val);

            if (i < grid_entry.size() - 1)
            {
                debug_vals += ", ";
            }
        }
        cout << "key = " << key << " - vals = " << debug_vals << endl;
#endif
    }
	//cout << input_buf << endl;
}
