#include "Common.h"

static const bool debug_map = true;

struct RoomRoute
{
	Vec2 start_pos;
	Vec2 end_pos;
	int64_t distance;
};

struct WorkshopRoom
{
	string key;
	vector<string> tiles;
	vector<string> mundane_tiles;

	vector<RoomRoute> routes;

	int64_t room_length() const { return tiles[0].length(); }

	char get_tile(const Vec2& v) const
	{
		return get_tile(v.x, v.y);
	}

	char get_tile(const int64_t x, const int64_t y)  const
	{
		return tiles[y][x];
	}

	char get_mundane(const Vec2& v) const
	{
		return get_mundane(v.x, v.y);
	}

	char get_mundane(const int64_t x, const int64_t y) const
	{
		return mundane_tiles[y][x];
	}

	bool valid_pos(const Vec2& pos)
	{
		return valid_pos(pos.x, pos.y);
	}

	bool valid_pos(const int64_t x, const int64_t y) const
	{
		return x >= 0 && x < (int64_t)mundane_tiles.size() && y >= 0 && y < (int64_t)mundane_tiles.size();
	}

	void calculate_paths()
	{
		const int64_t room_len = room_length();
		const int64_t half_len = room_len / 2;
		const Vec2 door_pos[4] = { Vec2(0, half_len), Vec2(half_len, 0), Vec2(room_len - 1, half_len), Vec2(half_len, room_len - 1) };
		const Vec2 search_dirs[4] = { Vec2(1, 0), Vec2(-1, 0), Vec2(0, 1), Vec2(0, -1) };

		assert(get_mundane(door_pos[0]) == '.' && get_mundane(door_pos[1]) == '.' && get_mundane(door_pos[2]) == '.' && get_mundane(door_pos[3]) == '.');
		routes.clear();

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
						RoomRoute r;
						r.start_pos = door_pos[start_idx];
						r.end_pos = door_pos[i];
						r.distance = d;
						routes.push_back(r);

					//	cout << "Found route from " << r.start_pos.x << ", " << r.start_pos.y << " to " <<
						//	r.end_pos.x << ", " << r.end_pos.y << ": dist = " << d << endl;
					}
				}
				for (int i = 0; i < 4; i++)
				{
					const Vec2 next_pos = p + search_dirs[i];
					if (!v.contains(next_pos) && valid_pos(next_pos) && get_mundane(next_pos) != '#')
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

constexpr int64_t Num_Recursions = 10;
class WorkshopMap
{
public:
	// Vector ordered by recursion level
	unordered_map<string, WorkshopRoom> rooms[Num_Recursions];
};

static void day_12_2()
{
	cout << "Day 12 - 2" << endl;
}

void search_map_bfs_helper(const Vec2& start, const set<Vec2>& endpoints, WorkshopMap& workshop, const vector<vector<vector<RoomRoute>>>& search_map, vector<Vec2>& end_points)
{
	const int64_t base_room_len = workshop.rooms[0]["T"].room_length();
	const int64_t cur_room_len = base_room_len * base_room_len;
	queue<pair<Vec2, int64_t>> q;
	q.push({ start, 0 });
	set<Vec2> v;


	cout << "BFS Search starting from [" << start.x << ", " << start.y << "]. ========================== \n";
	int num_reached = 0;
	while (!q.empty())
	{
		const pair<Vec2, int64_t> tile = q.front();
		const Vec2 p = tile.first;
		const int64_t d = tile.second;
		q.pop();

		if (p != start && p.x < 0 || p.x >= cur_room_len || p.y < 0 || p.y >= cur_room_len)
		{
			end_points.push_back(p);
			num_reached++;
			continue;
		}

		Vec2 previous_level_pos = p / base_room_len;
		const auto& routes = search_map[previous_level_pos.x][previous_level_pos.y];
		for (auto &e : routes)
		{
			Vec2 new_pos;
			if (p == e.start_pos)
			{
				new_pos = e.end_pos;
			}
			else if (p == e.end_pos)
			{
				new_pos = e.start_pos;
			}
			else
			{
				continue;
			}
			const int64_t x_mod = new_pos.x % base_room_len;
			const int64_t y_mod = new_pos.y % base_room_len;
			if (x_mod == 0)
			{
				new_pos.x--;
			}
			else if (x_mod == base_room_len - 1)
			{
				new_pos.x++;
			}
			else if (y_mod == 0)
			{
				new_pos.y--;
			}
			else if (y_mod == base_room_len - 1)
			{
				new_pos.y++;
			}
			//for (int i = 0; i < tile.second; i++) cout << " ";
			cout << "Was at [" << p.x << ", " << p.y << "], pushing [ " << new_pos.x << ", " << new_pos.y << "]\n";

			if (!v.contains(new_pos))
			{
				v.insert(new_pos);
				q.push({new_pos, tile.second + abs(e.start_pos.x - e.end_pos.x) + abs(e.start_pos.y - e.end_pos.y)});
			}
		//	cout << "Route [" << p.x << ", " << p.y << "] can reach [" << e.start_pos.x << ", " << e.start_pos.y << "] or [" << e.end_pos.x << ", " << e.end_pos.y << "]\n";

		}
	}

	cout << "Reached, " << num_reached << endl;
}

void search_map_bfs(WorkshopMap& workshop, const vector<vector<vector<RoomRoute>>>& search_map, vector<vector<vector<RoomRoute>>>& out_map)
{
	const int64_t base_room_len = workshop.rooms[0].size();

	set<Vec2> route_endpoints;


	for (int64_t i = 0; i < base_room_len; i++)
	{
		const int64_t perimeter[2] = {0, base_room_len - 1};

		for (int j = 0; j < 2; j++)
		{
			const auto& route_1 = search_map[perimeter[j]][i];
			for (const auto& r : route_1)
			{
				Vec2 route_start(-1, -1);
				if (r.end_pos.x == perimeter[j])
				{
					route_start = r.end_pos;
				}
				if (r.start_pos.x == perimeter[j])
				{
					route_start = r.start_pos;
				}

				if (route_start.x >= 0)
				{
					route_endpoints.insert(route_start);
					cout << "Route starting at " << route_start.x << ", " << route_start.y << endl;
				}
			}

			const auto& route_2 = search_map[i][perimeter[j]];
			for (const auto& r : route_2)
			{
				Vec2 route_start(-1, -1);
				if (r.end_pos.y == perimeter[j])
				{
					route_start = r.end_pos;
				}
				if (r.start_pos.y == perimeter[j])
				{
					route_start = r.start_pos;
				}

				if (route_start.x >= 0)
				{
					route_endpoints.insert(route_start);
					cout << "Route starting at " << route_start.x << ", " << route_start.y << endl;
				}
			}
		}
	}

	for (auto& y : out_map)
	{
		for (auto& x : y)
		{
			x.clear();
		}
	}

	for (const auto& start : route_endpoints)
	{
		static vector<Vec2> end_points;
		end_points.clear();
		search_map_bfs_helper(start, route_endpoints, workshop, search_map, end_points);

		for (const auto& e : end_points)
		{
			RoomRoute r;
			r.start_pos = start;
			r.end_pos = e;
			r.distance = 0;
			out_map[start.x / base_room_len][start.y / base_room_len].push_back(r);
		}
	}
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

		WorkshopRoom& room = workshop_map.rooms[0][room_key];
		room.key = room_key;
		room.tiles = move(tiles);
		room.mundane_tiles = move(mundane_tiles);
		room.calculate_paths();

		//room.print_room();
	}

	cout << "Calculating paths....\n";
	for (auto& r : workshop_map.rooms[0])
	{
	//	r.second.print_room();
		r.second.calculate_paths();
	}

	cout << "Set up search room 1......................\n";
	const int64_t base_room_len = workshop_map.rooms[0]["T"].room_length();
	vector<vector<vector<RoomRoute>>> search_map_1;
	vector<vector<vector<RoomRoute>>> search_map_2;

	search_map_1.resize(base_room_len);
	for (int i = 0; i < base_room_len; i++)
	{
		search_map_1[i].resize(base_room_len);
	}

	search_map_2.resize(base_room_len);
	for (int i = 0; i < base_room_len; i++)
	{
		search_map_2[i].resize(base_room_len);
	}

	const WorkshopRoom& starting_room = workshop_map.rooms[0]["T"];
	for (int64_t y = 0; y < base_room_len; y++)
	{
		for (int64_t x = 0; x < base_room_len; x++)
		{
			const string room_key(1, starting_room.get_tile(x, y));
			const WorkshopRoom& cur_room = workshop_map.rooms[0][room_key];
			cout << room_key << " ";

			const Vec2 start_corner = Vec2(base_room_len * x, base_room_len * y);
			vector<RoomRoute> routes;
			for (const auto& route : cur_room.routes)
			{
				RoomRoute& new_route = routes.emplace_back();
				new_route.start_pos = route.start_pos + start_corner;
				new_route.end_pos += route.end_pos + start_corner;
			}

			search_map_1[x][y] = move(routes);
		}
		cout << endl;
	}

	for (int64_t y = 0; y < base_room_len; y++)
	{
		for (int64_t x = 0; x < base_room_len; x++)
		{
			const string room_key(1, starting_room.get_tile(x, y));
			const WorkshopRoom& cur_room = workshop_map.rooms[0][room_key];
			cout << room_key << " ";

			const Vec2 start_corner = Vec2(base_room_len * x, base_room_len * y);
			vector<RoomRoute> routes;
			for (const auto& route : cur_room.routes)
			{
				RoomRoute& new_route = routes.emplace_back();
				new_route.start_pos = route.start_pos + start_corner;
				new_route.end_pos += route.end_pos + start_corner;
			}

			search_map_1[x][y] = move(routes);
		}
		cout << endl;
	}

#if 1
	{
		// These tiles should contin the following routes from the solution route in the example's initial recursive deployment.
		auto& a = search_map_1[0][2];		// (0,12) -> (4,12)
		auto& b = search_map_1[1][2];		// (5,12) -> (9,12)
		auto& c = search_map_1[2][2];		// (10,12) -> (12,14)
		auto& d = search_map_1[2][3];		// (12,15) -> (14,17)
		auto& e = search_map_1[3][3];		// (15,17) -> (17, 15)
		auto& f = search_map_1[3][2];		// (17,14) -> (19, 12)
		auto& g = search_map_1[4][2];		// (20,12) -> (24,12)
	}
#endif

	// Path finding
	// for each path with an endpoint on the perimeter
	//	Find path to all other end points on the perimeter.
	// 
	//	These are the routes for the next recursion.
	{
		search_map_bfs(workshop_map, search_map_1, search_map_2);
	}



#if 0
	cout << "Ouputting L1 mundane....\n";
	vector<vector<char>> c;
	int64_t base_room_len_sqr = base_room_len * base_room_len;
	c.resize(base_room_len_sqr);
	for (int i = 0; i < base_room_len_sqr; i++)
	{
		c[i].resize(base_room_len_sqr);
	}


	for (int64_t y = 0; y < base_room_len; y++)
	{
		for (int64_t x = 0; x < base_room_len; x++)
		{
			const string room_key(1, starting_room.get_tile(x, y));
			const WorkshopRoom& cur_room = workshop_map.rooms[0][room_key];

			int64_t s_x = x * base_room_len;
			int64_t s_y = y * base_room_len;

			const Vec2 start_corner = Vec2(base_room_len * x, base_room_len * y);

			static char marker = 'A';

			for (int64_t yy = s_y; yy < s_y + base_room_len; yy++)
			{
				for (int64_t xx = s_x; xx < s_x + base_room_len; xx++)
				{
					c[xx][yy] = cur_room.get_mundane(xx - s_x, yy - s_y);
					const Vec2 cur_pos(xx - start_corner.x , yy - start_corner.y);

					int i = 0;
					for (auto& r : cur_room.routes)
					{
						if (cur_pos == r.start_pos || cur_pos == r.end_pos)
						{
						//	c[xx][yy] = marker + i;
						}
						i++;
					}
				}
			}

			marker += 4;
			if (marker > 'A' + 20)
			{
				marker = 'A';
			}
		}
	}
	for (int64_t y = 0; y < base_room_len_sqr; y++)
	{
		for (int64_t x = 0; x < base_room_len_sqr; x++)
		{
			cout << c[x][y];
		}
		cout << endl;
	}

#endif
}

