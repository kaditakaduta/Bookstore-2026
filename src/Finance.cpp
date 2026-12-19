// Finance.cpp: 财务

#include "Finance.h"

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
    std::wstring to_wstring(const Money &rhs)
    {
        std::wstring s;
        // 高位补 0
        if (rhs.value_ < 100)
        {
            s += L"0.";
        }
        else
        {
            s += std::to_wstring(rhs.value_ / 100) + L".";
        }
        if (rhs.value_ % 100 < 10)
        {
            s += L"0";
        }
        s += std::to_wstring(rhs.value_ % 100);
        return s;
    }
}

// 输出。
Myostream &operator<<(Myostream &os, const Money &rhs)
{
    os << ToString(rhs);
    return os;
}

// 字符串初始化。
Money::Money(const String &str)
{
    // 太长。
    if (str.size() > 13)
    {
        throw BookstoreError(_T("Money: Too long!"));
    }
    // 字符合法性
    for (auto &c : str)
    {
        if (!((_T('0') <= c && c <= _T('9') || c == _T('.'))))
        {
            throw BookstoreError(_T("Money: Invalid character."));
        }
    }
    try
    {
        auto i = str.find(_T('.'));
        if (i == str.npos)
        {
            value_ = std::stoull(str) * 100;
        }
        else
        {
            value_ = std::stoull(str.substr(0, i)) * 100;
            if (str.size() == i + 2 && str[i + 1] != _T('.'))
            {
                value_ += std::stoull(str.substr(i + 1, 1)) * 10;
            }
            else if (str.size() == i + 3 && str[i + 1] != _T('.') && str[i + 2] != _T('.'))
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
        throw BookstoreError(_T("Money: Invalid money."));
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
        throw BookstoreError(_T("Money: minus causing money negative."));
    }
    res.value_ -= rhs.value_;
    return res;
}

FinanceRec::FinanceRec() : finance_rec_(_T("finncrec.dat"))
{
    // 从 count 对应的条目中取出计数器。
    auto reccnt = finance_rec_.Find(_T("count"));
    if (reccnt.empty())
    {
        finance_rec_.Insert(_T("0"), std::make_pair(Money(_T("0")), Money(_T("0"))));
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
    auto reccnt = finance_rec_.Find(_T("count"));
    if (!reccnt.empty())
    {
        finance_rec_.Delete(_T("count"), reccnt[0]);
    }
    finance_rec_.Insert(_T("count"), std::make_pair(Money(ToString(cnt_).c_str()), Money()));
}

void FinanceRec::Spend(const Money &money_spent)
{
    auto now = finance_rec_.Find(ToString(cnt_).c_str())[0];
    ++cnt_;
    finance_rec_.Insert(ToString(cnt_).c_str(), std::make_pair(now.first, now.second + money_spent));
}

void FinanceRec::Earn(const Money &money_earned)
{
    auto now = finance_rec_.Find(ToString(cnt_).c_str())[0];
    ++cnt_;
    finance_rec_.Insert(ToString(cnt_).c_str(), std::make_pair(now.first + money_earned, now.second));
}

void FinanceRec::Check(std::optional<long long> count)
{
    if (!count.has_value())
    {
        auto now = finance_rec_.Find(ToString(cnt_).c_str())[0];
        consoleout << _T("+ ") << now.first << _T(" - ") << now.second << _T("\n");
        return;
    }
    if (count.value() == 0)
    {
        consoleout << _T("\n");
    }
    else if (count.value() > cnt_)
    {
        throw BookstoreError(_T("FinanceLog: no so many trades."));
    }
    else
    {
        auto his = finance_rec_.Find(ToString(cnt_ - count.value()).c_str())[0];
        auto now = finance_rec_.Find(ToString(cnt_).c_str())[0];
        consoleout << _T("+ ") << now.first - his.first << _T(" - ") << now.second - his.second << _T("\n");
    }
}
