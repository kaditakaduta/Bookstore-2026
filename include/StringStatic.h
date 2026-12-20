// StringStatic.h: 定长字符串

#pragma once

#include "Error.h"
#include "Validator.h"
#include <cstring>

// 可比较/输出的定长字符串。
template <unsigned int length>
class String_Static
{
public:
    // 字符串内容。
    char value_[length + 1];

    // 初始化为空串。
    String_Static() { value_[0] = '\0'; }

    // 来自 C 风格字符串的初始化。
    String_Static(const char *cstring)
    {
        // 防止空指针，免得爆炸，不是功能性检查。
        expect(cstring).Not().toBe(static_cast<const char *>(nullptr));
        // 检查长度。
        expect(std::strlen(cstring)).le(static_cast<size_t>(length));
        std::strcpy(value_, cstring);
    }

    bool operator<(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) < 0;
    }

    bool operator<=(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) <= 0;
    }

    bool operator>(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) > 0;
    }

    bool operator>=(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) >= 0;
    }

    bool operator==(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) == 0;
    }

    bool operator!=(const String_Static &rhs) const
    {
        return std::strcmp(value_, rhs.value_) != 0;
    }

    friend std::ostream &operator<<(std::ostream &os, const String_Static &rhs)
    {
        os << rhs.value_;
        return os;
    }
};
