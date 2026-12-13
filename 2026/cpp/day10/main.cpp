#include <algorithm>
#include <functional>
#include <iostream>
#include <list>
#include <numeric>
#include <sstream>
#include <unordered_set>
#include <vector>

#include <cassert>

static std::string region_input = "###################\n"
                                  "#@#...#@....#@....#\n"
                                  "#.#.#.#.###.#.#####\n"
                                  "#...#.#.#.#.#.#...#\n"
                                  "#.#####.#.#.#.#.#.#\n"
                                  "#....S#...#S#...#S#\n"
                                  "###################\n"
                                  "\n"
                                  "#########################\n"
                                  "#@..#.#@....#@..#.#@....#\n"
                                  "#.###.#.#####.#.#.#####.#\n"
                                  "#.....#.#...#.#.#.#.#...#\n"
                                  "#####.#.#.###.###.#.#.###\n"
                                  "#....S#....S#....S#....S#\n"
                                  "#########################\n"
                                  "\n"
                                  "#########################\n"
                                  "#@..#...#@....#.#@......#\n"
                                  "#.#.#.#.#.#####.#.#.#####\n"
                                  "#.#...#.#.#.....#.#.....#\n"
                                  "#.#######.#.###.#.#####.#\n"
                                  "#...#...#.#...#.#.#...#.#\n"
                                  "#.#.#.###.###.#.#.###.#.#\n"
                                  "#.#....S#.....#S#...#..S#\n"
                                  "#########################\n";

#define ROBOT '@'
#define PATH '.'
#define WALL '#'
#define SHELTER 'S'

struct Cell
{
    Cell() : x(-1), y(-1), symbol("")
    {
        occupied = false;
    }
    Cell(const int &xx, const int &yy, const std::string &symb) : x(xx), y(yy), symbol(symb)
    {
        occupied = false;
    }
    int x;
    int y;
    std::string symbol;
    bool occupied;
};

using Region = std::vector<std::vector<Cell>>;
using PathStack_t = std::list<std::string>;
using Visited_t = std::unordered_set<std::string>;
using Neighbors_t = std::vector<std::pair<int, int>>;

inline void print_region(const Region &region)
{
    for (const auto &row : region)
    {
        for (const auto &cell : row)
        {
            std::cout << cell.symbol;
        }
        puts("");
    }
}

inline void print_all_regions(const std::vector<Region> &regions)
{
    for (std::size_t i = 0; i < regions.size(); ++i)
    {
        std::cout << "Region '" << (i + 1) << "':\n";
        print_region(regions[i]);
    }
}

std::vector<std::string> split_string(const std::string &str, const char delim)
{
    std::vector<std::string> splits;
    std::stringstream ss(str);
    std::string holder;
    while (std::getline(ss, holder, delim))
    {
        splits.push_back(std::move(holder));
    }

    return splits;
}

std::vector<Region> process_input(const std::string &input)
{
    std::vector<Region> regions;
    const auto parts = split_string(input, '\n');
    for (auto it = parts.begin(); it < parts.end(); ++it)
    {
        std::string region_str = *it;
        const bool is_delimiter = std::all_of(region_str.begin(), region_str.end(),
                                              [&](const char c) { return c == WALL; });
        if (is_delimiter)
        {
            Region region;
            auto jt = it;
            it = std::find_if(it + 1, parts.end(),
                              [](const auto &sstr) {
                                  return std::all_of(sstr.begin(), sstr.end(),
                                                     [&](const char c) { return c == WALL; });
                              }) +
                 1;

            for (; jt < it; ++jt)
            {
                std::vector<Cell> row;
                region_str = *jt;
                for (std::size_t xitr = 0; xitr < region_str.size(); ++xitr)
                {
                    const int x = static_cast<int>(xitr);
                    const int y = static_cast<int>(std::distance(parts.begin(), jt));
                    const auto symb = std::string(1, region_str[x]);

                    row.push_back(Cell(x, y, symb));
                }
                region.push_back(std::move(row));
            }
            regions.push_back(std::move(region));
        }
    }
    return regions;
}

Neighbors_t get_neighbors(const Region &grid, const int x, const int y)
{
    Neighbors_t neighbors;
    for (int i = y - 1; i < y + 2; ++i)
    {
        if (i < 0 || i >= static_cast<int>(grid.size()) || i == y)
            continue;

        const auto &cell_symbol = grid[i][x].symbol;
        const auto path_symb = std::string(1, PATH);
        const auto shelter_symb = std::string(1, SHELTER);
        if (cell_symbol != path_symb && cell_symbol != shelter_symb)
            continue;

        neighbors.push_back(std::make_pair(x, i));
    }

    for (int i = x - 1; i < x + 2; ++i)
    {
        if (i < 0 || i >= static_cast<int>(grid[0].size()) || i == x)
            continue;

        const auto &cell_symbol = grid[y][i].symbol;
        const auto path_symb = std::string(1, PATH);
        const auto shelter_symb = std::string(1, SHELTER);
        if (cell_symbol != path_symb && cell_symbol != shelter_symb)
            continue;

        neighbors.push_back(std::make_pair(i, y));
    }

    return neighbors;
}

inline std::string determine_direction(const int x, const int y, const int nx, const int ny)
{
    if (x != nx)
        return nx < x ? "L" : "R";
    else if (y != ny)
        return ny < y ? "U" : "D";

    return "_";
}

inline std::string coord_to_string(const int x, const int y)
{
    return std::to_string(x) + "," + std::to_string(y);
}

bool find_path(Region &grid, Visited_t &visited, PathStack_t &path_stack, const int x, const int y)
{
    auto cell = grid[y][x];
    visited.insert(coord_to_string(x, y));

    if (cell.symbol == "S" && !cell.occupied)
    {
        cell.occupied = true;
        return true;
    }

    const auto neighbors = get_neighbors(grid, x, y);
    for (const auto &neighbor : neighbors)
    {
        const auto [nx, ny] = neighbor;

        if (visited.find(coord_to_string(nx, ny)) != visited.end())
            continue;

        const auto dir = determine_direction(x, y, nx, ny);
        path_stack.push_back(dir);

        const auto r = find_path(grid, visited, path_stack, nx, ny);
        if (r)
            return r;
    }

    if (!path_stack.empty())
        path_stack.pop_back();
    return false;
}

std::vector<std::size_t> get_regions_path_sums(std::vector<Region> &regions)
{
    std::vector<std::size_t> path_sums;
    int rcount = 1;
    for (auto &region : regions)
    {
        std::size_t rsum = 0;
        for (std::size_t y = 0; y < region.size(); ++y)
        {
            for (std::size_t x = 0; x < region[0].size(); ++x)
            {
                const Cell &cell = region[y][x];

                if (cell.symbol != std::string(1, ROBOT))
                    continue;

                PathStack_t path_stack;
                Visited_t visited;
                const auto r = find_path(region, visited, path_stack, x, y);
                if (r)
                {
                    rsum += path_stack.size();
                }
            }
        }
        path_sums.push_back(rsum);
        ++rcount;
    }

    return path_sums;
}

inline std::size_t psums_product(const std::vector<std::size_t> &psums)
{
    return std::accumulate(psums.cbegin(), psums.cend(), 1, std::multiplies<std::size_t>());
}

int main()
{
    auto regions = process_input(region_input);
    const auto psums = get_regions_path_sums(regions);
    assert(psums_product(psums) == 48384);
    return 0;
}
