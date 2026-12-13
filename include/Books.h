// Books.h: 图书管理类

#pragma once

#include "FileMap.h"
#include <optional>

using ISBN = String_Static<20>;
using BookName = String_Static<60>;
using Author = String_Static<60>;
using Keyword = String_Static<60>;

class Keywords : public String_Static<60>
{
public:
    Keywords(const String &str = _T(""));
    std::vector<Keyword> Separate();
};
using Quantity = unsigned long long;

class Money
{
    unsigned long long value_ = 0;

public:
    Money() = default;
    explicit Money(const String &str);
    friend Myostream &operator<<(Myostream &os, const Money &rhs);
    Money operator*(long long rhs);
    Money &operator+=(Money rhs);
    bool operator<(const Money &rhs) const { return value_ < rhs.value_; };
    bool operator==(const Money &rhs) const { return value_ == rhs.value_; };
};

using Price = Money;
using TotalCost = Money;

// 图书管理类
class BookManager
{

    // 维护 ISBN 到书籍信息数据。
    FileMap<ISBN, std::tuple<BookName, Author, Keywords, Price, TotalCost, Quantity>> book_db_;

    // 维护书名到 ISBN 的关系。
    FileMap<BookName, ISBN> bookname_;

    // 维护作者到 ISBN 的关系。
    FileMap<Author, ISBN> author_;

    // 维护关键词到 ISBN 的关系。
    FileMap<Keyword, ISBN> keyword_;

    // 维护 ISBN 列表（应该有更体面的做法，todo）
    FileMap<String_Static<2>, ISBN> booklist_;

    // 维护用户选择书本信息。
    std::vector<std::optional<ISBN>> selected_;

public:
    // 初始化图书管理。
    BookManager();

    // 根据信息查询图书。
    void Show(std::optional<ISBN> isbn = std::nullopt, std::optional<BookName> bookname = std::nullopt, std::optional<Author> author = std::nullopt, std::optional<Keyword> keyword = std::nullopt);

    // 购买 [quantity] 本图书。
    void Buy(ISBN isbn, Quantity quantity);

    // 选中图书。
    void Select(ISBN isbn, int user_count);

    // 修改图书信息。
    void Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, int user_count);

    // 进货。
    void Import(Quantity quantity, TotalCost total_cost, int user_count);
};