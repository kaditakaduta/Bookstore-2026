// Finance.h: 财务

#pragma once

#include "FileMap.h"
#include <optional>

class Money;

namespace std
{
    // 转换为窄字符串。
    std::string to_string(const Money &rhs);

    // 转换为宽字符串。
    std::wstring to_wstring(const Money &rhs);
};

// 钱管理类。
class Money
{
    // 按分为单位存钱。
    unsigned long long value_ = 0;

public:
    // 默认初始化为 0
    Money() = default;

    // 字符串初始化，带检查。
    explicit Money(const String &str);

    // 转换为窄/宽字符串。
    friend std::string std::to_string(const Money &rhs);
    friend std::wstring std::to_wstring(const Money &rhs);

    // 输出，保留两位小数。
    friend Myostream &operator<<(Myostream &os, const Money &rhs);

    // 运算符。
    Money operator*(unsigned long long rhs);
    Money &operator+=(Money rhs);
    Money operator+(Money rhs);
    Money operator-(Money rhs);
    bool operator<(const Money &rhs) const { return value_ < rhs.value_; };
    bool operator==(const Money &rhs) const { return value_ == rhs.value_; };

    // 返回value_，留给count的接口。
    explicit operator unsigned long long() { return value_; };
};

// 财务日志。
class FinanceRec
{
    // 财务日志文件类。
    FileMap<String_Static<15>, std::pair<Money, Money>> finance_rec_;

    // 当前财务记录数。
    long long cnt_;

public:
    // 初始化。
    FinanceRec();

    // 关闭文件。
    ~FinanceRec();

    // 记录一笔支出。
    void Spend(const Money &money_spent);

    // 记录一笔收入。
    void Earn(const Money &money_earned);

    // 查询。
    void Check(std::optional<long long> count);
};