// Books.cpp: 图书管理类 实现文件

#include "Books.h"
#include "Utf8.h"
#include <iostream>

BookManager::BookManager() : book_db_("bookdtbs.dat"), bookname_("bookname.dat"),
                             author_("bkauthor.dat"), keyword_("keywords.dat"),
                             booklist_("bookisbn.dat"), selected_({std::nullopt}) {}

// 查询。
void BookManager::Show(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keyword> keyword)
{
    // 按 isbn 查询。
    if (isbn.has_value())
    {
        auto res = book_db_.Find(isbn.value());
        if (res.empty())
        {
            std::cout << "\n";
        }
        else
        {
            auto &i = res[0];
            std::cout << isbn.value() << "\t"
                      << std::get<0>(i) << "\t"
                      << std::get<1>(i) << "\t"
                      << std::get<2>(i) << "\t"
                      << std::get<3>(i) << "\t"
                      << std::get<5>(i) << "\n";
        }
        return;
    }
    // 按书名查询。
    if (bookname.has_value())
    {
        auto isbnlist = bookname_.Find(bookname.value());
        if (isbnlist.empty())
        {
            std::cout << "\n";
        }
        for (auto &isbnfound : isbnlist)
        {
            Show(isbnfound);
        }
        return;
    }
    // 按作者查询。
    if (author.has_value())
    {
        auto isbnlist = author_.Find(author.value());
        if (isbnlist.empty())
        {
            std::cout << "\n";
        }
        for (auto &isbnfound : isbnlist)
        {
            Show(isbnfound);
        }
        return;
    }
    // 按关键词查询。
    if (keyword.has_value())
    {
        auto isbnlist = keyword_.Find(keyword.value());
        if (isbnlist.empty())
        {
            std::cout << "\n";
        }
        for (auto &isbnfound : isbnlist)
        {
            Show(isbnfound);
        }
        return;
    }

    // 取出isbn列表并查询。
    auto isbnlist = booklist_.Find("1");
    if (isbnlist.empty())
    {
        std::cout << "\n";
        return;
    }
    for (auto &isbnfound : isbnlist)
    {
        Show(isbnfound);
    }
}

// 购买。
Money BookManager::Buy(ISBN isbn, Quantity quantity)
{
    // 检查书本数量。
    expect(quantity).ge(1).And.le(INT32_MAX);
    auto res = book_db_.Find(isbn);
    if (res.empty())
    {
        throw BookstoreError("Buy: No such book.");
    }
    auto i = res[0];
    if (std::get<5>(i) < quantity)
    {
        throw BookstoreError("Buy: Storage not enough.");
    }
    std::get<5>(i) -= quantity;
    std::cout << std::get<3>(i) * quantity << "\n";
    book_db_.Delete(isbn, res[0]);
    book_db_.Insert(isbn, i);
    finance_rec_.Earn(std::get<3>(i) * quantity);
    return std::get<3>(i) * quantity;
}

// 选择。
void BookManager::Select(ISBN isbn, size_t user_count)
{
    selected_.resize(user_count);
    selected_.back() = isbn;
    if (book_db_.Find(isbn).empty())
    {
        book_db_.Insert(isbn, std::tuple<BookName, Author, Keywords, Price, TotalCost, Quantity>{});
        booklist_.Insert("1", isbn);
    }
}

// 修改。
void BookManager::Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, size_t user_count)
{
    // 1. 先校验。
    selected_.resize(user_count);
    if (!selected_.back().has_value())
    {
        throw BookstoreError("Modify: Have not selected yet.");
    }

    auto oldisbn = selected_.back().value(); // 老ISBN

    if (isbn.has_value())
    {
        if (oldisbn == isbn.value())
        {
            throw BookstoreError("Modify: ISBN same.");
        }
        if (!book_db_.Find(isbn.value()).empty())
        {
            throw BookstoreError("Modify: Book of the new ISBN already exists.");
        }
    }

    // 其余的都在构造中完成了校验，只有Keywords必须单独调用separate()。
    if (keywords.has_value())
    {
        keywords.value().Separate();
    }

    // 2. 更新信息。

    auto info = book_db_.Find(oldisbn)[0]; // 老信息
    auto newinfo = info;                   // 新信息

    if (bookname.has_value())
    {
        std::get<0>(newinfo) = bookname.value();
    }
    if (author.has_value())
    {
        std::get<1>(newinfo) = author.value();
    }
    if (keywords.has_value())
    {
        std::get<2>(newinfo) = keywords.value();
    }
    if (price.has_value())
    {
        std::get<3>(newinfo) = price.value();
    }
    auto newisbn = isbn.has_value() ? isbn.value() : oldisbn; // 新ISBN
    bool isbn_changed = isbn.has_value();

    // 3. 更新索引。
    if (bookname.has_value() || isbn_changed)
    {
        bookname_.Delete(std::get<0>(info), oldisbn);
        bookname_.Insert(std::get<0>(newinfo), newisbn);
    }
    if (author.has_value() || isbn_changed)
    {
        author_.Delete(std::get<1>(info), oldisbn);
        author_.Insert(std::get<1>(newinfo), newisbn);
    }
    if (keywords.has_value() || isbn_changed)
    {
        auto oldkw = std::get<2>(info).Separate();
        auto newkw = std::get<2>(newinfo).Separate();
        for (auto &k : oldkw)
        {
            keyword_.Delete(k, oldisbn);
        }
        for (auto &k : newkw)
        {
            keyword_.Insert(k, newisbn);
        }
    }

    // 4. 更新数据。
    book_db_.Delete(oldisbn, info);
    book_db_.Insert(newisbn, newinfo);

    // 5. 同步 isbnlist 和 selected_栈。
    if (isbn_changed)
    {
        booklist_.Delete("1", oldisbn);
        booklist_.Insert("1", newisbn);
        for (auto &sel : selected_) // 当前层的 back 也会在此被改为 newisbn
        {
            if (sel == oldisbn)
            {
                sel = newisbn;
            }
        }
    }
}

