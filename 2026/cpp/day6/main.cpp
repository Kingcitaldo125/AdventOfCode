#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

#include <cassert>

using graph_t = std::unordered_map<int, std::vector<int>>;

static const std::string input = "7-8\n"
                                 "6-9,8\n"
                                 "1-4,6\n"
                                 "5-7,6,2\n"
                                 "9-2,4\n"
                                 "3-1\n"
                                 "8-3\n";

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

graph_t make_graph(const std::vector<std::string> &lines)
{
    graph_t graph;
    for (const auto &ln : lines)
    {
        // Unpack the line into the node and its connections
        const auto parts = split_string(ln, '-');
        const auto node = std::stoi(parts.front());
        const auto conections = parts.back();

        // Unpack the connections, comma by comma
        const auto connection_items = split_string(conections, ',');
        for (const auto &conn : connection_items)
        {
            // Create the connections.
            const int conn_int = std::stoi(conn);

            // Create undirected graph
            graph[node].push_back(conn_int);
            graph[conn_int].push_back(node);
        }
    }
    return graph;
}

// Locate the node in the middle of the square-shaped graph.
template <std::size_t T> int find_middle_node(const graph_t &graph)
{
    for (const auto &node : graph)
    {
        const auto [n, conns] = node;
        if (conns.size() == T)
            return n;
    }
    return -1;
}

int main()
{
    auto graph = make_graph(split_string(input, '\n'));
    assert(find_middle_node<4>(graph) == 6);
    return 0;
}
