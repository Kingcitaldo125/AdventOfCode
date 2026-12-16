#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

static std::string room_input = "Room \"T\":\n"
                                "\n"
                                "92tt9\n"
                                "2929t\n"
                                "TTt2T\n"
                                "ttt29\n"
                                "99t9t\n"
                                "\n"
                                "##.##\n"
                                "##..#\n"
                                "..#..\n"
                                "#...#\n"
                                "##.##\n"
                                "\n"
                                "\n"
                                "Room \"t\":\n"
                                "\n"
                                "t9tt9\n"
                                "9t2tt\n"
                                "t9t9t\n"
                                "tt22t\n"
                                "9tt29\n"
                                "\n"
                                "##.##\n"
                                "##..#\n"
                                "..#..\n"
                                "#..##\n"
                                "##.##\n"
                                "\n"
                                "\n"
                                "Room \"9\":\n"
                                "\n"
                                "92229\n"
                                "ttt9t\n"
                                "t2ttt\n"
                                "t9t29\n"
                                "9tt9t\n"
                                "\n"
                                "##.##\n"
                                "###.#\n"
                                "..#..\n"
                                "#.###\n"
                                "##.##\n"
                                "\n"
                                "\n"
                                "Room \"2\":\n"
                                "\n"
                                "92299\n"
                                "222t2\n"
                                "222t2\n"
                                "9t222\n"
                                "29229\n"
                                "\n"
                                "##.##\n"
                                "#..##\n"
                                "..#..\n"
                                "##..#\n"
                                "##.##\n";

struct Room
{
    Room() = default;
    Room(const std::string &_id, const std::vector<std::string> &_rec_grid,
         const std::vector<std::string> &_mund_grid)
        : id(_id), recursive_grid(_rec_grid), mundane_grid(_mund_grid)
    {
    }

    friend std::ostream &operator<<(std::ostream &stream, const Room &other_room);
    std::string id;
    std::vector<std::string> recursive_grid;
    std::vector<std::string> mundane_grid;
};

enum class DEPLOY_MODE
{
    RECURSIVE = 0,
    MUNDANE,
};

using Rooms_t = std::unordered_map<std::string, Room>;
using Grid_t = std::vector<std::string>;
using Visited_t = std::unordered_set<std::string>;
using Neighbors_t = std::vector<std::pair<int, int>>;

std::ostream &operator<<(std::ostream &stream, const Room &other_room)
{
    stream << other_room.id << ":\n";
    for (const auto &row : other_room.recursive_grid)
    {
        stream << row << "\n";
    }
    stream << "\n";
    for (const auto &row : other_room.mundane_grid)
    {
        stream << row << "\n";
    }
    return stream;
}

inline std::string coord_to_string(const int x, const int y)
{
    return std::to_string(x) + "," + std::to_string(y);
}

inline void print_grid(const Grid_t &grid)
{
    for (const auto &row : grid)
    {
        std::cout << row << "\n";
    }
}

inline Grid_t create_placeholder_grid(const std::size_t grid_size)
{
    Grid_t grid(grid_size);
    std::string placeholder;
    for (int i = 0; i < grid_size; ++i)
    {
        placeholder += '*';
    }
    for (auto &row : grid)
    {
        row = placeholder;
    }
    return grid;
}

// Split a string based on a character delimiter and return a list of strings split around that
// delimiter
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

// Take in an input string and parse out collections of rooms from the string's contents
Rooms_t create_rooms(const std::string &input)
{
    Rooms_t rooms;
    Room r;
    const auto splits = split_string(input, '\n');
    int newline_count = 0;
    for (auto it = splits.begin(); it < splits.end(); ++it)
    {
        std::string holder = *it;
        if (newline_count == 4)
        {
            newline_count = 0;
            rooms[r.id] = std::move(r);
            // std::cout << r.id << " = \"" << r << "\"\n";
        }

        if (it->find("Room") != std::string::npos)
        {
            const std::string room_str = holder;
            const auto first_quot = room_str.find("\"");
            const auto second_quot = room_str.find("\"", first_quot + 1);
            const auto room_id = room_str.substr(first_quot + 1, (second_quot - first_quot) - 1);
            r.id = room_id;
        }
        else if (it->find("#") != std::string::npos || it->find(".") != std::string::npos)
        {
            // parse it as a mundane grid
            while (holder.find("#") != std::string::npos || holder.find(".") != std::string::npos)
            {
                holder = *it;
                r.mundane_grid.push_back(std::move(holder));
                if (!holder.empty())
                    ++it;
            }
        }
        else if (it->empty())
        {
            ++newline_count;
        }
        else
        {
            // parse it as a recursive grid
            while (!holder.empty())
            {
                holder = *it;
                r.recursive_grid.push_back(std::move(holder));
                if (!holder.empty())
                    ++it;
            }
        }
    }

    if (rooms.find(r.id) == rooms.end())
    {
        rooms[r.id] = r;
    }

    return rooms;
}