// 进货。
void BookManager::Import(Quantity quantity, TotalCost total_cost, size_t user_count)
{
    // 检查书本数量。
    expect(quantity).ge(1).And.le(INT32_MAX);
    // 检查进货成本非零。
    expect(total_cost).Not().toBe(Money());
    selected_.resize(user_count);
    if (!selected_.back().has_value())
    {
        throw BookstoreError("Import: Have not selected yet.");
    }
    auto &isbn = selected_.back().value();
    auto info = book_db_.Find(isbn)[0];
    book_db_.Delete(isbn, info);
    std::get<5>(info) += quantity;
    std::get<4>(info) += total_cost;
    book_db_.Insert(isbn, info);
    finance_rec_.Spend(total_cost);
}

std::optional<ISBN> BookManager::GetNowSelected()
{
    return selected_.back();
}

// 关键词组构造
Keywords::Keywords(const std::string &str) : String_Static<240>(str.c_str())
{
    // 检查不含双引号。
    expect(str).toContainNoneOf("\"");

    auto ustr = DecodeUtf8(str);

    // 检查长度。
    expect(ustr.size()).le(60);

    // 检查字符集。
    for (auto c : ustr)
    {
        if (!(IsHan(c) || IsValidCharacter(c) || IsPrintAscii(c)))
        {
            throw BookstoreError("Keywords: Invalid Character.");
        }
    }

    // 尝试进行分词操作以验证合法性。
    Separate();
}

// 分割。
std::vector<Keyword> Keywords::Separate()
{
    if (std::strlen(value_) == 0)
    {
        return {}; // If not returned here, will be treated as empty keyword!
    }
    std::vector<Keyword> res;
    std::string s = value_;
    while (s.find('|') != s.npos)
    {
        Keyword key(s.substr(0, s.find('|')).c_str());
        auto found = std::find(res.begin(), res.end(), key);
        if (found != res.end() && (*found) == key)
        {
            throw BookstoreError("Keywords: Same keywords.");
        }
        if (std::strlen(key.value_) == 0)
        {
            throw BookstoreError("Keywords: Empty keyword.");
        }
        res.push_back(key);
        s.erase(0, s.find('|') + 1);
    }
    auto key(s.c_str());
    auto found = std::find(res.begin(), res.end(), key);
    if (found != res.end() && (*found) == key)
    {
        throw BookstoreError("Keywords: Same keywords.");
    }
    if (std::strlen(key) == 0)
    {
        throw BookstoreError("Keywords: Empty keyword.");
    }
    res.push_back(Keyword(key));
    return res;
}

// 关键词构造。
Keyword::Keyword(const std::string &str) : String_Static<240>(str.c_str())
{
    // 检查不含有 | 字符和双引号。
    expect(str).toContainNoneOf("|\"");

    auto ustr = DecodeUtf8(str);

    // 检查长度。
    expect(ustr.size()).le(60);

    // 检查字符集。
    for (auto c : ustr)
    {
        if (!(IsHan(c) || IsValidCharacter(c) || IsPrintAscii(c)))
        {
            throw BookstoreError("Keyword: Invalid Character.");
        }
    }
}

// ISBN 构造。
ISBN::ISBN(const std::string &str) : String_Static<20>(str.c_str())
{
    // 只放行可见 ASCII。
    for (unsigned char c : str)
    {
        expect(c).ge(0x20).And.le(0x7E);
    }
}

// 书名构造。
BookName::BookName(const std::string &str) : String_Static<240>(str.c_str())
{
    // 检查不含有双引号。
    expect(str).toContainNoneOf("\"");

    auto ustr = DecodeUtf8(str);

    // 检查长度。
    expect(ustr.size()).le(60);

    // 检查字符集。
    for (auto c : ustr)
    {
        if (!(IsHan(c) || IsValidCharacter(c) || IsPrintAscii(c)))
        {
            throw BookstoreError("BookName: Invalid Character.");
        }
    }
}

// 作者构造。
Author::Author(const std::string &str) : String_Static<240>(str.c_str())
{
    // 检查不含双引号。
    expect(str).toContainNoneOf("\"");

    auto ustr = DecodeUtf8(str);

    // 检查长度。
    expect(ustr.size()).le(60);

    // 检查字符集。
    for (auto c : ustr)
    {
        if (!(IsHan(c) || IsValidCharacter(c) || IsPrintAscii(c)))
        {
            throw BookstoreError("Author: Invalid Character.");
        }
    }
}
