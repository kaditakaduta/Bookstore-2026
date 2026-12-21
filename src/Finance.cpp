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
    if (finance_rec_.empty())
    {
        finance_rec_.push_back(std::make_pair(Money(), Money()));
    }
}

FinanceRec::~FinanceRec() {}

void FinanceRec::Spend(const Money &money_spent)
{
    auto &now = finance_rec_.back();
    finance_rec_.push_back(std::make_pair(now.first, now.second + money_spent));
}

void FinanceRec::Earn(const Money &money_earned)
{
    auto &now = finance_rec_.back();
    finance_rec_.push_back(std::make_pair(now.first + money_earned, now.second));
}

std::optional<std::pair<Money, Money>> FinanceRec::Check(std::optional<long long> count)
{
    if (!count.has_value())
    {
        auto now = finance_rec_.back();
        return std::make_pair(now.first, now.second);
    }
    if (count.value() == 0)
    {
        return std::nullopt;
    }
    else if (count.value() >= static_cast<long long>(finance_rec_.size()))
    {
        throw BookstoreError("FinanceLog: no so many trades.");
    }
    else
    {
        auto his = finance_rec_[finance_rec_.size() - 1 - count.value()];
        auto now = finance_rec_.back();
        return std::make_pair(now.first - his.first, now.second - his.second);
    }
}
