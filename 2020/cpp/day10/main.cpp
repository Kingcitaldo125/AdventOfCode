#include <algorithm>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
#include <utility>

/*
static const std::string input_joltages = 
"16\n"
"10\n"
"15\n"
"5\n"
"1\n"
"11\n"
"7\n"
"19\n"
"6\n"
"12\n"
"4\n"
;
*/

/**/
static const std::string input_joltages =
"28\n"
"33\n"
"18\n"
"42\n"
"31\n"
"14\n"
"46\n"
"20\n"
"48\n"
"47\n"
"24\n"
"23\n"
"49\n"
"45\n"
"19\n"
"38\n"
"39\n"
"11\n"
"1\n"
"32\n"
"25\n"
"35\n"
"8\n"
"17\n"
"7\n"
"9\n"
"4\n"
"2\n"
"34\n"
"10\n"
"3\n"
;
/**/

std::vector<std::string> split_string(const std::string& input, const char delim)
{
    std::vector<std::string> splits;
    std::stringstream ss(input);
    std::string holder;
    while(std::getline(ss, holder, delim))
    {
        splits.push_back(std::move(holder));
    }

    return splits;
}

std::vector<int> read_inputs(const std::string& input)
{
    std::vector<int> inps;
    auto splits = split_string(input, '\n');
    for(const auto& sp : splits)
    {
        inps.push_back(std::stoi(sp));
    }
    std::sort(inps.begin(), inps.end());
    return inps;
}

std::vector<std::size_t> find_joltages(const std::vector<int>& joltages, const int input)
{
    auto vecit = std::vector<std::size_t>{};
    auto it = joltages.begin();

    if (input != 0)
        it = std::find(it, joltages.end(), input);

    for(int i = 1; i < 4; ++i)
    {
        auto xiter = std::find(it, joltages.end(), input + i);
        if (xiter == joltages.end())
            continue;
        vecit.push_back(std::distance(joltages.begin(), xiter));
    }

    return vecit;
}

static std::unordered_set<int> visited;

void collect_joltages_help(const std::vector<int>& joltages, int& onesums, int& threesums, const int last, const int start_idx)
{
    if (start_idx >= static_cast<int>(joltages.size()))
        return;

    std::size_t jsum = 0;
    const int jsi = start_idx < 0 ? 0 : joltages[start_idx];
    const auto [_,inserted] = visited.insert(jsi);
    if (!inserted)
        return;

    //std::cout << "jsi: " << jsi << "\n";
    const int xdiff = jsi - last;
    if (xdiff == 1)
    {
        ++onesums;
    }
    else if (xdiff == 3)
    {
        ++threesums;
    }

    auto njoltages = find_joltages(joltages, jsi);
    for(const auto nit : njoltages)
    {
        auto& jn = joltages[nit];
        if (jn == jsi + 1)
        {
            collect_joltages_help(joltages, onesums, threesums, jsi, nit);
        }
        if (jn == jsi + 3)
        {
            collect_joltages_help(joltages, onesums, threesums, jsi, nit);
        }
    }
}

inline void collect_joltages(const std::vector<int>& joltages)
{
    if (joltages.empty())
        return;
    int onesums = 0, threesums = 1;
    int built_in_joltage = joltages.back() + 3;
    collect_joltages_help(joltages, onesums, threesums, 0, -1);
    std::cout << "onesums: " << onesums << "\n";
    std::cout << "threesums: " << threesums << "\n";
    std::cout << "onesums * threesums: " << (onesums * threesums) << "\n";
    std::cout << "built_in_joltage: " << built_in_joltage << "\n";
}

int main()
{
    const auto jolts = read_inputs(input_joltages);
    collect_joltages(jolts);
    return 0;
}
