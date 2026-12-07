#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

static const std::string input = "57\n"
                                 "57\n"
                                 "55\n"
                                 "57\n"
                                 "76\n"
                                 "78\n"
                                 "57\n"
                                 "45\n"
                                 "43\n"
                                 "78\n"
                                 "43\n"
                                 "76\n"
                                 "43\n"
                                 "78\n"
                                 "57\n"
                                 "45\n"
                                 "57\n"
                                 "76\n"
                                 "43\n"
                                 "43\n"
                                 "76\n";

// Comparator making sure we sort std::map keys using a 'strictly-greater' than comparator
struct Comparator
{
    bool operator()(int i, int j) const
    {
        return i >= j;
    }
};

inline void write_contents(const std::string &filename)
{
    // Writes file contents.
    // Not necessary if the puzzle input is already in a file.
    std::ofstream off(filename, std::ios::out);
    off << input;
    off.flush();
}

inline std::vector<int> read_file(const std::string &filename)
{
    // Read the contents from a given file into a vector of ints.
    std::vector<int> ids;
    std::ifstream iff(filename, std::ios::in);
    std::string holder;
    while (iff >> holder)
    {
        ids.push_back(std::stoi(holder));
    }
    return ids;
}

template <std::size_t MAG> std::vector<int> retrieve_common_ids(const std::vector<int> &ids)
{
    // Use two RB BST trees to store occurrances and the values they map to.
    // The second one will be used to sort those occurrances and then map the occurrance to an
    // input.
    std::map<int, int> contents;
    std::map<int, int, Comparator> contents_rev;

    for (const auto &id : ids)
    {
        ++contents[id];
    }

    for (const auto &kvp : contents)
    {
        const auto [k, v] = kvp;
        contents_rev[v] = k;
    }

    // Determine the 'MAG' most common elements.
    std::size_t idx_ctr = 0;
    std::vector<int> items(MAG);
    for (const auto &kvp : contents_rev)
    {
        if (idx_ctr > MAG - 1)
            break;
        const auto [k, v] = kvp;
        items[idx_ctr] = v;
        ++idx_ctr;
    }

    return items;
}

template <std::size_t MAG> inline long calculate_prod(const std::vector<int> &items)
{
    // Calculate the product of the 'MAG' most common elements.
    long p = 1;
    std::size_t idx_ctr = 0;
    for (const auto &i : items)
    {
        if (idx_ctr > MAG - 1)
            break;
        p = p * i;
        ++idx_ctr;
    }
    return p;
}

int main()
{
    constexpr int N_ELEMENTS = 3;

    // Write statically scoped string to file.
    // Not necessary when puzzle input is already in a file.
    std::string filename = "contents.txt";
    write_contents(filename);

    const auto contents = read_file(filename);
    const auto common_elems = retrieve_common_ids<N_ELEMENTS>(contents);
    std::cout << calculate_prod<N_ELEMENTS>(common_elems) << "\n";
    return 0;
}
