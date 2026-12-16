#include <array>
#include <iostream>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#define TOP_LEFT_CORNER 'F'
#define TOP_RIGHT_CORNER '7'
#define BOTTOM_LEFT_CORNER 'L'
#define BOTTOM_RIGHT_CORNER 'J'
#define PIPE_UPDOWN '|'
#define PIPE_SIDE '-'
#define DAMAGED '.'
#define OBSTRUCTED '#'

using grid_t = std::vector<std::string>;

enum class NEIGHBOR_TYPE
{
    TOP,
    DOWN,
    LEFT,
    RIGHT,
};

static std::unordered_map<char, int> tile_latencies{
    {TOP_LEFT_CORNER, 5},      {TOP_RIGHT_CORNER, 7}, {BOTTOM_LEFT_CORNER, 11},
    {BOTTOM_RIGHT_CORNER, 13}, {PIPE_UPDOWN, 2},      {PIPE_SIDE, 3},
};

static std::unordered_set<char> corners{
    TOP_LEFT_CORNER,
    TOP_RIGHT_CORNER,
    BOTTOM_LEFT_CORNER,
    BOTTOM_RIGHT_CORNER,
};

static std::unordered_set<char> pipes{
    PIPE_UPDOWN,
    PIPE_SIDE,
};

struct Tile
{
    Tile() : symbol('_')
    {
    }
    Tile(const char symbol_, const std::array<std::string, 4> &neighbor_conditions_)
        : symbol(symbol_), neighbor_conditions(neighbor_conditions_)
    {
    }

    char symbol;
    std::array<std::string, 4> neighbor_conditions; // Up, down, left, right
};

// Mapping of the circuit symbols to array of 4 neighbor conditions
static std::unordered_map<char, std::array<std::string, 4>> tile_types{
    {TOP_LEFT_CORNER, {"_", "LJ|", "_", "7J-"}},    {TOP_RIGHT_CORNER, {"_", "LJ|", "FL-", "_"}},
    {BOTTOM_LEFT_CORNER, {"F7|", "_", "_", "7J-"}}, {BOTTOM_RIGHT_CORNER, {"F7|", "_", "FL-", "_"}},
    {PIPE_UPDOWN, {"F7|", "LJ|", "_", "_"}},        {PIPE_SIDE, {"_", "_", "F7LJ-", "F7LJ-"}},
};

inline void fill_in_corners(grid_t &grid)
{
    const std::size_t rows = grid.size();
    const std::size_t columns = grid[0].size();

    if (rows == 0 || columns == 0)
        return;

    grid[0][0] = TOP_LEFT_CORNER;
    grid[0][columns - 1] = TOP_RIGHT_CORNER;
    grid[rows - 1][0] = BOTTOM_LEFT_CORNER;
    grid[rows - 1][columns - 1] = BOTTOM_RIGHT_CORNER;
}

std::vector<std::pair<NEIGHBOR_TYPE, Tile>> get_neighbors(grid_t &grid, const int x, const int y)
{
    std::vector<std::pair<NEIGHBOR_TYPE, Tile>> neighbors;
    const int rows_int = static_cast<int>(grid.size());
    const int cols_int = static_cast<int>(grid[0].size());
    const char &tile = grid[y][x];
    for (int i = y - 1; i < y + 2; ++i)
    {
        if (i < 0)
        {
            neighbors.push_back(std::make_pair(NEIGHBOR_TYPE::TOP, Tile()));
            continue;
        }
        if (i >= rows_int)
        {
            neighbors.push_back(std::make_pair(NEIGHBOR_TYPE::DOWN, Tile()));
            continue;
        }
        if (i == y)
        {
            continue;
        }

        if (i == y - 1)
        {
            neighbors.push_back(
                std::make_pair(NEIGHBOR_TYPE::TOP, Tile{grid[i][x], tile_types[tile]}));
        }
        if (i == y + 1)
        {
            neighbors.push_back(
                std::make_pair(NEIGHBOR_TYPE::DOWN, Tile{grid[i][x], tile_types[tile]}));
        }
    }
    for (int i = x - 1; i < x + 2; ++i)
    {
        if (i < 0)
        {
            neighbors.push_back(std::make_pair(NEIGHBOR_TYPE::LEFT, Tile()));
            continue;
        }
        if (i >= cols_int)
        {
            neighbors.push_back(std::make_pair(NEIGHBOR_TYPE::RIGHT, Tile()));
            continue;
        }
        if (i == x)
        {
            continue;
        }

        if (i == x - 1)
        {
            neighbors.push_back(
                std::make_pair(NEIGHBOR_TYPE::LEFT, Tile{grid[y][i], tile_types[tile]}));
        }
        if (i == x + 1)
        {
            neighbors.push_back(
                std::make_pair(NEIGHBOR_TYPE::RIGHT, Tile{grid[y][i], tile_types[tile]}));
        }
    }
    return neighbors;
}

