// Finance.h: 财务

#pragma once

#include "FileMap.h"
#include <optional>

class Money
{
    unsigned long long value_ = 0;

public:
    Money() = default;
    explicit Money(const String &str);
    friend Myostream &operator<<(Myostream &os, const Money &rhs);
    Money operator*(long long rhs);
    Money &operator+=(Money rhs);
    Money operator+(Money rhs);
    Money operator-(Money rhs);
    bool operator<(const Money &rhs) const { return value_ < rhs.value_; };
    bool operator==(const Money &rhs) const { return value_ == rhs.value_; };
    explicit operator unsigned long long() { return value_; };
};

class FinanceLog
{
    FileMap<String_Static<15>, std::pair<Money, Money>> finance_log_;
    long long cnt_;

public:
    FinanceLog();

    ~FinanceLog();

    void Spend(const Money &money_spent);

    void Earn(const Money &money_earned);

    void Check(std::optional<long long> count);
};