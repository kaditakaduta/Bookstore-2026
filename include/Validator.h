// Validator.h: Validator 检验。

#pragma once

// C++ 版本保护
#if (defined(_MSVC_LANG) ? _MSVC_LANG : __cplusplus) < 201703L
#error "Validator requires C++17 or later (-std=c++17 / /std:c++17)"
#endif

#include <exception>
#include <string>
#include <regex>
#include <type_traits>

#include "Error.h"

// 拒绝普通的类型。
template <typename S>
struct is_basic_string : std::false_type
{
};

// 特化接受 basic_string。
template <typename CharT, typename Traits, typename Alloc>
struct is_basic_string<std::basic_string<CharT, Traits, Alloc>>
    : std::true_type
{
};

// 变量模板。C++ 17
template <typename S>
inline constexpr bool is_basic_string_v = is_basic_string<S>::value;

// Validator 模板类。
template <typename T>
class Validator
{
    // 被判定的值。
    const T &value_;

    // 记录期望，用于实现 Not。
    bool expected_;

public:
    // 连接词，无实际含义，绑定到 (*this)。
    Validator &And;
    Validator &Or;
    Validator &but;

    // 构造函数。
    Validator(const T &value) : value_(value), expected_(true), And(*this), Or(*this), but(*this) {}

    // 阻止移动/拷贝，防止 And Or but 的引用乱飞。
    Validator(const Validator &) = delete;
    Validator(Validator &&) = delete;
    Validator &operator=(const Validator &) = delete;
    Validator &operator=(Validator &&) = delete;

    // 公用判断函数（可以实现一些扩展功能）。
    void Require(bool req)
    {
        if (req != expected_)
        {
            throw BookstoreError(_T("Validator: Expectation failed."));
        }
    }

    // 判定 value == r。
    Validator &toBe(const T &r)
    {
        Require(value_ == r); // 若 == 无定义，会编译错误。
        return (*this);
    }

    // 判定持有的引用是否指向某 T 的派生类 U。（注意，T 必须包含虚函数，否则无法进行dynamic_cast验证！）
    template <typename U>
    Validator &toBe()
    {
        // 必须是派生类。
        static_assert(std::is_base_of_v<T, U>, "Validator: toBe<U>(): U must be derived from T.");
        // 要求必须是多态（包含虚函数）否则无法检验。
        static_assert(std::is_polymorphic_v<T>, "Validator: toBe<U>(): T must be polymorphic for dynamic_cast.");
        Require(dynamic_cast<const U *>(&value_) != nullptr);
        return (*this);
    }

    // 判定 value 的值是否为参数列表中的某一个。
    template <typename... Args>
    Validator &toBeOneOf(const Args &...r)
    {
        // 必须要有至少一个参数。
        static_assert(sizeof...(Args) > 0, "Validator: toBeOneOf(): Requires at least one argument.");
        Require(((value_ == r) || ...)); // C++ 17 折叠表达式
        return (*this);
    }

    // 判断 value <= r。
    Validator &le(const T &r)
    {
        Require(value_ <= r);
        return (*this);
    }

    // 判断 value >= r。
    Validator &ge(const T &r)
    {
        Require(value_ >= r);
        return (*this);
    }

    Validator &Not()
    {
        expected_ = !expected_;
        return (*this);
    }

    // 判断 value 是否全部由 str 的字符组成。
    Validator &toBeConsistedOf(const T &str)
    {
        static_assert(is_basic_string_v<T>, "Validator: toBeConsistedOf(): T must be std::basic_string.");
        if constexpr (is_basic_string_v<T>)
        {
            bool ok = true;
            for (auto c : value_)
            {
                ok = ok && (str.find(c) != str.npos);
            }
            Require(ok); // 只进行一次合并检查，如果在循环体内多次检查，在 Not 后面会出错。
        }
        return (*this);
    }

    // 判断 value 是否不含有 str 的任何字符。
    Validator &toContainNoneOf(const T &str)
    {
        static_assert(is_basic_string_v<T>, "Validator: toBeConsistedOf(): T must be std::basic_string.");
        if constexpr (is_basic_string_v<T>)
        {
            bool fail = false;
            for (auto c : value_)
            {
                fail = fail && (str.find(c) != str.npos);
            }
            Require(!fail); // 只进行一次合并检查，如果在循环体内多次检查，在 Not 后面会出错。
        }
        return (*this);
    }

    // 判断 value 是否匹配正则表达式 str。（很慢！）
    Validator &toMatch(const T &str)
    {
        static_assert(is_basic_string_v<T>, "Validator: toMatch(): T must be std::basic_string.");
        if constexpr (is_basic_string_v<T>)
        {
            std::basic_regex<typename T::value_type> re(str); // C++ 11
            Require(std::regex_match(value_, re));
        }
        return (*this);
    }
};

// Validator。
template <typename T>
Validator<T> expect(const T &value)
{
    return Validator<T>(value);
}
