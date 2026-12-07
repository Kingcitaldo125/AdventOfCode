#include <algorithm>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

#include <cassert>

struct Coord
{
    Coord() : x(0), y(0), shovel(false)
    {
    }
    Coord(const int _x, const int _y, const bool _shovel) : x(_x), y(_y), shovel(_shovel)
    {
    }
    friend std::ostream &operator<<(std::ostream &stream, const Coord &c);
    int x;
    int y;
    bool shovel;
};

std::ostream &operator<<(std::ostream &stream, const Coord &c)
{
    stream << c.x << "," << c.y << " : " << (c.shovel ? "shovel" : "");
    return stream;
}

static const std::string input = "A is at 10606,13707\n"
                                 "B is +17,-161 from A\n"
                                 "C is -91,+60 from D\n"
                                 "E is at 10379,13888\n"
                                 "G is +0,-0 from H\n"
                                 "SHOVEL is between F and C\n"
                                 "F is at 9960,13817\n"
                                 "D is between E and B\n";

// Split string based on a single-character delimiter
std::vector<std::string> split_string(const std::string &mstr, const char delim)
{
    std::vector<std::string> splits;
    std::stringstream ss(mstr);
    std::string holder(mstr);
    while (std::getline(ss, holder, delim))
    {
        splits.push_back(std::move(holder));
    }
    return splits;
}

int process_input(std::unordered_map<std::string, Coord> &xcoords, const std::string &mstr)
{
    const auto item = std::string(1, mstr.front());
    if (xcoords.find(item) != xcoords.end())
        return 0;

    const bool has_shovel = mstr.find("SHOVEL") != std::string::npos;
    if (mstr.find("at") != std::string::npos)
    {
        const std::string at_sub = "at ";
        const auto coords = mstr.substr(mstr.find(at_sub) + at_sub.size(), mstr.size());
        const auto splits = split_string(coords, ',');
        const int x = std::stoi(splits.front());
        const int y = std::stoi(splits.back());

        if (has_shovel)
        {
            xcoords["SHOVEL"] = Coord(x, y, has_shovel);
        }
        else
        {
            xcoords[item] = Coord(x, y, has_shovel);
        }
    }
    else if (mstr.find("from") != std::string::npos)
    {
        const std::string is_sub = "is ";
        const std::string from_sub = " from";
        const auto coords = mstr.substr(mstr.find(is_sub) + is_sub.size(), mstr.find(from_sub));
        const auto dest = mstr.substr(mstr.find(from_sub) + from_sub.size() + 1, mstr.size());

        if (xcoords.find(dest) == xcoords.end())
        {
            return 1;
        }

        const auto splits = split_string(coords, ',');
        const int cx = std::stoi(splits.front());
        const int cy = std::stoi(splits.back());
        const int x = cx + xcoords[dest].x;
        const int y = cy + xcoords[dest].y;

        if (has_shovel)
        {
            xcoords["SHOVEL"] = Coord(x, y, has_shovel);
        }
        else
        {
            xcoords[item] = Coord(x, y, has_shovel);
        }
    }
    else if (mstr.find("between") != std::string::npos)
    {
        const std::string between_sub = "between ";
        const auto endpoints =
            mstr.substr(mstr.find(between_sub) + between_sub.size(), mstr.size());
        const auto epoints = split_string(endpoints, ' ');
        const auto e1 = epoints.front();
        const auto e2 = epoints.back();

        if (xcoords.find(e1) == xcoords.end() || xcoords.find(e2) == xcoords.end())
        {
            return 1;
        }

        const int x = (xcoords[e1].x + xcoords[e2].x) / 2;
        const int y = (xcoords[e1].y + xcoords[e2].y) / 2;

        if (has_shovel)
        {
            xcoords["SHOVEL"] = Coord(x, y, has_shovel);
        }
        else
        {
            xcoords[item] = Coord(x, y, has_shovel);
        }
    }
    return 0;
}

Coord find_shovel_location()
{
    std::unordered_map<std::string, Coord> xcoords;
    // insert nodes that belong to a different graph/set
    xcoords["G"];
    xcoords["H"];
    auto inputs = split_string(input, '\n');
    std::sort(inputs.begin(), inputs.end(), [](const auto first, const auto second)
              { return first.find("between") >= second.find("between"); });

    int rc = 1;
    while (rc)
    {
        rc = 0;
        for (const auto &inp : inputs)
        {
            rc |= process_input(xcoords, inp);
        }
    }

    return xcoords["SHOVEL"];
}

int main()
{
    const auto shovel_location = find_shovel_location();
    assert(shovel_location.x == 10185);
    assert(shovel_location.y == 13797);
    return 0;
}
