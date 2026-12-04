// AOC-2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <algorithm>
#include <fstream>
#include <map>
#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>
#include "Days/Day1.h"
#include "Days/Day2.h"
#include "Days/Day3.h"

using namespace std;

//#define AOC_DEBUG

int main()
{
	day_1_1();
	day_1_2();

	day_2_1();
	day_2_2();

	day_3_1();
	day_3_2();

	static char a = getchar();

	return 0;
}
