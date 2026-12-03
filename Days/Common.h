// AOC-2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <algorithm>
#include <fstream>
#include <map>
#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>

using namespace std;

//#define AOC_DEBUG

#ifdef AOC_DEBUG
	#define AOC_LOG(x) { std::cout << x << '\n'; }
#else
	#define AOC_LOG(x) {}
#endif