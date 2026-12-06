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
 *	Output = 1252
 */
void day_6_1()
{
	cout << "Day 6 Part 1" << endl;

	string input_buf;
	load_inputs_flat("day6", 0, input_buf);

    map<int, vector<int>> grid_map;
    string line;
    istringstream input_stream(input_buf);

    // Build map
    while (getline(input_stream, line))
    {
        istringstream ls(line);

        // Get key and dash
        int key;
        char dash;
        ls >> key >> dash;

        auto& grid_entry = grid_map[key];
        
        AOC_LOG("Key = " << key << "=====================");

        // Get values
        string neighbor_str;
        while (getline(ls, neighbor_str, ','))
        {
            int neighbor_idx = stoi(neighbor_str);
            auto& neighbor_entry = grid_map[neighbor_idx];
            if (std::find(grid_entry.begin(), grid_entry.end(), neighbor_idx) == grid_entry.end()) {
                AOC_LOG("   [" << key << "] gets " << neighbor_idx);
                grid_entry.push_back(neighbor_idx);
            }

            if (std::find(neighbor_entry.begin(), neighbor_entry.end(), key) == neighbor_entry.end()) {
                AOC_LOG("   Neighbor [" << neighbor_idx << "] gets " << key);
                neighbor_entry.push_back(key);
            }
        }
    }

    // DFS
    int furthest_distance = 0;
    int furthest_idx = -1;

    for (auto& node : grid_map)
    {
        // Skip edges
        if (node.second.size() < 4)
        {
            continue;
        }

        // BFS
        struct DFSNode
        {
            int node;
            int depth;
        };

        vector<int> order;
        unordered_set<int> visited;
        queue<DFSNode > q;
        q.push({node.first, 0});

        int distance = 0;
        while (!q.empty()) {
            DFSNode dfs_node = q.front();
            q.pop();

            // Already visited
            if (!visited.insert(dfs_node.node).second)
            {
                continue;
            }

            // Edge found
            if (grid_map[dfs_node.node].size() < 4)
            {
                distance = dfs_node.depth;
                break;
            }

            // Add neighbors if not already visited
            for (int n : grid_map[dfs_node.node])
            {
                if (!visited.contains(n))
                {
                    q.push({n, dfs_node.depth + 1});
                }
            }
        }

        if (distance > furthest_distance)
        {
            furthest_distance = distance;
            furthest_idx = node.first;
        }
    }

#ifdef AOC_DEBUG
    for (auto& node : grid_map)
    {
        string debug_vals;
        for (int i = 0; i < node.second.size(); i++)
        {
            int val = node.second[i];
            debug_vals += to_string(val);

            if (i < node.second.size() - 1)
            {
                debug_vals += ", ";
            }
        }
        cout << "key = " << node.first << " - vals = " << debug_vals << endl;
    }
#endif

    cout << "Center = " << furthest_idx << endl;
}