// Take the contents of a grid and flatten those into a single string.
std::string flatten(const Grid_t &grid)
{
    std::string contents;
    for (const auto &mstr : grid)
    {
        contents += mstr;
    }
    return contents;
}

// replace occurrences of 't' in 'mstr' with the contents of 'mstr2'
std::string replace(std::string mstr, const std::string &mstr2, const char t)
{
    if (mstr.empty())
        return mstr;

    const auto tloc = mstr.find(t);

    if (tloc == std::string::npos)
        return mstr;

    const auto tprefix = std::string(mstr.begin(), mstr.begin() + tloc);
    const auto total_prefix = tprefix + mstr2;
    auto next_it = mstr.begin() + tloc + 1;
    if (next_it >= mstr.end())
    {
        return total_prefix;
    }
    return total_prefix + replace(std::string(next_it, mstr.end()), mstr2, t);
}

Grid_t format_grid_string(const Room &room, const std::string &grid_string)
{
    std::size_t col_count = room.recursive_grid.size();
    col_count = col_count * col_count;

    Grid_t grid(col_count);
    std::string holder;
    for (std::size_t i = 0; i < grid_string.size(); ++i)
    {
        if (i % col_count == 0 && i > 0)
        {
            std::cout << "pushing: " << holder << "\n";
            grid.push_back(std::move(holder));
        }
        holder += grid_string[i];
    }
    return grid;
}

void replace_cell_in_grid(Grid_t &grid, const Room &room, const DEPLOY_MODE deploy_mode,
                          const std::size_t x, const std::size_t y)
{
    // Fill in a N*N subgrid using the 'mundane_grid' contents of the room we were given
    const std::size_t mg_size = room.mundane_grid.size();
    std::size_t mg_y = 0;
    for (std::size_t row_idx = y; row_idx < grid.size(); ++row_idx)
    {
        if (row_idx >= grid.size())
            break;

        auto &row = grid[row_idx];
        // std::cout << "lrow: " << row << "\n";
        std::size_t mg_x = 0;
        for (std::size_t col_idx = x; col_idx < mg_size + x; ++col_idx)
        {
            if (mg_y >= mg_size || mg_x >= mg_size)
                break;

            if (mg_y >= grid.size() || mg_x >= row.size())
                break;

            // std::cout << "mg_y: " << mg_y << "\n";
            // std::cout << "mg_x: " << mg_x << "\n";

            /**/
            switch (deploy_mode)
            {
            case DEPLOY_MODE::RECURSIVE:
            {
                row[col_idx] = room.recursive_grid[mg_y][mg_x];
                break;
            }
            case DEPLOY_MODE::MUNDANE:
            {
                row[col_idx] = room.mundane_grid[mg_y][mg_x];
                break;
            }
            }
            /**/
            ++mg_x;
        }
        // puts("");
        ++mg_y;
    }
}

Grid_t deploy(Rooms_t &rooms, const Room &room, const DEPLOY_MODE deploy_mode)
{
    const std::size_t rgrid_size = room.recursive_grid.size();
    const std::size_t xgrid_size = rgrid_size * rgrid_size;

    // Setup the output grid
    auto grid = create_placeholder_grid(xgrid_size);
    // Walk through all of the room IDs in each of the rows in the room's recursive listing of rooms
    std::size_t y = 0;
    for (std::size_t row_idx = 0; row_idx < rgrid_size; ++row_idx)
    {
        if (row_idx >= rgrid_size)
            break;

        auto &row = room.recursive_grid[row_idx];
        const auto col_mag = row.size();
        std::size_t x = 0;
        // std::cout << "row: " << row << "\n";
        // std::cout << "y: " << y << "\n";
        for (std::size_t col_idx = 0; col_idx < col_mag; ++col_idx)
        {
            if (col_idx >= row.size())
                break;

            // Replace this room's ID with its mundane contents
            const std::string room_cell = std::string(1, row[col_idx]);
            auto &oroom = rooms[room_cell];
            // std::cout << "oroom: " << oroom.id << "\n";
            // std::cout << "col_idx: " << col_idx << "\n";
            // std::cout << "room_cell size: " << room_cell.size() << "\n";
            // std::cout << "x: " << x << "\n";
            replace_cell_in_grid(grid, oroom, deploy_mode, x, y);
            x += oroom.recursive_grid.size();
        }
        y += rgrid_size;
        // puts("");
    }

    return grid;
}

