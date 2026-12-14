#include "Common.h"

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
	load_inputs_flat("day12", 0, input_buf);
	string line;

	istringstream input_stream(input_buf);

	while (getline(input_stream, line))
	{
		assert(line.find("Room ") != string::npos);
		const string room_key(line.substr(6, 1));

		cout << "Room is " << room_key << endl;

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

		WorkshopRoom room;
		room.key = room_key;
		room.tiles = move(tiles);
		room.mundane_tiles = move(mundane_tiles);
		workshop_map.rooms[room_key] = room;

		room.print_room();
	}
}
