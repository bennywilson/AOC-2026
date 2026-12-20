// AOC-2026.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#pragma once

#include <array>
#include <algorithm>
#include <fstream>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <iostream>
#include <string>
#include <cassert>
#include <sstream>
#include <format>
#include <set>
#include <stack>
#include <vector>
#include <istream>
#include <regex>
#include <iomanip>

using namespace std;

//#define AOC_DEBUG

string g_board;
int g_board_width = 0;
int g_board_height = 0;
int g_board_length = 0;

#ifdef AOC_DEBUG
	#define AOC_LOG(x) { std::cout << x << '\n'; }
#else
	#define AOC_LOG(x) {}
#endif

typedef int64_t i64;

struct Vec2
{
	Vec2() :
		x(0),
		y(0)
	{ }

	Vec2(const int64_t in_x, const int64_t in_y) :
		x(in_x),
		y(in_y) {}

	Vec2(const int64_t idx)
	{
		x = idx % g_board_width;
		y = idx / g_board_width;
	}

	void operator+=(const Vec2& op2)
	{
		x += op2.x;
		y += op2.y;
	}
	Vec2 operator+(const Vec2& op2) const
	{
		return Vec2(x + op2.x, y + op2.y);
	}

	Vec2 operator-(const Vec2& op2) const
	{
		return Vec2(x - op2.x, y - op2.y);
	}

	Vec2 operator*(const int64_t op2) const
	{
		return Vec2(op2 * x, op2 * y);
	}

	Vec2 operator/(const int64_t op2) const
	{
		return Vec2(x / op2, y / op2);
	}

	Vec2 operator%(const int64_t op2) const
	{
		return Vec2(x % op2, y % op2);
	}

	bool operator==(const Vec2& op2) const
	{
		return x == op2.x && y == op2.y;
	}

	bool operator!=(const Vec2& op2) const
	{
		return x != op2.x || y != op2.y;
	}

	void operator-=(const Vec2& op2)
	{
		x -= op2.x;
		y -= op2.y;
	}

	bool operator<(const Vec2& op2) const
	{
		if (x == op2.x)
		{
			return y < op2.y;
		}

		return x < op2.x;
	}

	bool valid() const
	{
		return x >= 0 && x < g_board_width && y >= 0 && y < g_board_height;
	}

	int64_t index() const
	{
		if (valid())
		{
			return x + y * g_board_width;
		}
		else
		{
			return -1;
		}
	}

	int64_t x;
	int64_t y;
};

typedef Vec2 v2;

std::ostream& operator<<(std::ostream& s, const Vec2& p)
{
	s << "[" << p.x << ", " << p.y << "]";
	return s;
}

void load_inputs_flat(const std::string& input_file, bool load_sample, std::string& output)
{
	std::string file_name;
	if (load_sample)
	{
		file_name = "./Days/" + input_file + "_sample.txt";
	}
	else
	{
		file_name = "./Days/" + input_file + ".txt";
	}

	ifstream file(file_name);
	if (!file)
	{
		throw "File not found";
	}

	std::ostringstream ss;
	ss << file.rdbuf();
	output = ss.str();

	cout << file_name << " loaded\n";
}

void load_inputs_2d(const std::string& input_file, bool load_sample, std::string& output, int& width, int& height, int& length)
{
	std::string file_name;
	if (load_sample)
	{
		file_name = "./Days/" + input_file + "_sample.txt";
	}
	else
	{
		file_name = "./Days/" + input_file + ".txt";
	}

	ifstream file(file_name);
	if (!file)
	{
		throw "File not found";
	}

	output.clear();
	width = 0;
	height = 0;
	
	string line;
	while (std::getline(file, line))
	{
		if (line.size() == 0)
		{
			break;
		}
		output += line;
		width = (int)line.size();
		height++;
	}

	length = width * height;
	cout << file_name << " loaded\n\n";
}

constexpr double PI = 3.141592653589793238462643383;
constexpr double TWO_PI = PI * 2.0;

bool is_caps(string name)
{
	bool is_caps = all_of(name.begin(), name.end(), [](unsigned char c) {return std::isupper(c); });
	return is_caps;
}

int64_t pow_i64(const int64_t base, int64_t exp)
{
	int64_t ret = 1;
	while (exp)
	{
		ret *= base;
		exp--;
	}
	return ret;
}