Grid_t deploy_grid(Grid_t &grid, Rooms_t &rooms, const DEPLOY_MODE deploy_mode)
{
    // Setup the output grid
    const std::size_t outgrid_size = grid.size() * 5;
    auto outgrid = create_placeholder_grid(outgrid_size);
    std::size_t yy = 0;
    for (std::size_t y = 0; y < grid.size(); ++y)
    {
        std::size_t xx = 0;
        for (std::size_t x = 0; x < grid[0].size(); ++x)
        {
            const std::string room_cell = std::string(1, grid[y][x]);
            auto &oroom = rooms[room_cell];
            replace_cell_in_grid(outgrid, oroom, deploy_mode, xx, yy);
            xx += 5; // recursive/mundane grid length for any room
        }
        yy += 5; // recursive/mundane grid length for any room
    }
    return outgrid;
}

Neighbors_t get_neighbors(const Grid_t &grid, const int x, const int y)
{
    Neighbors_t neighbors;
    const int rows = static_cast<int>(grid.size());
    const int cols = static_cast<int>(grid[0].size());

    for (int i = y - 1; i < y + 2; ++i)
    {
        if (i < 0 || i >= rows || i == y)
            continue;

        if (grid[i][x] != '.')
            continue;

        neighbors.push_back(std::make_pair(x, i));
    }

    for (int i = x - 1; i < x + 2; ++i)
    {
        if (i < 0 || i >= cols || i == x)
            continue;

        if (grid[y][i] != '.')
            continue;

        neighbors.push_back(std::make_pair(i, y));
    }

    return neighbors;
}

bool find_path(Grid_t &grid, Visited_t &visited, std::size_t &stack_counter, const int x,
               const int y)
{
    auto cell = grid[y][x];
    const auto c2s = coord_to_string(x, y);
    visited.insert(c2s);
    ++stack_counter;

    if (x == 0)
        --stack_counter; // don't count the first cell.

    if (x >= grid[0].size() - 1)
    {
        return true;
    }

    const auto neighbors = get_neighbors(grid, x, y);
    for (const auto &neighbor : neighbors)
    {
        const auto [nx, ny] = neighbor;

        if (visited.find(coord_to_string(nx, ny)) != visited.end())
            continue;

        const auto r = find_path(grid, visited, stack_counter, nx, ny);
        if (r)
            return r;
    }

    stack_counter = std::max(std::size_t{0}, stack_counter - 1);
    return false;
}

std::size_t calculate_steps(Grid_t &grid)
{
    std::vector<std::size_t> step_vec{0};

    for (std::size_t y = 0; y < grid.size(); ++y)
    {
        auto &row = grid[y];
        if (row[0] != '.')
            continue;

        Visited_t visited;
        std::size_t stack_counter = 0;
        if (find_path(grid, visited, stack_counter, 0, y))
            step_vec.push_back(stack_counter);
    }

    /*
    for(const auto& s : step_vec)
    {
        std::cout << s << " ";
    }
    puts("");
    */

    return *std::max_element(step_vec.begin(), step_vec.end());
}

int main()
{
    auto rooms = create_rooms(room_input);

    // Create the first recursive expansion grid
    auto grid = deploy(rooms, rooms["T"], DEPLOY_MODE::RECURSIVE);
    print_grid(grid);
    puts("");

    // Take the first recursive expansion grid and expand that into the mundane graph/grid
    auto grid2 = deploy_grid(grid, rooms, DEPLOY_MODE::MUNDANE);
    print_grid(grid2);
    puts("");
    std::cout << calculate_steps(grid2) << "\n";

    return 0;
}
