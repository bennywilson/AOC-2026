#include "Common.h"


char calculate_idx(string& seed, int64_t idx)
{
    if (idx < (int64_t)seed.length())
    {
        return seed[idx];
    }
    int64_t dist_to_prev = seed.length();
    int64_t counter = seed.length();
    int64_t cur_level = 1;
    int64_t cur_level_len = 0;

    int64_t init_seed_len = seed.length();

    while (counter <= idx)
    {
        // AOC_LOG("===========");
        // AOC_LOG("Dist to prev = " << dist_to_prev);
        dist_to_prev += cur_level - 1;
        counter += cur_level;
        //  AOC_LOG("Level = " << cur_level << ", length = " << cur_level);     
        cur_level++;
    }

    cur_level--;
    dist_to_prev -= (cur_level - 1);
    int64_t cur_level_start = counter - cur_level;
    int64_t prev_start = cur_level_start - dist_to_prev;
    int64_t rev = (prev_start)+cur_level - (idx - cur_level_start) - 1;

    //AOC_LOG("pass_start = " << pass_start << ", Cur level = " << cur_level << ", cur level start = " << cur_level_start << ", Cur level len = " << cur_level << ", prev start = " << prev_start << ", back dist " << dist_to_prev << ", rev idx = " << rev);

    if (rev < (int64_t)seed.length())
    {
        return seed[rev];
    }

    return calculate_idx(seed, rev);
}
void day_8_2()
{
    cout << "Day 8 Part 2" << endl;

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

    // Example: abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceac
    // Mine:    abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceac
  /* for (int i = 0; i < 64; i++)
    {
        cout << calculate_idx(seed, i);
    }*/

   /* for (int i = 59; i < 59 + 8; i++)
    {
        // Example:     dceacbed
        // Mine:        dceacbed
        cout << calculate_idx(seed, i);
    }*/

    for (int i = password_start - 1; i < password_start + password_length - 1; i++)
    {
        // Answer:      pdtcsgcmgdtcmwpd
        // Mine:        pdtcsgcmgdtcmwpd
        cout << calculate_idx(seed, i);
    }
    cout << "\n\n";
   /* Works 
   for (int64_t i = 1; i < 30; i++)
    {
        int64_t dist_to_prev = seed.length();
        int64_t counter = seed.length();
        int64_t cur_level = 1;
        int64_t cur_level_len = 0;
        
        int64_t init_seed_len = seed.length();


        while (counter <= i)
        {
           // AOC_LOG("===========");
           // AOC_LOG("Dist to prev = " << dist_to_prev);
            dist_to_prev += cur_level - 1;
            counter += cur_level;
          //  AOC_LOG("Level = " << cur_level << ", length = " << cur_level);
            cur_level++;
        }

        cur_level--;
        dist_to_prev -= (cur_level - 1);
        int64_t cur_level_start = counter - cur_level;
        int64_t prev_start = cur_level_start - dist_to_prev;
        int64_t rev = (prev_start) + cur_level - (i - cur_level_start) - 1;

        AOC_LOG("i = " << i << ", Cur level = " << cur_level << ", cur level start = " << cur_level_start << ", Cur level len = " << cur_level << ", prev start = " << prev_start << ", back dist " << dist_to_prev << ", rev idx = " << rev);
    }*/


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
