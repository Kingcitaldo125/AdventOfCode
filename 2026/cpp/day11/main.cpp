#include <algorithm>
#include <iostream>
#include <optional>
#include <sstream>
#include <vector>

#include <cassert>

static std::string program_input = "acc = acc + 48 if acc < 460\n"    // 2026
                                   "acc = 1538 - acc\n"               // -488
                                   "acc = 2109 - acc if acc > 1055\n" // -488
                                   "acc = acc + 513\n"                // 25
                                   "acc = acc + -8 if acc > 1554\n"
                                   "acc = 3937 - acc\n"
                                   "acc = 4773 - acc if acc > 2385\n"
                                   "acc = acc + 1 if acc > 2380\n"
                                   "acc = 4765 - acc if acc < 2382\n"
                                   "acc = acc + -1 if acc < 2384\n"
                                   "acc = 4769 - acc if acc < 2385\n"
                                   "acc = acc + -359\n";

enum class OPERAND
{
    PLUS = 1,
    MINUS,
    LESS_THAN,
    GREATER_THAN,
};

enum class PRECEDENCE
{
    BEFORE = 1, // acc +- 1234
    AFTER,      // 1234 +- acc
};

struct Condition
{
    Condition() : value(0)
    {
    }
    OPERAND op;
    long value;
};

struct Instruction
{
    Instruction() = default;
    OPERAND op;
    PRECEDENCE prec;
    long value;
    std::optional<Condition> condition;
};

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

std::vector<Instruction> parse_program_input(const std::string &input)
{
    std::vector<Instruction> instructions;
    const auto lines = split_string(input, '\n');
    for (const auto &ln : lines)
    {
        const auto ln2 = split_string(ln, '=').back();
        const auto has_plus = ln2.find("+");
        const auto has_minus = ln2.find("-");
        const auto has_if = ln2.find("if");

        // std::cout << "ln2: " << ln2 << '\n';

        Instruction ins;
        if (has_if != std::string::npos)
        {
            if (has_plus != std::string::npos)
            {
                const auto ins_parts = split_string(ln2, '+');
                const auto &p1 = ins_parts.front();
                const auto &p2 = ins_parts.back();
                // std::cout << "+p1: " << p1 << "\n";
                // std::cout << "+p2: " << p2 << "\n";
                if (p1.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::BEFORE;
                    ins.value = std::stol(ln2.substr(has_plus + 1, has_if));
                }
                else if (p2.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::AFTER;
                    ins.value = std::stol(ln2.substr(0, has_plus));
                }

                ins.op = OPERAND::PLUS;
            }
            else if (has_minus != std::string::npos)
            {
                const auto ins_parts = split_string(ln2, '-');
                const auto &p1 = ins_parts.front();
                const auto &p2 = ins_parts.back();
                // std::cout << "-p1: " << p1 << "\n";
                // std::cout << "-p2: " << p2 << "\n";
                if (p1.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::BEFORE;
                    ins.value = std::stol(ln2.substr(has_minus + 1, has_if));
                }
                else if (p2.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::AFTER;
                    ins.value = std::stol(ln2.substr(0, has_minus));
                }
                ins.op = OPERAND::MINUS;
            }

            const auto condition = ln2.substr(has_if + 3, ln2.size());
            const auto has_lt = condition.find("<");
            const auto has_gt = condition.find(">");
            if (has_lt != std::string::npos)
            {
                const auto cparts = split_string(condition, '<');
                const std::size_t val = std::stol(cparts.back());
                auto cond = Condition();
                cond.op = OPERAND::LESS_THAN;
                cond.value = val;
                ins.condition = cond;
            }
            else if (has_gt != std::string::npos)
            {
                const auto cparts = split_string(condition, '>');
                const std::size_t val = std::stol(cparts.back());
                auto cond = Condition();
                cond.op = OPERAND::GREATER_THAN;
                cond.value = val;
                ins.condition = cond;
            }
        }
        else
        {
            if (has_plus != std::string::npos)
            {
                const auto ins_parts = split_string(ln2, '+');
                const auto &p1 = ins_parts.front();
                const auto &p2 = ins_parts.back();
                // std::cout << "++p1: " << p1 << "\n";
                // std::cout << "++p2: " << p2 << "\n";
                if (p1.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::BEFORE;
                    ins.value = std::stol(ln2.substr(has_plus + 1, ln2.size()));
                }
                else if (p2.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::AFTER;
                    ins.value = std::stol(ln2.substr(0, has_plus));
                }
                ins.op = OPERAND::PLUS;
            }
            else if (has_minus != std::string::npos)
            {
                const auto ins_parts = split_string(ln2, '-');
                const auto &p1 = ins_parts.front();
                const auto &p2 = ins_parts.back();
                // std::cout << "--p1: " << p1 << "\n";
                // std::cout << "--p2: " << p2 << "\n";
                if (p1.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::BEFORE;
                    ins.value = std::stol(ln2.substr(has_minus + 1, ln2.size()));
                }
                else if (p2.find("acc") != std::string::npos)
                {
                    ins.prec = PRECEDENCE::AFTER;
                    ins.value = std::stol(ln2.substr(0, has_minus));
                }
                ins.op = OPERAND::MINUS;
            }

            ins.condition = std::nullopt;
        }

        instructions.push_back(std::move(ins));
    }

    return instructions;
}

template <std::size_t N> long compute(const std::vector<Instruction> &instructions)
{
    long result = N;
    for (const auto &instruction : instructions)
    {
        const auto operand = instruction.op;
        const auto ins_value = instruction.value;
        if (auto cond = instruction.condition)
        {
            const auto condition = *cond;
            const long cond_val = condition.value;
            switch (condition.op)
            {
            case OPERAND::LESS_THAN:
            {
                if (result >= cond_val)
                {
                    continue;
                }
                break;
            }
            case OPERAND::GREATER_THAN:
            {
                if (result <= cond_val)
                {
                    continue;
                }
                break;
            }
            }
        }

        int dir = 0; // 0 == before; 1 == after
        const auto precedence = instruction.prec;
        switch (precedence)
        {
        case PRECEDENCE::BEFORE:
        {
            dir = 0;
            break;
        }
        case PRECEDENCE::AFTER:
        {
            dir = 1;
            break;
        }
        }

        switch (operand)
        {
        case OPERAND::PLUS:
        {
            result = dir == 0 ? result + ins_value : ins_value + result;
            break;
        }
        case OPERAND::MINUS:
        {
            result = dir == 0 ? result - ins_value : ins_value - result;
            break;
        }
        }
    }

    return result;
}

int main()
{
    const auto instructions = parse_program_input(program_input);
    const auto res = compute<2026>(instructions);
    assert(res == 3545);
    return 0;
}
