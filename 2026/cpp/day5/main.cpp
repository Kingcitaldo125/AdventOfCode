#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <unordered_set>
#include <vector>

#include <cassert>

using combos_t = std::vector<std::string>;
using comboset_t = std::unordered_set<std::string>;

static std::string VALUE;

struct Button
{
    Button() = delete;
    Button(const std::string &a, const std::string &b) : _A(a), _B(b)
    {
    }
    virtual std::string ToString() const = 0;
    std::string _A;
    std::string _B;
};

struct Number : public Button
{
    Number(const std::string &a) : Button(a, "")
    {
    }
    std::string ToString() const
    {
        return std::string("[") + _A + std::string("]");
    }
};

struct Mul : public Button
{
    Mul(const std::string &a) : Button(a, "")
    {
    }
    std::string ToString() const
    {
        return std::string("[*") + _A + std::string("]");
    }
};

struct Div : public Button
{
    Div(const std::string &a) : Button(a, "")
    {
    }
    std::string ToString() const
    {
        return std::string("[/") + _A + std::string("]");
    }
};

struct Convert : public Button
{
    Convert(const std::string &a, const std::string &b) : Button(a, b)
    {
    }
    std::string ToString() const
    {
        return std::string("[") + _A + std::string("->") + _B + std::string("]");
    }
};

struct Oct : public Button
{
    Oct() : Button("", "")
    {
    }
    std::string ToString() const
    {
        return "[oct]";
    }
};

struct Backspace : public Button
{
    Backspace() : Button("", "")
    {
    }
    std::string ToString() const
    {
        return "[bksp]";
    }
};

template <typename T> inline std::string ntostr(const T &t)
{
    return std::to_string(t);
}

template <typename T> inline T strtodec(const std::string &mstr)
{
    return std::stoi(mstr);
}

inline std::string strtooct(const std::string &mstr)
{
    std::stringstream ss;
    ss << std::oct << std::stol(mstr);
    return ss.str();
}

inline std::string replace(std::string mstr, const char a, const char b)
{
    std::replace_if(mstr.begin(), mstr.end(), [&](const char c) { return c == a; }, b);
    return mstr;
}

inline std::string backspace(std::string mstr)
{
    if (mstr.empty())
        return mstr;
    return std::string(mstr.begin(), mstr.end() - 1);
}

void unique_insert(combos_t &combos, comboset_t &mset, const std::string &mstr)
{
    const auto [_, inserted] = mset.insert(mstr);
    if (!inserted)
        return;

    combos.push_back(mstr);
}

void gen_combos(combos_t &combos, comboset_t &mset, const std::vector<Button *> &refvec,
                std::string mstr, const std::size_t index, const std::size_t limit)
{
    if (index >= limit)
    {
        unique_insert(combos, mset, mstr);
        return;
    }

    for (const auto &command : refvec)
    {
        mstr += command->ToString();
        gen_combos(combos, mset, refvec, mstr, index + 1, limit);
    }
}

long evaluate_command(Button *btn)
{
    if (btn == nullptr)
        return -1;

    const auto command = btn->ToString();
    // std::cout << "COMMAND: " << command << "\n";
    if (auto p = dynamic_cast<Number *>(btn))
    {
        auto nval = command;
        nval = nval.substr(nval.find('[') + 1, nval.size());
        nval = nval.substr(0, nval.find(']'));
        VALUE += nval;
        return 0;
    }
    else if (auto p = dynamic_cast<Mul *>(btn))
    {
        const auto mulv = std::stol(command.substr(command.find('*') + 1, command.find(']')));
        const long prod = std::stol(VALUE) * mulv;
        VALUE = std::to_string(prod);
        return 0;
    }
    else if (auto p = dynamic_cast<Div *>(btn))
    {
        const auto divisor = std::stol(command.substr(command.find('/') + 1, command.find(']')));
        const auto quot = std::stol(VALUE) / divisor;
        VALUE = std::to_string(quot);
        return 0;
    }
    else if (auto p = dynamic_cast<Convert *>(btn))
    {
        const long A = std::stol(command.substr(command.find('[') + 1, command.find('-')));
        const long B = std::stol(command.substr(command.find('>') + 1, command.find(']')));
        VALUE = replace(VALUE, std::to_string(A).front(), std::to_string(B).front());
        return 0;
    }
    else if (auto p = dynamic_cast<Oct *>(btn))
    {
        VALUE = strtooct(VALUE);
        return 0;
    }
    else if (auto p = dynamic_cast<Backspace *>(btn))
    {
        // std::cout << "VALUE: " << VALUE << "\n";
        VALUE = backspace(VALUE);
        return 0;
    }
    return -1;
}

int evaluate_commands(const std::vector<std::shared_ptr<Button>> &btns)
{
    int rc = 0;
    for (std::size_t idx = 0; idx < btns.size(); ++idx)
    {
        rc |= evaluate_command(btns[idx].get());
    }
    return rc;
}

long get_commands_sum(const std::vector<std::vector<std::shared_ptr<Button>>> &cmd_matx)
{
    long sum = 0;
    for (const auto &command_row : cmd_matx)
    {
        VALUE = "";
        evaluate_commands(command_row);
        // std::cout << "VALUE: " << VALUE << "\n";
        sum += std::stol(VALUE);
    }
    return sum;
}

int main()
{
    std::vector<std::vector<std::shared_ptr<Button>>> buttons{
        //[9][oct][bksp]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
            std::make_shared<Backspace>(),
        },
        //[9][/2][/2]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Div>("2"),
            std::make_shared<Div>("2"),
        },
        //[9][/2]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Div>("2"),
        },
        //[9][oct][/2]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
            std::make_shared<Div>("2"),
        },
        //[9][*9][bksp]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Backspace>(),
        },
        //[9]
        {
            std::make_shared<Number>("9"),
        },
        //[9][oct]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
        },
        //[9][oct][oct]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
            std::make_shared<Oct>(),
        },
        //[9][/2][*9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Div>("2"),
            std::make_shared<Mul>("9"),
        },
        //[9][*9][/2]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Div>("2"),
        },
        //[9][9][/2]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
            std::make_shared<Div>("2"),
        },
        //[9][*9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
        },
        //[9][*9][1-9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Convert>("1", "9"),
        },
        //[9][9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
        },
        //[9][oct][9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
            std::make_shared<Number>("9"),
        },
        //[9][*9][oct]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Oct>(),
        },
        //[9][9][oct]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
            std::make_shared<Oct>(),
        },
        //[9][*9][*9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Mul>("9"),
        },
        //[9][*9][9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
            std::make_shared<Number>("9"),
        },
        //[9][9][*9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
            std::make_shared<Mul>("9"),
        },
        //[9][9][9]
        {
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
            std::make_shared<Number>("9"),
        },
    };
    assert(get_commands_sum(buttons) == 4268);
    return 0;
}
