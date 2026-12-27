// Books.h: 图书管理类

#pragma once

#include "FileMap.h"
#include "FileList.h"
#include "Finance.h"
#include <optional>
#include <tuple>
#include <vector>

// ISBN 类
class ISBN : public String_Static<20>
{
public:
    ISBN(const std::string &str = "");
};

// 书名类
class BookName : public String_Static<240>
{
public:
    BookName(const std::string &str = "");
};

// 作者类
class Author : public String_Static<240>
{
public:
    Author(const std::string &str = "");
};

// 关键词类
class Keyword : public String_Static<240>
{
public:
    Keyword(const std::string &str = "");
};

// 关键词列表类
class Keywords : public String_Static<240>
{
public:
    Keywords(const std::string &str = "");

    // 分割关键词列表。
    std::vector<Keyword> Separate();
};

// 书籍数量
using Quantity = long long;

// 价格
using Price = Money;

// 总价
using TotalCost = Money;

// 单条图书信息：ISBN, 书名, 作者, 关键词, 价格, 库存
using BookInfo = std::tuple<ISBN, BookName, Author, Keywords, Price, Quantity>;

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

    // 维护 ISBN 列表
    FileSet<ISBN> booklist_;

    // 维护用户选择书本信息。
    std::vector<std::optional<ISBN>> selected_;

    // 财务记录
    FinanceRec finance_rec_;

    friend class Server;
    friend class GuiBackend;

public:
    // 初始化图书管理。
    BookManager();

    // 根据信息查询图书，返回按 ISBN 升序的书目。
    std::vector<BookInfo> Show(std::optional<ISBN> isbn = std::nullopt, std::optional<BookName> bookname = std::nullopt, std::optional<Author> author = std::nullopt, std::optional<Keyword> keyword = std::nullopt);

    // 购买 [quantity] 本图书。
    Money Buy(ISBN isbn, Quantity quantity);

    // 选中图书。
    void Select(ISBN isbn, size_t user_count);

    // 修改图书信息。
    void Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, size_t user_count);

    // 进货。
    void Import(Quantity quantity, TotalCost total_cost, size_t user_count);

    // 返回当前选中的 ISBN 。
    std::optional<ISBN> GetNowSelected();
};