// AOC-2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#pragma once

#include <algorithm>
#include <fstream>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <array>

using namespace std;

//#define AOC_DEBUG

#ifdef AOC_DEBUG
	#define AOC_LOG(x) { std::cout << x << '\n'; }
#else
	#define AOC_LOG(x) {}
#endif

constexpr double PI = 3.141592653589793238462643383;
constexpr double TWO_PI = PI * 2.0;