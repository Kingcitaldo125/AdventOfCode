#include <iostream>
#include <vector>

#include <cassert>

#define TREE_SYMBOL '#'

using matx_t = std::vector<std::string>;

struct Tree
{
    Tree() : dist(-1), direction('_')
    {
    }
    Tree(const std::size_t dst, const char dir) : dist(dst), direction(dir)
    {
    }
    std::size_t dist;
    char direction;
};

std::size_t locate_trees(const matx_t &matx, const std::vector<Tree> &right_trees,
                         const std::vector<Tree> &down_trees, const std::size_t row,
                         const std::size_t col)
{
    std::size_t ltrees = 0;
    for (std::size_t rt_it = 0; rt_it < right_trees.size(); ++rt_it)
    {
        for (std::size_t dt_it = 0; dt_it < down_trees.size(); ++dt_it)
        {
            const auto right_tree = right_trees[rt_it];
            const auto down_tree = down_trees[dt_it];

            if (right_tree.dist != down_tree.dist)
                continue;

            // We found a pair of trees with matching right-down distances.
            // Is there a third tree?
            const auto dist = right_tree.dist;
            if (matx[row + dist][col + dist] != TREE_SYMBOL)
                continue;

            // There's a third tree -- increment the number of trees.
            ++ltrees;
        }
    }
    return ltrees;
}

std::size_t count_squares(const matx_t &matx)
{
    std::size_t count = 0;

    if (matx.size() != matx[0].size())
        return count;

    for (std::size_t row = 0; row < matx.size(); ++row)
    {
        for (std::size_t col = 0; col < matx[0].size(); ++col)
        {
            if (matx[row][col] != TREE_SYMBOL)
                continue;

            std::vector<Tree> right_trees;
            std::vector<Tree> down_trees;
            for (std::size_t right_idx = col + 1; right_idx < matx[0].size(); ++right_idx)
            {
                if (matx[row][right_idx] == TREE_SYMBOL)
                {
                    right_trees.push_back({right_idx - col, 'r'});
                }
            }
            for (std::size_t below_idx = row + 1; below_idx < matx.size(); ++below_idx)
            {
                if (matx[below_idx][col] == TREE_SYMBOL)
                {
                    down_trees.push_back({below_idx - row, 'd'});
                }
            }

            count += locate_trees(matx, right_trees, down_trees, row, col);
        }
    }

    return count;
}

int main()
{
    matx_t matx{
        "#.#.#", ".....", "#.#.#", ".....", "#.#.#",
    };
    const auto res = count_squares(matx);
    assert(res == 5);
    return 0;
}
