#include <iostream>
#include <string>
#include <vector>

std::string flatten(const std::vector<std::string>& xvector)
{
    std::string contents;
    for(const auto& mstr : xvector)
    {
        contents += mstr;
    }
    return contents;
}

std::string replace(std::string mstr, const std::string& mstr2, const char t)
{
    //std::cout << "mstr: " << mstr << "\n";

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
    std::vector<std::string> Tgrid
    {
        "92tt",
        "2929",
        "TTt2",
        "ttt2",
    };

    std::vector<std::string> tgrid
    {
        "t9",
        "9t",
    };

    const auto fl1 = flatten(Tgrid);
    const auto fl2 = flatten(tgrid);
    //std::string item = "ttt2";
    //item = replace(item,fl2,'t');
    //std::cout << "item: " << item << "\n";
    //return 0;
    for(auto& item : Tgrid)
    {
        item = replace(item, fl2, 't');
        //std::cout << "item: " << item << "\n";
    }

    /*
    */
    for(const auto& row : Tgrid)
    {
        std::cout << row << "\n";
    }
    return 0;
}
