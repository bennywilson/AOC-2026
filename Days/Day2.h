#include "Common.h"


//rrbbyy
//664646

std::unordered_map<char, int> roygbv =
{
	{'r', 0},
	{'o', 1},
	{'y', 2},
	{'g', 3},
	{'b', 4},
	{'v', 5},
};

std::unordered_map<char, int> roygbv_rev =
{
	{0, 'r'},
	{1, 'o'},
	{2, 'y'},
	{3, 'g'},
	{4, 'b'},
	{5, 'v'},

};
void DayTwo_2()
{
	ifstream file("./Days/day2.txt");
	assert(file.is_open() && "File not found");

	std::unordered_map<char, int> waypoints_left;

	char waypoint;
	while (file >> waypoint)
	{
		waypoints_left[waypoint]++;
	}

	for (const auto& pair : waypoints_left)
	{
		cout << pair.first << " : " << pair.second << endl;
	}

	int travelled = 0;
	char cur_waypoint = 'r';
	while (waypoints_left.size() > 0)
	{
		if (waypoints_left.find(cur_waypoint) != waypoints_left.end())
		{
			cout << "Found " << cur_waypoint << " with " << waypoints_left[cur_waypoint] << " entries" << ".  Adding " << waypoints_left[cur_waypoint] * 6 << endl;
			travelled += waypoints_left[cur_waypoint] * 6;
			waypoints_left.erase(cur_waypoint);
			continue;
		}
		// Find next best
		int checked = 0;
		int start = roygbv[cur_waypoint];
		while (checked < 6)
		{
			int next = start - 1 - checked;
			if (next < 0)
			{
				next += 6;
			}

			char next_waypoint = roygbv_rev[next];
			if (waypoints_left.find(next_waypoint) != waypoints_left.end())
			{
				int next_idx = roygbv[next_waypoint];
				int cur_idx = roygbv[cur_waypoint];
				int delta = 0;
				// score
				if (next_idx < cur_idx)
				{
					delta = next_idx + 6 - cur_idx;
				}
				else
				{
					delta = next_idx - cur_idx;
				}
				cout << "From " << cur_waypoint << " to " << next_waypoint << " is " << delta << ".  Total = " << travelled << endl;
				travelled += delta;
				cur_waypoint = next_waypoint;
				waypoints_left[next_waypoint]--;
				break;
			}


			checked++;
		}
		if (checked == 6)
		{
			break;
		}
	}

	cout << "Travelled = " << travelled << endl;
}


void DayTwo_1()
{
	ifstream file("./Days/day2.txt");
	assert(file.is_open() && "File not found");

	char next_waypoint = 0;
	char cur_waypoint = 'r';

	int travelled = 0;
	while (file >> next_waypoint)
	{
		int delta = 0;
		if (cur_waypoint == next_waypoint)
		{
			delta = 6;
		}
		else
		{
			int next_idx = roygbv[next_waypoint];
			int cur_idx = roygbv[cur_waypoint];
			if (next_idx < cur_idx)
			{
				delta = next_idx + 6 - cur_idx;
			}
			else
			{
				delta = next_idx - cur_idx;
			}
		}
		
		travelled += delta;

		// cout << "From " << cur_waypoint << " to " << next_waypoint << " is " << delta << ".  Total = " << travelled << endl;
		cur_waypoint = next_waypoint;
	}

	cout << "Travelled distance = " << travelled << endl;
	cout << "==================================" << endl << endl;
}
