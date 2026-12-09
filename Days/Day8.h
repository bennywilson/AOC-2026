#include "Common.h"


void day_8_2()
{
    cout << "Day 8 Part 2" << endl;

    string input_buf;
    load_inputs_flat("day8", 1, input_buf);

    string line;
    std::vector<string> lines;
    istringstream input_stream(input_buf);

    string seed;
    int password_start;
    int password_length;

    while (getline(input_stream, line))
    {
        line = line.substr(line.find(":") + 2);
        lines.push_back(line);
    }

    assert(lines.size() == 3);
    seed = lines[0];
    password_start = 9;//std::stoi(lines[1]);
    password_length = 1;//6std::stoi(lines[2]);

    cout << "Seed: " << seed << endl;
    cout << "Password start: " << password_start << endl;
    cout << "Password length: " << password_length << endl;

#if 1
  {
        // Sample output = dceacbed
        int64_t level = 1;
        int64_t counter = seed.length();
        int64_t init_seed_len = seed.length();
        int64_t dist_to_prev = seed.length();

        while (counter <= password_start)
        {
            AOC_LOG("===========");
            AOC_LOG("Dist to prev = " << dist_to_prev);
            dist_to_prev += level - 1;
            counter += level;
            AOC_LOG("Level = " << level);
            level++;
        }
    }
#endif

    #if 0
    {
        int64_t n = 1;
        int64_t init_seed_len = seed.length();

        while (seed.length() < password_start + password_length)
        {
            string prefix = seed.substr(n - 1, n);
            std::reverse(prefix.begin(), prefix.end());

            AOC_LOG("=======================================================")
                AOC_LOG("Step " << n << ". Prefix = " << prefix);
            AOC_LOG("Cur seed len: " << seed.length());
            AOC_LOG("Dist to prev = " << init_seed_len + seed.length() - n);
            AOC_LOG("Level = " << n - 1);
            seed.append(prefix);
            n++;
        }
    }
#endif
//    string password = seed.substr(password_start - 1, password_length);
    //cout << "Password = " << password;
}


/**
 *  Output =
 */
void day_8_1()
{
    cout << "Day 8 Part 1" << endl;

    string input_buf;
    load_inputs_flat("day8", 0, input_buf);

    string line;
    std::vector<string> lines;
    istringstream input_stream(input_buf);

    string seed;
    int password_start;
    int password_length;

    while (getline(input_stream, line))
    {
        line = line.substr(line.find(":") + 2);
        lines.push_back(line);
    }

    assert(lines.size() == 3);
    seed = lines[0];
    password_start = std::stoi(lines[1]);
    password_length = std::stoi(lines[2]);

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
