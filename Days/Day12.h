#include "Common.h"

static const bool debug_map = true;

struct Route
{
	Vec2 start;
	Vec2 end;
	int64_t dist;

	bool operator==(const Route& r) const {
		return std::tie(start.x, start.y, end.x, end.y, dist)
			== std::tie(r.start.x, r.start.y, r.end.x, r.end.y, r.dist);
	}
	bool operator<(const Route& r) const {
		return std::tie(start.x, start.y, end.x, end.y, dist)
			< std::tie(r.start.x, r.start.y, r.end.x, r.end.y, r.dist);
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
						Route r;
						r.start = src_pos;
						r.end = dst_pos;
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

#if 1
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

	char get_room_key(const int64_t level, const Vec2& pos)
	{
		const int64_t l0_dim = l0_room_size();
		static vector<Vec2> level_pos;
		level_pos.resize(level + 1);
		level_pos[0] = Vec2(0, 0);
		for (int64_t i = 0; i <= level; i++)
		{
			level_pos[level - i] = pos / pow_i64(l0_dim, i);
		}

		string cur_key = "T";
		for (int64_t i = 0; i < level + 1; i++)
		{
			cur_key = rooms[0][cur_key].recursive_map[level_pos[i].y % l0_dim][level_pos[i].x % l0_dim];
		}
		return cur_key[0];
	}
};

void build_level(const int64_t level, Workshop& workshop)
{

}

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
	const int64_t debug_level = 3;
	const int64_t l0_dim = pow_i64(workshop.rooms[0]["T"].room_length, debug_level);
	for (int64_t y = 0; y < l0_dim; y++)
	{
		for (int64_t x = 0; x < l0_dim; x++)
		{
			const char key = workshop.get_room_key(debug_level, Vec2(x, y));
			cout << key;
		}
		cout << endl;
	}
	//workshop.get_room_key(2, Vec2(15, 12));
	//workshop.get_room_key(2, Vec2(14, 12));
	//workshop.get_room_key(2, Vec2(15, 12));

	build_level(0, workshop);
}

