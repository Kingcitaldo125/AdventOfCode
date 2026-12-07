#include <iostream>
#include <vector>

#include <cassert>

static const std::string colors = "roygbv";

std::size_t find_next_color_distance(int cur_color_idx, const char next_color)
{
    std::size_t ctr = 0;
    while (1)
    {
        // Make sure we don't walk off the end of the color string (wrap-around)
        cur_color_idx = cur_color_idx % static_cast<int>(colors.size());

        if (colors[cur_color_idx] == next_color)
            break;

        ++cur_color_idx;
        ++ctr;
    }

    return ctr;
}

std::size_t find_total_color_distance(const std::string &program)
{
    // bottom-up DP approach to finding the next color index based on the current color index for
    // both the program and our set of color ids
    std::size_t dist = 0;
    std::size_t cidx = 0;
    for (std::size_t idx = 0; idx < program.size(); ++idx)
    {
        // Search in the color string for the index of the current color in our program
        // Also look up the next index to move our current color pointer/index to for the next
        // iteration
        const char color = colors[cidx];
        const char next_color = program[idx];
        const auto nidx = colors.find(next_color);

        // If the current and next colors equal, just move forward by the number of colors in our
        // color set. otherwise, locate the distance to that next color in the color set
        std::size_t ldist =
            color == next_color ? colors.size() : find_next_color_distance(cidx, next_color);

        cidx = nidx;
        dist += ldist;
    }
    return dist;
}

inline std::size_t run_prog(const std::string &prog)
{
    std::size_t ftd = find_total_color_distance(prog);
    return ftd;
}

int main()
{
    assert(run_prog("obbvb") == 16);
    assert(run_prog("roygbv") == 11);
    assert(run_prog("vbgyor") == 30);
    assert(run_prog("vvvvvv") == 35);
    return 0;
}
