#include <iostream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <vector>

static std::string room_input = 
"Room \"T\":\n"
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
"##.##\n"
;

struct Room
{
    Room() = default;
    Room(
        const std::string& _id,
        const std::vector<std::string>& _rec_grid,
        const std::vector<std::string>& _mund_grid) :
    id(_id), recursive_grid(_rec_grid), mundane_grid(_mund_grid)
    {
    }

    friend std::ostream& operator<<(std::ostream& stream, const Room& other_room);
    std::string id;
    std::vector<std::string> recursive_grid;
    std::vector<std::string> mundane_grid;
};

std::ostream& operator<<(std::ostream& stream, const Room& other_room)
{
    stream << other_room.id << ":\n";
    for(const auto& row : other_room.recursive_grid)
    {
        stream << row << "\n";
    }
    stream << "\n";
    for(const auto& row : other_room.mundane_grid)
    {
        stream << row << "\n";
    }
    return stream;
}

// Split a string based on a character delimiter and return a list of strings split around that delimiter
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
std::vector<Room> create_rooms(const std::string& input)
{
    std::vector<Room> rooms;
    std::unordered_set<std::string> room_ids;
    Room r;
    const auto splits = split_string(input,'\n');
    int newline_count = 0;
    for(auto it = splits.begin(); it < splits.end(); ++it)
    {
        std::string holder = *it;
        if (newline_count == 4)
        {
            newline_count = 0;
            rooms.push_back(std::move(r));
            room_ids.insert(r.id);
        }

        if (it->find("Room") != std::string::npos)
        {
            const std::string room_str = holder;
            const auto first_quot = room_str.find("\"");
            const auto second_quot = room_str.find("\"",first_quot + 1);
            const auto room_id = room_str.substr(first_quot + 1, (second_quot - first_quot) - 1);
            r.id = room_id;
        }
        else if(it->find("#") != std::string::npos || it->find(".") != std::string::npos)
        {
            // parse it as a mundane grid
            while(holder.find("#") != std::string::npos || holder.find(".") != std::string::npos)
            {
                holder = *it;
                r.mundane_grid.push_back(std::move(holder));
                if (!holder.empty())
                    ++it;
            }
        }
        else if(it->empty())
        {
            ++newline_count;
        }
        else
        {
            // parse it as a recursive grid
            while(!holder.empty())
            {
                holder = *it;
                r.recursive_grid.push_back(std::move(holder));
                if (!holder.empty())
                    ++it;
            }
        }
    }

    if (room_ids.find(r.id) == room_ids.end())
    {
        rooms.push_back(std::move(r));
        room_ids.insert(r.id);
    }

    return rooms;
}

// Take the contents of a vector-of-strings and flatten those into a single string.
std::string flatten(const std::vector<std::string>& xvector)
{
    std::string contents;
    for(const auto& mstr : xvector)
    {
        contents += mstr;
    }
    return contents;
}

// replace occurrences of 't' in 'mstr' with the contents of 'mstr2'
std::string replace(std::string mstr, const std::string& mstr2, const char t)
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

int main()
{
    const auto rooms = create_rooms(room_input);
    std::cout << rooms.size() << " rooms:\n";
    for(const auto& r : rooms)
    {
        std::cout << r << "\n";
    }
    return 0;
}
