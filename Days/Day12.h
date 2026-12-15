#include "Common.h"

static const bool debug_map = true;

struct RoomRoutes
{
	Vec2 start_pos;
	Vec2 end_pos;
	int64_t path_length;
};

struct WorkshopRoom
{
	string key;
	vector<string> tiles;
	vector<string> mundane_tiles;

	vector<RoomRoutes> routes;

	int64_t room_length() const { return tiles[0].length(); }

	char get_mundane(const Vec2& v)
	{
		if (v.x < 0 || v.x >= (int64_t)mundane_tiles.size() || v.y < 0 || v.y >= (int64_t)mundane_tiles.size())
		{
			return '#';
		}

		return mundane_tiles[v.x][v.y];
	}

	void calculate_paths()
	{
		const int64_t room_len = room_length();
		const int64_t half_len = room_len / 2;
		const Vec2 door_pos[4] = { Vec2(0, half_len), Vec2(half_len, 0), Vec2(room_len - 1, half_len), Vec2(half_len, room_len - 1) };
		const Vec2 search_dirs[4] = { Vec2(1, 0), Vec2(-1, 0), Vec2(0, 1), Vec2(0, -1) };

		assert(get_mundane(door_pos[0]) == '.' && get_mundane(door_pos[1]) == '.' && get_mundane(door_pos[2]) == '.' && get_mundane(door_pos[3]) == '.');

		for (int64_t start_idx = 0; start_idx < 4; start_idx++)
		{
			queue<pair<Vec2, int64_t>> q;
			q.push({ door_pos[start_idx], 0 });
			set<Vec2> v;
			
			while (!q.empty())
			{
				const pair<Vec2, int64_t> tile = q.front();
				const Vec2 p = tile.first;
				const int64_t d = tile.second;
				q.pop();
				
				for (int i = 0; i < 4; i++)
				{
					if (start_idx >= i)
					{
						continue;
					}

					if (p == door_pos[i] && door_pos[i] != door_pos[start_idx])
					{
						cout << "Found route from " << door_pos[start_idx].x << ", " << door_pos[start_idx].y << " to " <<
							door_pos[i].x << ", " << door_pos[i].y << ": dist = " << d << endl;
					}
				}
				for (int i = 0; i < 4; i++)
				{
					const Vec2 next_pos = p + search_dirs[i];
					if (!v.contains(next_pos) && get_mundane(next_pos) != '#')
					{
						v.insert(p);
						q.push({next_pos, d + 1}); 
					}
				}
			}
		}
	}

	void print_room()
	{
		cout << "Printing room \"" << key << "\"...........\n";
		assert(tiles.size() == tiles[0].length());

		for (const auto r : tiles)
		{
			cout << r << endl;
		}

		cout << endl;

		for (const auto r : mundane_tiles)
		{
			cout << r << endl;
		}


		cout << "Done printing room\n\n";
	}
};

class WorkshopMap
{
public:
	// Vector ordered by recursion level
	unordered_map<string, WorkshopRoom> rooms;
};

static void day_12_2()
{
	cout << "Day 12 - 2" << endl;
}

static void day_12_1()
{
	cout << "Day 12 - 1\n\n";

	WorkshopMap workshop_map;
	int64_t start_room_width = 0;

	string input_buf;
	load_inputs_flat("day12", debug_map, input_buf);
	string line;

	istringstream input_stream(input_buf);

	bool debug_rooms = false;

	while (getline(input_stream, line))
	{
		assert(line.find("Room ") != string::npos);
		const string room_key(line.substr(6, 1));

		// Empty Line
		getline(input_stream, line);

		// Load Tiles
		vector<string> tiles;
		getline(input_stream, line);
		for (int i = 0; i < line.length(); i++)
		{
			tiles.push_back(line);
			getline(input_stream, line);
		}

		// Load mundane tiles
		vector<string> mundane_tiles;
		getline(input_stream, line);
		for (int i = 0; i < line.length(); i++)
		{
			mundane_tiles.push_back(line);
			getline(input_stream, line);
		}

		// Two empty lines
		getline(input_stream, line);

		WorkshopRoom& room = workshop_map.rooms[room_key];
		room.key = room_key;
		room.tiles = move(tiles);
		room.mundane_tiles = move(mundane_tiles);
		room.calculate_paths();

		//room.print_room();
	}

	cout << "Calculating paths....\n";
	for (auto& r : workshop_map.rooms)
	{
		r.second.print_room();
		r.second.calculate_paths();
	//	break;
	}
}


// Notes
// Grid length is pow(20, 10)		10,240,000,000,000		// Recursion 8
// pow(20, 9)						   512,000,000,000		// Recursion 7
// pow(20, 8)							25,600,000,000		// Recursion 6
// pow(20, 7)							 1,280,000,000		// Recursion 5
// pow(20, 6)								64,000,000		// Recursion 4
// pow(20, 5)								 3,200,000		// Recursion 3
// pow(20, 4)								   160,000		// Recursion 2
// pow(20, 3)									 8,000		// Recursion 1
// pow(20, 2)									   400		// Initial recursive deployment
// pow(20, 1)										20		// Start size
// 
// Manage x,y positions in the massive 10,240,000,000,000x10,240,000,000,000 grid.  (Half size is 5,120,000,000,000)
// To find out the mundane layout of your area, divide x, y by pow(20, 9) where 20 is the board width/height, and 9 is the previous recursion index
