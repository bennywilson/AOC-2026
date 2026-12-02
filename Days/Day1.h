// AOC-2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <algorithm>
#include <fstream>
#include <map>
#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void DayOne_2()
{
	std::map<int, int> h;

	ifstream file("./Days/day1.txt");
	if (!file.is_open()) {
		cout << "File not found" << endl;
		return;
	}

	int num;
	while (file >> num)
	{
		h[num]++;
	}

	int top_1[2] = { -1, INT_MAX };
	int top_2[2] = { -1, INT_MAX };
	int top_3[2] = { -1, INT_MAX };

	for (const auto& pair : h) {
		if (pair.first == 45)
		{
			static int breakhere = 0;
			breakhere++;
		}

		if (top_1[0] == -1)
		{
			top_1[0] = pair.first;
			top_1[1] = pair.second;
		}
		else if (top_2[0] == -1)
		{
			top_2[0] = pair.first;
			top_2[1] = pair.second;
		}
		else if (top_3[0] == -1)
		{
			top_3[0] = pair.first;
			top_3[1] = pair.second;
		}
		else if (pair.second < top_1[1])
		{
			top_1[0] = pair.first;
			top_1[1] = pair.second;
		}
		else if (pair.second < top_2[1])
		{
			top_2[0] = pair.first;
			top_2[1] = pair.second;
		}
		else if (pair.second < top_3[1])
		{
			top_3[0] = pair.first;
			top_3[1] = pair.second;
		}
	}

	cout << "Top 1 = " << top_1[0] << " " << top_1[1] << endl;
	cout << "Top 2 = " << top_2[0] << " " << top_2[1] << endl;
	cout << "Top 3 = " << top_3[0] << " " << top_3[1] << endl;
	cout << "Combined = " << top_1[0] * top_2[0] * top_3[0] << endl;
	cout << "==================================" << endl << endl;
}


void DayOne_1()
{
	std::unordered_map<int, int> h;

	ifstream file("./Days/day1.txt");
	if (!file.is_open()) {
		cout << "File not found" << endl;
		return;
	}
	
	int top_1[2] = { -1, 0 };
	int top_2[2] = { -1, 0 };
	int top_3[2] = { -1, 0 };

	int num;
	while (file >> num)
	{
		h[num]++;

		if (num == top_1[0])
		{
			top_1[1] = h[num];
		}
		else if (num == top_2[0])
		{
			top_2[1] = h[num];
		}
		else if (num == top_3[0])
		{
			top_3[1] = h[num];
		}
		else if (top_1[0] == -1 || h[num] > top_1[1])
		{
			top_1[0] = num;
			top_1[1] = h[num];
		}
		else if (top_2[0] == -1 || h[num] > top_2[1])
		{
			top_2[0] = num;
			top_2[1] = h[num];
		}
		else if (top_3[0] == -1 || h[num] > top_3[1])
		{
			top_3[0] = num;
			top_3[1] = h[num];
		}
	}

	cout << "Top 1 = " << top_1[0] << " " << top_1[1] << endl;
	cout << "Top 2 = " << top_2[0] << " " << top_2[1] << endl;
	cout << "Top 3 = " << top_3[0] << " " << top_3[1] << endl;
	cout << "Combined = " << top_1[0] * top_2[0] * top_3[0] << endl;
	cout << "==================================" << endl << endl;
}
