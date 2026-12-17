// Books.cpp: 图书管理类 实现文件

#include "Books.h"

BookManager::BookManager() : book_db_(_T("bookdtbs.dat")), bookname_(_T("bookname.dat")),
                             author_(_T("bkauthor.dat")), keyword_(_T("keywords.dat")),
                             booklist_(_T("bookisbn.dat")), selected_({std::nullopt}) {}

// 查询。
void BookManager::Show(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keyword> keyword)
{
    // 按 isbn 查询。
    if (isbn.has_value())
    {
        auto res = book_db_.Find(isbn.value());
        if (res.empty())
        {
            consoleout << _T("\n");
        }
        else
        {
            auto &i = res[0];
            consoleout << isbn.value() << _T("\t")
                       << std::get<0>(i) << _T("\t")
                       << std::get<1>(i) << _T("\t")
                       << std::get<2>(i) << _T("\t")
                       << std::get<3>(i) << _T("\t")
                       << std::get<5>(i) << _T("\n");
        }
        return;
    }
    // 按书名查询。
    if (bookname.has_value())
    {
        auto isbnlist = bookname_.Find(bookname.value());
        if (isbnlist.empty())
        {
            consoleout << _T("\n");
        }
        for (auto &isbn : isbnlist)
        {
            Show(isbn);
        }
        return;
    }
    // 按作者查询。
    if (author.has_value())
    {
        auto isbnlist = author_.Find(author.value());
        if (isbnlist.empty())
        {
            consoleout << _T("\n");
        }
        for (auto &isbn : isbnlist)
        {
            Show(isbn);
        }
        return;
    }
    // 按关键词查询。
    if (keyword.has_value())
    {
        auto isbnlist = keyword_.Find(keyword.value());
        if (isbnlist.empty())
        {
            consoleout << _T("\n");
        }
        for (auto &isbn : isbnlist)
        {
            Show(isbn);
        }
        return;
    }

    // 取出isbn列表并查询。
    auto isbnlist = booklist_.Find(_T("1"));
    if (isbnlist.empty())
    {
        consoleout << _T("\n");
        return;
    }
    for (auto &isbn : isbnlist)
    {
        Show(isbn);
    }
}

// 购买。
Money BookManager::Buy(ISBN isbn, Quantity quantity)
{
    if (quantity <= 0 || quantity > INT32_MAX)
    {
        throw BookstoreError(_T("Buy: Quantity should be more than zero."));
    }
    auto res = book_db_.Find(isbn);
    if (res.empty())
    {
        throw BookstoreError(_T("Buy: No such book."));
    }
    auto i = res[0];
    if (std::get<5>(i) < quantity)
    {
        throw BookstoreError(_T("Buy: Storage not enough."));
    }
    std::get<5>(i) -= quantity;
    consoleout << std::get<3>(i) * quantity << _T("\n");
    book_db_.Delete(isbn, res[0]);
    book_db_.Insert(isbn, i);
    finance_rec_.Earn(std::get<3>(i) * quantity);
    return std::get<3>(i) * quantity;
}

// 选择。
void BookManager::Select(ISBN isbn, int user_count)
{
    selected_.resize(user_count);
    selected_.back() = isbn;
    if (book_db_.Find(isbn).empty())
    {
        book_db_.Insert(isbn, std::tuple<BookName, Author, Keywords, Price, TotalCost, Quantity>{});
        booklist_.Insert(_T("1"), isbn);
    }
}

// 修改。
void BookManager::Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, int user_count)
{
    // 1. 先校验。
    selected_.resize(user_count);
    if (!selected_.back().has_value())
    {
        throw BookstoreError(_T("Modify: Have not selected yet."));
    }

    auto oldisbn = selected_.back().value(); // 老ISBN

    if (isbn.has_value())
    {
        if (oldisbn == isbn.value())
        {
            throw BookstoreError(_T("Modify: ISBN same."));
        }
        if (!book_db_.Find(isbn.value()).empty())
        {
            throw BookstoreError(_T("Modify: Book of the new ISBN already exists."));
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
        booklist_.Delete(_T("1"), oldisbn);
        booklist_.Insert(_T("1"), newisbn);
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
void BookManager::Import(Quantity quantity, TotalCost total_cost, int user_count)
{
    if (quantity <= 0 || quantity > INT32_MAX)
    {
        throw BookstoreError(_T("Import: Quantity should be more than zero."));
    }
    if (total_cost == Money())
    {
        throw BookstoreError(_T("Import: Total cost should not be zero."));
    }
    selected_.resize(user_count);
    if (!selected_.back().has_value())
    {
        throw BookstoreError(_T("Import: Have not selected yet."));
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
Keywords::Keywords(const String &str) : String_Static<60>(str.c_str())
{
    for (auto &c : str)
    {
        if (!isprint(c) || c == _T('\"'))
        {
            throw BookstoreError(_T("Keywords: Invalid character."));
        }
    }
}

// 分割。
std::vector<Keyword> Keywords::Separate()
{
    if (Strlen(value_) == 0)
    {
        return {}; // If not returned here, will be treated as empty keyword!
    }
    std::vector<Keyword> res;
    String s = value_;
    while (s.find(_T('|')) != s.npos)
    {
        Keyword key(s.substr(0, s.find(_T('|'))).c_str());
        auto found = std::find(res.begin(), res.end(), key);
        if (found != res.end() && (*found) == key)
        {
            throw BookstoreError(_T("Keywords: Same keywords."));
        }
        if (Strlen(key.value_) == 0)
        {
            throw BookstoreError(_T("Keywords: Empty keyword."));
        }
        res.push_back(key);
        s.erase(0, s.find(_T('|')) + 1);
    }
    auto key(s.c_str());
    auto found = std::find(res.begin(), res.end(), key);
    if (found != res.end() && (*found) == key)
    {
        throw BookstoreError(_T("Keywords: Same keywords."));
    }
    if (Strlen(key) == 0)
    {
        throw BookstoreError(_T("Keywords: Empty keyword."));
    }
    res.push_back(Keyword(key));
    return res;
}

// 关键词构造。
Keyword::Keyword(const String &str) : String_Static<60>(str.c_str())
{
    for (auto &c : str)
    {
        if ((!isprint(c)) || (c == _T('|')) || (c == _T('\"')))
        {
            throw BookstoreError(_T("Keyword: Invalid character."));
        }
    }
}

// ISBN 构造。
ISBN::ISBN(const String &str) : String_Static<20>(str.c_str())
{
    for (auto &c : str)
    {
        if ((!isprint(c)))
        {
            throw BookstoreError(_T("ISBN: Invalid character."));
        }
    }
}

// 书名构造。
BookName::BookName(const String &str) : String_Static<60>(str.c_str())
{
    for (auto &c : str)
    {
        if ((!isprint(c) || c == _T('\"')))
        {
            throw BookstoreError(_T("BookName: Invalid character."));
        }
    }
}

// 作者构造。
Author::Author(const String &str) : String_Static<60>(str.c_str())
{
    for (auto &c : str)
    {
        if ((!isprint(c) || c == _T('\"')))
        {
            throw BookstoreError(_T("Author: Invalid character."));
        }
    }
}
