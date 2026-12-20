#include "Common.h"

static const bool debug_map = true;

struct Route
{
	Vec2 start;
	Vec2 end;
	int64_t dist = 0;

	bool operator==(const Route& r) const {
		return std::tie(start.x, start.y, end.x, end.y, dist)
			== std::tie(r.start.x, r.start.y, r.end.x, r.end.y, r.dist);
	}
	bool operator<(const Route& r) const {
		return std::tie(start.x, start.y, end.x, end.y, dist)
			< std::tie(r.start.x, r.start.y, r.end.x, r.end.y, r.dist);
	}

	Route()
	{
	}

	Route(const Vec2& s, const Vec2& e)
	{
		if (s < e)
		{
			start = s;
			end = e;
		}
		else
		{
			start = e;
			end = s;
		}
	}
};


struct Room
{
	string name;

	int64_t room_length = 0;

	// Only filled out at level 1
	vector<string> recursive_map;
	vector<string> mundane_map;

	set<Route> routes;

	bool valid_pos(const Vec2& p)
	{
		return p.x >= 0 && p.x < (int64_t)mundane_map.size() && p.y >= 0 && p.y < (int64_t)mundane_map.size();
	}

	void calculate_level0_routes()
	{
		assert(recursive_map.size() && mundane_map.size());
		
		room_length = recursive_map.size();
		const int64_t half_len = room_length / 2;
		const int64_t end_idx = room_length - 1;

		const Vec2 door[4] = { Vec2(0, half_len), Vec2(half_len, 0), Vec2(end_idx, half_len), Vec2(half_len, end_idx) };
		const Vec2 search_dirs[4] = { Vec2(1, 0), Vec2(-1, 0), Vec2(0, 1), Vec2(0, -1) };

		routes.clear();

		for (int64_t src = 0; src < 4; src++)
		{
			const Vec2 src_pos = door[src];
			assert(mundane_map[src_pos.x][src_pos.y] == '.');
			queue<pair<Vec2, int64_t>> q;
			q.push({ src_pos, 0 });
			set<Vec2> v;

			while (!q.empty())
			{
				const pair<Vec2, int64_t> tile = q.front();
				const Vec2 p = tile.first;
				const int64_t d = tile.second;
				q.pop();

				for (int dst = 0; dst < 4; dst++)
				{
					if (src >= dst)
					{
						continue;
					}

					const Vec2 dst_pos = door[dst];
					if (p == dst_pos && dst_pos != src_pos)
					{
						Route r(src_pos, dst_pos);
						r.dist = d;
						routes.insert(r);
					}
				}

				for (int i = 0; i < 4; i++)
				{
					const Vec2 next = p + search_dirs[i];
					if (!v.contains(next) && valid_pos(next) && mundane_map[next.y][next.x] != '#')
					{
						v.insert(p);
						q.push({ next, d + 1 });
					}
				}
			}
		}

#if 0
		cout << "Printing room " << name << " =============\n";
		print_room(false, true);
		cout << "Routes:\n";
		for (const auto& r : routes)
		{
			cout << "	[" << r.start.x << ", " << r.start.y << "] -> [" << r.end.x << ", " << r.end.y << "]\n";
		}
		cout << "\n\n";
#endif
	}


	void print_room(const bool recursive, const bool mundane)
	{
		if (recursive)
		{
			for (const auto r : recursive_map)
			{
				cout << r << endl;
			}
			cout << endl;
		}
		if (mundane)
		{
			for (const auto r : mundane_map)
			{
				cout << r << endl;
			}
			cout << endl;
		}
	}
};

constexpr int64_t Num_Recursions = 10;
struct Workshop
{
	unordered_map<string, Room> rooms[Num_Recursions];

	int64_t l0_room_size()
	{
		return rooms[0]["T"].room_length;
	}

	string get_room_key(const string& key, const int64_t level, const Vec2& pos)
	{
		const int64_t l0_dim = l0_room_size();
		static vector<Vec2> level_pos;
		level_pos.resize(level + 1);
		level_pos[0] = Vec2(0, 0);
		for (int64_t i = 0; i <= level; i++)
		{
			level_pos[level - i] = pos / pow_i64(l0_dim, i);
		}

		string cur_key = key;
		for (int64_t i = 0; i < level + 1; i++)
		{
			cur_key = rooms[0][cur_key].recursive_map[level_pos[i].y % l0_dim][level_pos[i].x % l0_dim];
		}
		return string(1, cur_key[0]);
	}

