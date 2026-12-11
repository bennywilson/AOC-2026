#include "Common.h"

static char calculate_idx(string& seed, int64_t idx)
{
    if (idx < (int64_t)seed.length())
    {
        return seed[idx];
    }

    int64_t dist_to_dst = seed.length();
    int64_t cur_idx = seed.length();
    int64_t cur_level = 1;

    while (cur_idx <= idx)
    {
        dist_to_dst += cur_level - 1;
        cur_idx += cur_level;
        cur_level++;
    }

    cur_level--;
    dist_to_dst -= (cur_level - 1);

    int64_t cur_level_start = cur_idx - cur_level;
    int64_t prev_start = cur_level_start - dist_to_dst;
    int64_t rev = (prev_start) + cur_level - (idx - cur_level_start) - 1;

    //AOC_LOG("pass_start = " << pass_start << ", Cur level = " << cur_level << ", cur level start = " << cur_level_start << ", Cur level len = " << cur_level << ", prev start = " << prev_start << ", back dist " << dist_to_prev << ", rev idx = " << rev);

    if (rev < (int64_t)seed.length())
    {
        return seed[rev];
    }

    return calculate_idx(seed, rev);
}

/**
 *  Output = wpdtmcsgwpddgmwp
 */
static void day_8_2()
{
    cout << "Day 8 Part 2" << endl;

    string input_buf;
    load_inputs_flat("day8", 0, input_buf);

    string line;
    std::vector<string> lines;
    istringstream input_stream(input_buf);

    while (getline(input_stream, line))
    {
        line = line.substr(line.find(":") + 2);
        lines.push_back(line);
    }
    assert(lines.size() == 3);

    string seed = lines[0];
    int64_t password_start = std::stoi(lines[1]);
    int64_t password_length = std::stoi(lines[2]);

    cout << "Seed: " << seed << endl;
    cout << "Password start: " << password_start << endl;
    cout << "Password length: " << password_length << endl;

    password_start += 100000000000000;
    for (int64_t i = password_start - 1; i < password_start + password_length - 1; i++)
    {
        cout << calculate_idx(seed, i);
    }
    cout << "\n\n";
}

/**
 *  Output = pdtcsgcmgdtcmwpd
 */
static void day_8_1()
{
    cout << "Day 8 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day8", 0, input_buf);

    string line;
    std::vector<string> lines;
    istringstream input_stream(input_buf);

    while (getline(input_stream, line))
    {
        line = line.substr(line.find(":") + 2);
        lines.push_back(line);
    }

    assert(lines.size() == 3);
    string seed = lines[0];
    int password_start = std::stoi(lines[1]);
    int password_length = std::stoi(lines[2]);

    cout << "Seed: " << seed << endl;
    cout << "Password start: " << password_start << endl;
    cout << "Password length: " << password_length << endl;

    int n = 1;
    while (seed.length() < password_start + password_length)
    {
        string prefix = seed.substr(n-1, n);
        std::reverse(prefix.begin(), prefix.end());
        seed.append(prefix);

        AOC_LOG("Step " << n);
        AOC_LOG(seed);
        n++;
    }

    string password = seed.substr(password_start - 1, password_length);
    cout << "Password = " << password;
}