std::size_t calculate_latency(grid_t &grid)
{
    std::size_t latency = 0;
    const std::size_t rows = grid.size();
    const std::size_t columns = grid[0].size();

    for (std::size_t i = 0; i < rows; ++i)
    {
        for (std::size_t j = 0; j < columns; ++j)
        {
            const auto &tile = grid[i][j];

            if (tile_latencies.find(tile) == tile_latencies.end())
                continue;

            const std::size_t position_factor = (j * 1000) + (i) + 1;
            latency += position_factor * tile_latencies[tile];
        }
    }

    return latency;
}

void repair_board(grid_t &grid)
{
    const auto cmpLambda = [](const int &a, const int &b) { return a >= b; };

    fill_in_corners(grid);

    const std::size_t rows = grid.size();
    const std::size_t columns = grid[0].size();
    bool repaired_cell = true;
    while (repaired_cell)
    {
        repaired_cell = false;
        for (std::size_t i = 0; i < rows; ++i)
        {
            for (std::size_t j = 0; j < columns; ++j)
            {
                auto &tile = grid[i][j];

                if (tile != DAMAGED)
                    continue;

                std::unordered_map<char, int> tile_counts;
                std::map<int, char, decltype(cmpLambda)> tile_counts_rev(cmpLambda);
                auto neighbors = get_neighbors(grid, static_cast<int>(j), static_cast<int>(i));
                // For each tile type, walk through the neighbor pieces and compute which tile type
                // is the best fit for this broken piece
                for (const auto &ttype : tile_types)
                {
                    const auto [ttile, ttile_types] = ttype;
                    auto ctile = Tile(ttile, ttile_types);
                    for (const auto &neighbor : neighbors)
                    {
                        const auto [ntype, ntile] = neighbor;
                        switch (ntype)
                        {
                        case NEIGHBOR_TYPE::TOP:
                        {
                            if (ctile.neighbor_conditions[0].find(ntile.symbol) !=
                                std::string::npos)
                            {
                                ++tile_counts[ctile.symbol];
                            }
                        }
                        case NEIGHBOR_TYPE::DOWN:
                        {
                            if (ctile.neighbor_conditions[1].find(ntile.symbol) !=
                                std::string::npos)
                            {
                                ++tile_counts[ctile.symbol];
                            }
                        }
                        case NEIGHBOR_TYPE::LEFT:
                        {
                            if (ctile.neighbor_conditions[2].find(ntile.symbol) !=
                                std::string::npos)
                            {
                                ++tile_counts[ctile.symbol];
                            }
                        }
                        case NEIGHBOR_TYPE::RIGHT:
                        {
                            if (ctile.neighbor_conditions[3].find(ntile.symbol) !=
                                std::string::npos)
                            {
                                ++tile_counts[ctile.symbol];
                            }
                        }
                        }
                    }
                }

                // Sort the scores and find the tile type with the highest score for this broken
                // tile
                for (const auto &cnt : tile_counts)
                {
                    const auto [tile_symbol, tile_count] = cnt;
                    tile_counts_rev[tile_count] = tile_symbol;
                }

                if (tile_counts_rev.empty())
                    continue;

                const int score = tile_counts_rev.begin()->first;
                if (score < 2)
                    continue;

                // Assign the highest scoring tile type to this current tile
                tile = tile_counts_rev.begin()->second;
                repaired_cell = true;
            }
        }
    }
}

int main()
{
    /**/
    grid_t grid{
        "...#..", "......", "F...F.", "L..7..", "......", "...#..",
    };
    repair_board(grid);
    std::cout << calculate_latency(grid) << "\n";
    /**/
    return 0;
}