	void search_map(const Vec2& start_pos, const string start_key, const i64 level, set<Route>& routes)
	{
//#define SEARCH_DUMP
#ifdef SEARCH_DUMP
#define SEARCH_LOG(x) { cout << tab << x << endl; }
#else
#define SEARCH_LOG(x) { }
#endif


		string tab;

		const string room_key = get_room_key(start_key, level, start_pos);
		SEARCH_LOG("*** Seach map.  room_key == " << room_key << ".  Start pos = " << start_pos << "****");
		if (rooms[level][room_key].routes.size() == 0)
		{
			SEARCH_LOG("XXX - No routes ");
			return;
		}



		const i64 small_dim = rooms[level]["T"].room_length;
		const i64 base_dim = rooms[0]["T"].room_length;
		const i64 big_dim = base_dim * small_dim;


		queue<pair<Vec2, int64_t>> q;
		set<Vec2> v;
		const auto& start_room = rooms[level][room_key];

		for (auto& r : start_room.routes)
		{
			const v2 route_start = start_pos * base_dim + r.start;

			if (route_start.x == 0 || route_start.x == big_dim -1 || route_start.y == 0 || route_start.y == big_dim - 1)
			{
				SEARCH_LOG("[] Pushing " << route_start);
				q.push({ route_start, 0 });
				v.insert(route_start);
			}
		}


	//	cout << "BFS Search starting from [" << start.x << ", " << start.y << "]. ========================== \n";
		int num_reached = 0;
		while (!q.empty())
		{
			auto [p, d] = q.front();
			q.pop();

#ifdef SEARCH_DUMP
			tab.clear();
			for (int i = 0; i < d; i++) tab += " ";
#endif
			SEARCH_LOG("Now at " << p);
			tab += "   ";

			if (p.x < 0 || p.x >= big_dim || p.y < 0 || p.y >= big_dim)
			{
				assert(p.x >= -1 && p.x <= big_dim && p.y >= -1 && p.y <= big_dim);
				if (p.x < 0)
				{
					p.x = 0;
				}
				if (p.x == big_dim)
				{
					p.x = big_dim;
				}
				if (p.y < 0)
				{
					p.y = 0;
				}
				else if (p.y == big_dim)
				{
					p.y = big_dim;
				}
				Route r(start_pos, p);
				r.dist = d - 1;
				routes.insert(r);
				num_reached++;
				SEARCH_LOG("Route found *****************************");
				continue;
			}
			
			const string key = get_room_key(room_key, level, p / small_dim);
			if (rooms[level][key].routes.size() == 0)
			{
				SEARCH_LOG("No routes");
				continue;
			}
			for (const auto& r : rooms[level][key].routes)
			{
				const v2 corner = p - p % small_dim;

				const v2 r_start = r.start + corner;
				const v2 r_end = r.end + corner;

				SEARCH_LOG("Route from " << r_start << " to " << r_end);
				v2 final_pos;
				if (r_start == p)
				{
					final_pos = r_end;
				}
				else if (r_end == p)
				{
					final_pos = r_start;
				}
				else
				{
					SEARCH_LOG("");
					continue;
				}

				if (!v.contains(final_pos))
				{
					v.insert(final_pos);
					v2 local_pos = final_pos % base_dim;
					if (local_pos.x == 0)
					{
						final_pos -= v2(1, 0);
					}	
					else if (local_pos.x == base_dim - 1)
					{
						final_pos += v2(1, 0);
					}
					else if (local_pos.y == 0)
					{
						final_pos -= v2(0, 1);
					}
					else if (local_pos.y == base_dim - 1)
					{
						final_pos += v2(0, 1);
					}
					else
					{
						assert(false);
					}
					v.insert(final_pos);
					SEARCH_LOG("-> Going to " << final_pos);
					q.push({final_pos, d + r.dist + 1});
				}
			}
		}
	}

	void build_level_paths()
	{
		// Create room maps for the next level
		const i64 pre_l = 0;
		const i64 cur_l = 1;

		const i64 base_dim = rooms[0]["T"].room_length;
		const i64 small_dim = rooms[pre_l]["T"].room_length;
		const i64 big_dim = small_dim * base_dim;
		rooms[cur_l]["T"].room_length = big_dim;

		// Iterate over previous keys and generate bigger versions
		for (auto& [pre_room_key, pre_room] : rooms[pre_l])
		{
			if (pre_room_key != "T")	// <-- testing only
			{
				continue;
			}

			// Walk entry points
			for (int64_t y = 0; y < small_dim; y++)
			{
				const Vec2 start_pos(0, y);
				set<Route> routes;
				//const string small_key = get_room_key(pre_room_key, pre_l, Vec2(0, y));
				search_map(start_pos, pre_room_key, pre_l, routes);

				if (routes.size() > 0)
				{
					const string start_key = get_room_key(pre_room_key, pre_l, start_pos);
					cout << "Key [" << start_key << "].  # routes found " << routes.size() << ".  Dist =  " << routes.begin()->dist << endl;
				}
				else
				{
					const string start_key = get_room_key(pre_room_key, pre_l, start_pos);
					cout << "Key [" << start_key << "].  No routes found." << endl;
				}
				set<Vec2> v;
			}

			// cout << endl << endl;
			//size_t src_idx = 0;
			

			//const string& cur_key = key.first;
		}
	}

};

static void day_12_2()
{
	cout << "Day 12 - 2" << endl;
}

static void day_12_1()
{
	cout << "Day 12 - 1\n\n";

	Workshop workshop;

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

		Room& room = workshop.rooms[0][room_key];
		room.name = room_key;
		room.recursive_map = move(tiles);
		room.mundane_map = move(mundane_tiles);
		room.calculate_level0_routes();
	}

	//cout << "- " << workshop.get_room_key(2, Vec2(1, 0)) << endl;
	workshop.build_level_paths();
//	const char key = workshop.get_room_key("T", 0, Vec2(0, 0));
//	cout << "Key at 0, 0 == " << key << endl;

#if 0
	const int64_t debug_level = 3;
	const int64_t l0_dim = pow_i64(workshop.rooms[0]["T"].room_length, debug_level);
	for (int64_t y = 0; y < l0_dim; y++)
	{
		for (int64_t x = 0; x < l0_dim; x++)
		{
			const char key = workshop.get_room_key("T", debug_level, Vec2(x, y));
			cout << key;
		}
		cout << endl;
	}
#endif
	//build_level(0, workshop);
}

