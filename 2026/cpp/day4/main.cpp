#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#define QMARK '?'

using combos_t = std::unordered_map<std::string, std::vector<std::string>>;
using comboset_t = std::unordered_set<std::string>;

static const std::string instructions = "roygbv";

inline bool has_chars(const std::string &mstr)
{
    auto it =
        std::find_if(mstr.begin(), mstr.end(), [](const char c) { return isalpha(c) == true; });
    return it != mstr.end();
}

int get_num_chars(const std::string &mstr)
{
    int count = 0;
    for (const auto &m : mstr)
    {
        if (isalpha(m))
            ++count;
    }
    return count;
}

bool is_repeating(const std::string &mstr)
{
    if (mstr.size() < 2)
        return true;

    const auto last_occ = mstr.find_last_of(mstr.front());
    const auto str_range = mstr.substr(last_occ, mstr.size());
    if (last_occ == std::string::npos)
        return false;

    for (std::size_t i = 0; i < std::min(str_range.size(), mstr.size()); ++i)
    {
        if (str_range[i] != mstr[i])
            return false;
    }
    return true;
}

std::size_t count_unique_chars(const std::string &mstr)
{
    comboset_t comboset;
    for (const auto &m : mstr)
    {
        comboset.insert(std::string(1, m));
    }
    return comboset.size();
}

int find_min_replacements(const std::string &mstr)
{
    if (mstr.empty())
        return 0;

    if (mstr.size() == 1)
        return 1;

    std::size_t maxint = mstr.size();
    std::size_t mback = mstr.find_first_of(mstr.back(), 1);
    for (std::size_t it = 0; it < mback; ++it)
    {
        const char ch = mstr[it];
        maxint = std::min(maxint, mstr.find_last_of(ch) - it);
    }
    return std::min(static_cast<int>(count_unique_chars(mstr)), static_cast<int>(maxint));
}

void unique_insert(combos_t &combos, comboset_t &mset, const std::string &ostr,
                   const std::string &mstr)
{
    if (!is_repeating(mstr))
        return;

    const auto [_, inserted] = mset.insert(mstr);
    if (!inserted)
        return;

    combos[ostr].push_back(mstr);
}

void gen_combos(combos_t &combos, comboset_t &mset, const std::string &ostr, std::string mstr,
                const std::size_t index)
{
    if (mstr.find(QMARK) == std::string::npos)
    {
        unique_insert(combos, mset, ostr, mstr);
        return;
    }

    if (index >= mstr.size())
    {
        unique_insert(combos, mset, ostr, mstr);
        return;
    }

    for (const auto &color_code : instructions)
    {
        const auto qm_idx = mstr.find(QMARK);
        mstr[qm_idx] = color_code;
        gen_combos(combos, mset, ostr, mstr, index + 1);
        mstr[qm_idx] = QMARK;
    }
}

std::size_t find_minimum_sum(const std::vector<std::string> &inp_vec)
{
    const auto count_qmarks = [](const std::string &mstr)
    {
        std::size_t count = 0;
        for (const auto &m : mstr)
        {
            if (m == QMARK)
                ++count;
        }
        return count;
    };

    combos_t combos;
    comboset_t mset;
    std::size_t msum = 0;

    for (const auto &inp : inp_vec)
    {
        if (get_num_chars(inp) < 2)
        {
            combos[inp].push_back("a");
            continue;
        }
        gen_combos(combos, mset, inp, inp, 0);
    }

    for (const auto &combopair : combos)
    {
        const auto [k, v] = combopair;
        std::size_t mr_count = 0;
        double mr_total = 0.;
        for (const auto &comb : v)
        {
            const auto qm_count = count_qmarks(k);
            if (qm_count == 0)
            {
                mr_count = find_min_replacements(comb);
                mr_total = 1;
                break;
            }
            else if (qm_count < 2)
            {
                mr_count = qm_count;
                mr_total = 1;
                break;
            }

            const auto min_reps = find_min_replacements(comb);
            if (min_reps == 0)
            {
                continue;
            }
            mr_count += min_reps;
            ++mr_total;
        }
        mr_count = mr_count / mr_total;
        std::cout << "count for '" << k << "': " << mr_count << "\n";
        msum += mr_count;
    }
    return msum;
}

int main()
{
    std::vector<std::string> inp_vec{
        "rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???",
    };

    std::cout << find_minimum_sum(inp_vec) << "\n";
    return 0;
}
