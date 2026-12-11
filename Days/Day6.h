#include "Common.h"


/**
*  Output =42, 40
*  Input Corners: 22, 1118, 230, 417
*
* Vis where each corner is noted by light_id(da/db index):
*     22(0) ----- 1118(1)
*      |           |
*      |           |
*      |           |
*     230(2) ---- 417(3)
*
* When da=0,db=1, my puzzle inputs start at:
*	light 1 is at (13,4)
*	light 2 is at (31,33)
*	light 3 is at (4,9)
*	light 2026 is at (18,14)
* 
* Instructions say the transform locations are:
*	light 1 is at (47, 30)
*	light 2 is at (29, 59)
*	light 3 is at (56, 35)
* 
* So solve for a,b,c,d,tx,ty for 3 linear equations:
*	(13, 4, 1) * [a   b ] = (47, 30)
*				 [c   d ]
*				 [tx  ty]
* 
*   (31, 33, 1) * [a   b ] = (29, 59)
*				  [c   d ]
*				  [tx  ty]
* 
*	(4, 9, 1) * [a   b ] = (46,35)
*				[c   d ]
*				[tx  ty]
*
* Plug the coefficients into this equation calculator: https://matrixcalc.org/slu.html
*	a = -1, b = 0, c = 0, d = 1, tx = 60, ty = 26
* 
* Now multiply light 2026 (18,14) by the solved matrix:
*	(18, 14, 1) * [-1  0 ] = (42,40)
*				  [0   1 ]
*				  [60  26]
* 
* Final answer: (42, 40)
*/
static void day_6_2()
{
    cout << "Day 6 Part 2" << endl;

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

        //AOC_LOG("Key = " << key << "=====================");

        // Get values
        string neighbor_str;
        while (getline(ls, neighbor_str, ','))
        {
            int neighbor_idx = stoi(neighbor_str);
            auto& neighbor_entry = grid_map[neighbor_idx];
            if (std::find(grid_entry.begin(), grid_entry.end(), neighbor_idx) == grid_entry.end()) {
                //AOC_LOG("   [" << key << "] gets " << neighbor_idx);
                grid_entry.push_back(neighbor_idx);
            }

            if (std::find(neighbor_entry.begin(), neighbor_entry.end(), key) == neighbor_entry.end()) {
                //^AOC_LOG("   Neighbor [" << neighbor_idx << "] gets " << key);
                neighbor_entry.push_back(key);
            }
        }
    }

    // DFS
    int furthest_distance = 0;
    int furthest_idx = -1;

  //  for (auto& node : grid_map)
    
    vector<int> dist_to_edges;
    vector<int> dist_to_corners;
    int num_edges = 0;
    int num_corners = 0;
    

    // BFS
    struct DFSNode
    {
        int node;
        int depth;
    };
    
    /**
    *	Output =42, 40
    *  Corners: 22, 1118, 230, 417
    *
    *          22(0) ----- 1118(1)
    *           |           |
    *           |           |
    *           |           |
    *          230(2) ---- 417(3)
    * 
    * The light with ID 1 goes at coordinates 47,30.
    * 1 is at:
    * [13,4],   [da=0,db=1]
    * [27,4],
    * [4,13],   [da=0, db=2]
    * [36,13]
    * [4,27]    [da=1, db=3]
    * [36,27]
    * [13,36]   [da=2, db=3]
    * [27,36]
    * 
    * da=0,db=1
    * 1 = 13,4
    * 2 = 31,33
    * 3 = 4,9   
    */
    int corners[4] = {22, 1118, 230, 417};
    int corner_to_target_dist[4] = { 0, 0, 0, 0 };
    int da = 0;
    int db = 1;
    for (int c = 0; c < 4; c++)
    {
        vector<int> order;
        int num_visited = 0;
        unordered_set<int> visited;
        queue<DFSNode > q;
        q.push({ corners[c], 0});

        while (!q.empty()) {
            DFSNode dfs_node = q.front();
            q.pop();

            // Already visited
            if (!visited.insert(dfs_node.node).second)
            {
                continue;
            }
            num_visited++;

            // 2026 found
            if (dfs_node.node == 2026 )
            {
                cout << "1 found.  Depth = " << dfs_node.depth << endl;
                corner_to_target_dist[c] = dfs_node.depth;
            }
            // Edge found
           /** if (grid_map[dfs_node.node].size() == 2)
            {
                cout << "Corner found" << dfs_node.node << " depth = " << dfs_node.depth << endl;
                dist_to_corners.push_back(dfs_node.depth);
                num_corners++;
            }
            if (grid_map[dfs_node.node].size() < 4)
            {
                dist_to_edges.push_back(dfs_node.depth);
                num_edges++;
            }*/

            if (num_visited >= grid_map.size())
            {
                break;
            }
            // Add neighbors if not already visited
            for (int n : grid_map[dfs_node.node])
            {
                if (!visited.contains(n))
                {
                    q.push({ n, dfs_node.depth + 1 });
                }
            }
        }
    }

 /*  cout << "Corner dist " << endl;
    std::sort(dist_to_corners.begin(), dist_to_corners.end());
    for (auto a : dist_to_corners)
    {
        cout << a << endl;
    }

    cout << "edge dist " << endl;
    std::sort(dist_to_edges.begin(), dist_to_edges.end());
    for (auto a : dist_to_edges)
    {
        cout << a << endl;
    }
    */
    cout << "\n\n=============================\n";
    cout << "Num nodes = " << grid_map.size() << endl;
    cout << "Num edges = " << num_edges << endl;
    cout << "Num corners = " << num_corners << endl;
    int x = (corner_to_target_dist[da] - corner_to_target_dist[db] + 40) / 2;
    int y = corner_to_target_dist[da] - x;
    cout << "Final x,y = " << x << ", " << y << endl;
}

/**
 *	Output = 1252
 */
static void day_6_1()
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
            if (std::find(grid_entry.begin(), grid_entry.end(), neighbor_idx) == grid_entry.end())
            {
                AOC_LOG("   [" << key << "] gets " << neighbor_idx);
                grid_entry.push_back(neighbor_idx);
            }

            if (std::find(neighbor_entry.begin(), neighbor_entry.end(), key) == neighbor_entry.end())
            {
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
        while (!q.empty())
        {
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
