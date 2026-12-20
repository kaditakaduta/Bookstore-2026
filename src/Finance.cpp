// Finance.cpp: 财务

#include "Finance.h"
#include <iostream>

namespace std
{
    std::string to_string(const Money &rhs)
    {
        std::string s;
        // 高位补 0
        if (rhs.value_ < 100)
        {
            s += "0.";
        }
        else
        {
            s += std::to_string(rhs.value_ / 100) + ".";
        }
        if (rhs.value_ % 100 < 10)
        {
            s += "0";
        }
        s += std::to_string(rhs.value_ % 100);
        return s;
    }
}

// 输出。
std::ostream &operator<<(std::ostream &os, const Money &rhs)
{
    os << std::to_string(rhs);
    return os;
}

// 字符串初始化。
Money::Money(const std::string &str)
{
    // 检查钱的长度和字符集。
    expect(str.size()).le(13);
    expect(str).toBeConsistedOf("0123456789.");
    try
    {
        auto i = str.find('.');
        if (i == str.npos)
        {
            value_ = std::stoull(str) * 100;
        }
        else
        {
            value_ = std::stoull(str.substr(0, i)) * 100;
            if (str.size() == i + 2 && str[i + 1] != '.')
            {
                value_ += std::stoull(str.substr(i + 1, 1)) * 10;
            }
            else if (str.size() == i + 3 && str[i + 1] != '.' && str[i + 2] != '.')
            {
                value_ += std::stoull(str.substr(i + 1, 2));
            }
            else
            {
                throw std::exception();
            }
        }
    }
    catch (...)
    {
        throw BookstoreError("Money: Invalid money.");
    }
}

Money Money::operator*(unsigned long long rhs)
{
    if (value_ > INT64_MAX / rhs)
    {
        abort();
    }
    Money res = (*this);
    res.value_ *= rhs;
    return res;
}

Money &Money::operator+=(Money rhs)
{
    if (value_ > INT64_MAX - rhs.value_)
    {
        abort();
    }
    value_ += rhs.value_;
    return (*this);
}

Money Money::operator+(Money rhs)
{
    Money res = (*this);
    res += rhs;
    return res;
}

Money Money::operator-(Money rhs)
{
    Money res = (*this);
    if (res.value_ < rhs.value_)
    {
        throw BookstoreError("Money: minus causing money negative.");
    }
    res.value_ -= rhs.value_;
    return res;
}

FinanceRec::FinanceRec() : finance_rec_("finncrec.dat")
{
    // 从 count 对应的条目中取出计数器。
    auto reccnt = finance_rec_.Find("count");
    if (reccnt.empty())
    {
        finance_rec_.Insert("0", std::make_pair(Money("0"), Money("0")));
        cnt_ = 0;
    }
    else
    {
        cnt_ = static_cast<unsigned long long>(reccnt[0].first) / 100;
    }
}

FinanceRec::~FinanceRec()
{
    // 写入计数器。
    auto reccnt = finance_rec_.Find("count");
    if (!reccnt.empty())
    {
        finance_rec_.Delete("count", reccnt[0]);
    }
    finance_rec_.Insert("count", std::make_pair(Money(std::to_string(cnt_).c_str()), Money()));
}

void FinanceRec::Spend(const Money &money_spent)
{
    auto now = finance_rec_.Find(std::to_string(cnt_).c_str())[0];
    ++cnt_;
    finance_rec_.Insert(std::to_string(cnt_).c_str(), std::make_pair(now.first, now.second + money_spent));
}

void FinanceRec::Earn(const Money &money_earned)
{
    auto now = finance_rec_.Find(std::to_string(cnt_).c_str())[0];
    ++cnt_;
    finance_rec_.Insert(std::to_string(cnt_).c_str(), std::make_pair(now.first + money_earned, now.second));
}

void FinanceRec::Check(std::optional<long long> count)
{
    if (!count.has_value())
    {
        auto now = finance_rec_.Find(std::to_string(cnt_).c_str())[0];
        std::cout << "+ " << now.first << " - " << now.second << "\n";
        return;
    }
    if (count.value() == 0)
    {
        std::cout << "\n";
    }
    else if (count.value() > cnt_)
    {
        throw BookstoreError("FinanceLog: no so many trades.");
    }
    else
    {
        auto his = finance_rec_.Find(std::to_string(cnt_ - count.value()).c_str())[0];
        auto now = finance_rec_.Find(std::to_string(cnt_).c_str())[0];
        std::cout << "+ " << now.first - his.first << " - " << now.second - his.second << "\n";
    }
}
