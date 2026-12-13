#include <iostream>
#include <sstream>
#include <vector>

#include <cassert>

static const std::string parameters = "Seed: abcde\n"
                                      "Password start: 60\n"
                                      "Password length: 8\n";

struct Parameters
{
    friend std::ostream &operator<<(std::ostream &stream, const Parameters &p);
    std::string seed;
    std::size_t start;
    std::size_t length;
};

std::ostream &operator<<(std::ostream &stream, const Parameters &p)
{
    stream << "'" << p.seed << "' '" << p.start << "' -> '" << p.length << "'";
    return stream;
}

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

Parameters parse_parameters(const std::string &params)
{
    Parameters p;
    const auto splits = split_string(params, '\n');
    for (const auto &split : splits)
    {
        if (split.find("Seed:") != std::string::npos)
        {
            p.seed = split_string(split, ':').back();
            p.seed = p.seed.substr(p.seed.find(' ') + 1);
        }
        else if (split.find("Password start:") != std::string::npos)
        {
            p.start = std::stoi(split_string(split, ':').back());
        }
        else if (split.find("Password length:") != std::string::npos)
        {
            p.length = std::stoi(split_string(split, ':').back());
        }
    }
    return p;
}

std::string password_generate_help(const Parameters &parameters, std::string mstr, const int N)
{
    if (mstr.size() >= parameters.start + parameters.length)
        return mstr;
    const auto mstr2 = mstr.substr(N - 1, N);
    return password_generate_help(parameters, mstr + std::string(mstr2.rbegin(), mstr2.rend()),
                                  N + 1);
}

inline std::string password_generate(const Parameters &p)
{
    return password_generate_help(p, p.seed, 1);
}

inline std::string print_password(const Parameters &parameters, const std::string &mstr)
{
    const int start = parameters.start - 1;
    const int end = parameters.length;
    return mstr.substr(start, end);
}

int main()
{
    Parameters p = parse_parameters(parameters);
    const auto pass = password_generate(p);
    assert(print_password(p, pass) == "dceacbed");
    return 0;
}
