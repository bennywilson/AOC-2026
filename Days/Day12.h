#include "Common.h"
#include <chrono>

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
		// Sort routes to eliminate duplicates in sets.  Ex: (0, 12) -> (24, 12) == (24, 12) -> (0, 12)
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

				if (p.x == 1 && p.y == 3)
				{
					static int breakhere = 0;
					breakhere++;
				}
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
						v.insert(next);
						q.push({ next, d + 1 });
					}
				}
			}
		}

		//print_room(false, true);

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
	unordered_map<string, Room> rooms[Num_Recursions + 1];

	int64_t l0_room_size()
	{
		return rooms[0]["T"].room_length;
	}

	string get_room_at_level(const string& l0_key, const int64_t level, const Vec2& pos)
	{
		const int64_t l0_dim = l0_room_size();
		static vector<Vec2> level_pos;
		level_pos.resize(level + 1);
		level_pos[0] = Vec2(0, 0);
		for (int64_t i = 0; i <= level; i++)
		{
			level_pos[level - i] = pos / pow_i64(l0_dim, i);
		}

		string cur_key = l0_key;
		for (int64_t i = 1; i < level + 1; i++)
		{
			v2 next_pos(level_pos[i].x % l0_dim, level_pos[i].y % l0_dim);

			cur_key = rooms[0][cur_key].recursive_map[next_pos.y][next_pos.x];
		}
		return string(1, cur_key[0]);
	}

	bool debug_on = 0;
	void search_map(const Vec2& small_start_pos, const string base_key, const i64 small_level, set<Route>& routes, const i64 big_level)
	{

#define SEARCH_LOG(x) { if (debug_on) cout << tab << x << endl; }

		static string tab;
		tab.clear();
		const string small_key = get_room_at_level(base_key, big_level, small_start_pos);

		SEARCH_LOG("*** Seach map.  Small Key == " << small_key << ".  Small start pos = " << small_start_pos << "****");
		if (rooms[0][small_key].routes.size() == 0)
		{
			SEARCH_LOG("XXX - No routes ");
			return;
		}

	//	const i64 big_level = small_level + 1;
		const i64 small_dim = rooms[small_level]["T"].room_length;
		const i64 base_dim = rooms[0]["T"].room_length;
		const i64 big_dim = pow_i64(base_dim, big_level); //* base_dim;
		const i64 big_expanded_dim = big_dim * base_dim;

		const auto& small_room = rooms[0][small_key];

		static set<v2> starts;
		starts.clear();
		const v2 cornerish = small_start_pos * base_dim;
		for (auto& r : small_room.routes)
		{
			const v2 route_start = cornerish + r.start;
			const v2 route_end = cornerish + r.end;

			if (route_start.x == 0 || route_start.x == big_expanded_dim - 1 || route_start.y == 0 || route_start.y == big_expanded_dim - 1)
			{
				starts.insert(route_start);
			}
			else if (route_end.x == 0 || route_end.x == big_expanded_dim - 1 || route_end.y == 0 || route_end.y == big_expanded_dim - 1)
			{
				starts.insert(route_end);
			}
		}

		for (const auto& s : starts)
		{
			SEARCH_LOG("[] Pushing " << s);
		}

		for (const auto start : starts)
		{
			int num_reached = 0;
			static set<Vec2> v;
			static deque<pair<Vec2, int64_t>> q;
			v.clear();
			q.push_back({start, 0});
			v.insert(start);

			while (!q.empty())
			{
				auto [p, d] = q.front();
				q.pop_front();


				SEARCH_LOG("Now at " << p << ". Small room = ***[" << get_room_at_level(base_key, small_level, p/base_dim) << "]***");


				//tab += "   ";

				if (p.x >= big_dim)
				{
//					assert(p.x >= -1 && p.x <= big_dim && p.y >= -1 && p.y <= big_dim);
					if (p.x < 0)
					{
						p.x = 0;
					}
					if (p.x >= big_dim)
					{
						p.x = big_dim - 1;
					}
					if (p.y < 0)
					{
						p.y = 0;
					}
					else if (p.y >= big_dim)
					{
						p.y = big_dim -1;
					}
					Route r(start, p);
					r.dist = d - 1;
					routes.insert(r);
					num_reached++;

					SEARCH_LOG("+++++++++++++ Route found from " << start << " to " << p << " dist = " << r.dist);
					continue;
				}
			
				// T 0 5
				const string key = get_room_at_level(base_key, big_level, p / base_dim);
				if (rooms[0][key].routes.size() == 0)
				{
					SEARCH_LOG("No routes");
					continue;
				}
				for (const auto& r : rooms[0][key].routes)
				{
					const v2 big_start_corner = p - p % base_dim;
					const v2 small_route_start = r.start + big_start_corner;
					const v2 small_route_end = r.end + big_start_corner;

					SEARCH_LOG("Route from " << small_route_start << " to " << small_route_end);

					if (p != small_route_start && p != small_route_end)
					{
						continue;
					}

					v2 final_pos = (p == small_route_start)?(small_route_end):(small_route_start);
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
						q.push_back({final_pos, d + r.dist + 1});
					}
				}
			}
		}
	}

	void build_level_paths()
	{
		using Clock = std::chrono::steady_clock;
		const auto total_start = Clock::now();

		// Create room maps for the next level
		for (int i = 0; i < Num_Recursions; i++)
		{
			const auto level_start = Clock::now();

			const i64 pre_l = i;
			const i64 cur_l = i + 1;

			const i64 base_dim = rooms[0]["T"].room_length;
			const i64 small_dim = rooms[pre_l]["T"].room_length;
			const i64 big_dim = small_dim * base_dim;


			const chrono::duration<double> total_time = Clock::now() - total_start;
			cout << "Recursion " << i << ".  Total time = " << total_time.count() << " s)" << endl;

			// Iterate over previous keys and generate bigger versions
			for (auto& [pre_room_key, pre_room] : rooms[pre_l])
			{
				cout << "	Key = " << pre_room_key << endl;
				//v.clear();

				rooms[cur_l][pre_room_key].room_length = big_dim;

				if (i > 0 && pre_room_key != "T")
				{
				//	debug_on = true;
					static int breakhere = 0;
					breakhere++;
				}
				else
				{
				//debug_on = false;
				}
				static set<Route> routes;
				routes.clear();
				// Walk entry points
				for (const Vec2& small_start_pos : { Vec2(0, small_dim / 2), Vec2(small_dim / 2, 0), Vec2(small_dim - 1, small_dim / 2), Vec2(small_dim / 2, small_dim - 1) })
				{
					search_map(small_start_pos, pre_room_key, pre_l, routes, i + 1);
				}

				// Walk entry points
			/*	for (int64_t y = 0; y < small_dim; y++)
				{
					const Vec2 small_start_pos(small_dim - 1, y);
					search_map(small_start_pos, pre_room_key, pre_l, routes, i + 1);
				}

				for (int64_t x = 0; x < small_dim; x++)
				{
					const Vec2 small_start_pos(x, 0);
					search_map(small_start_pos, pre_room_key, pre_l, routes, i + 1);
				}

				for (int64_t x = 0; x < small_dim; x++)
				{
					const Vec2 small_start_pos(x, small_dim - 1);
					search_map(small_start_pos, pre_room_key, pre_l, routes, i + 1);
				}*/

				if (pre_room_key[0] == 'T')
				{
					cout << "# routes = " << routes.size();
					i64 longest = 0;
					for (auto& r : routes)
					{
						if (r.dist > longest)
						{
							longest = r.dist;
						}
					}

					cout << ".  Longest = " << longest << endl;
				}

				if (routes.size() > 0)
				{
					rooms[i + 1][pre_room_key].routes = move(routes);
				}
			}
		}

		cout << "Done!" << endl;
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

	//cout << workshop.get_room_key("T", 1, Vec2(0, 3)) << endl;

	workshop.build_level_paths();

#if 0
	const int64_t debug_level = 2;
	const int64_t l0_dim = pow_i64(workshop.rooms[0]["T"].room_length, debug_level + 1);
	for (int64_t y = 0; y < l0_dim; y++)
	{
		for (int64_t x = 0; x < l0_dim; x++)
		{
			const string key = workshop.get_room_at_level("t", debug_level, Vec2(x, y));
			cout << key;
		}
		cout << endl;
	}
#endif
}

