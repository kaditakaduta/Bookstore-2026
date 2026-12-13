// Books.cpp: 图书管理类 实现文件

#include "Books.h"

BookManager::BookManager() : book_db_(_T("bookdtbs.dat")), bookname_(_T("bookname.dat")),
                             author_(_T("bkauthor.dat")), keyword_(_T("keywords.dat")),
                             booklist_(_T("bookisbn.dat")), selected_({std::nullopt}) {}

void BookManager::Show(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keyword> keyword)
{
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

    auto isbnlist = booklist_.Find(_T("1"));
    for (auto &isbn : isbnlist)
    {
        Show(isbn);
    }
}

void BookManager::Buy(ISBN isbn, Quantity quantity)
{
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
}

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

void BookManager::Modify(std::optional<ISBN> isbn, std::optional<BookName> bookname, std::optional<Author> author, std::optional<Keywords> keywords, std::optional<Price> price, int user_count)
{
    selected_.resize(user_count);
    if (!selected_.back().has_value())
    {
        throw BookstoreError(_T("Modify: Have not selected yet."));
    }
    auto oldisbn = selected_.back().value();
    auto info = book_db_.Find(oldisbn)[0];
    auto newinfo = info;
    if (bookname.has_value())
    {
        bookname_.Delete(std::get<0>(info), oldisbn);
        std::get<0>(newinfo) = bookname.value();
        bookname_.Insert(std::get<0>(newinfo), (isbn.has_value() ? isbn.value() : oldisbn));
    }
    if (author.has_value())
    {
        author_.Delete(std::get<1>(info), oldisbn);
        std::get<1>(newinfo) = author.value();
        author_.Insert(std::get<1>(newinfo), (isbn.has_value() ? isbn.value() : oldisbn));
    }
    if (keywords.has_value())
    {
        auto oldkeywords = std::get<2>(info).Separate();
        for (auto &keyword : oldkeywords)
        {
            keyword_.Delete(keyword, oldisbn);
        }
        std::get<2>(newinfo) = keywords.value();
        auto newkeywords = std::get<2>(newinfo).Separate();
        for (auto &keyword : newkeywords)
        {
            keyword_.Insert(keyword, (isbn.has_value() ? isbn.value() : oldisbn));
        }
    }
    if (price.has_value())
    {
        std::get<3>(newinfo) = price.value();
    }
    book_db_.Delete(oldisbn, info);
    if (isbn.has_value())
    {

        // if (!bookname.has_value())
        // {
        bookname_.Delete(std::get<0>(info), oldisbn);
        bookname_.Insert(std::get<0>(newinfo), isbn.value());
        // }
        // if (!keywords.has_value())
        // {

        auto oldkeywords = std::get<2>(info).Separate();
        for (auto &keyword : oldkeywords)
        {
            keyword_.Delete(keyword, oldisbn);
        }
        auto newkeywords = std::get<2>(newinfo).Separate();
        for (auto &keyword : newkeywords)
        {
            keyword_.Insert(keyword, (isbn.has_value() ? isbn.value() : isbn.value()));
        }
        // }
        // if (!author.has_value())
        // {
        author_.Delete(std::get<1>(info), oldisbn);
        author_.Insert(std::get<1>(newinfo), isbn.value());
        // }
        book_db_.Insert(isbn.value(), newinfo);
        booklist_.Delete(_T("1"), oldisbn);
        booklist_.Insert(_T("1"), isbn.value());
        selected_.back() = isbn.value();
    }
    else
    {
        book_db_.Insert(oldisbn, newinfo);
    }
}

void BookManager::Import(Quantity quantity, TotalCost total_cost, int user_count)
{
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
}

Myostream &operator<<(Myostream &os, const Money &rhs)
{
    if (rhs.value_ < 100)
    {
        os << _T("0.");
    }
    else
    {
        os << rhs.value_ / 100 << _T(".");
    }
    if (rhs.value_ % 100 < 10)
    {
        os << 0;
    }
    os << rhs.value_ % 100;
    return os;
}

Money::Money(const String &str)
{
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
            if (str.size() == i + 2)
            {
                value_ += std::stoull(str.substr(i + 1, 1)) * 10;
            }
            else if (str.size() == i + 3)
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

Money Money::operator*(long long rhs)
{
    Money res = (*this);
    res.value_ *= rhs;
    return res;
}

Money &Money::operator+=(Money rhs)
{
    value_ += rhs.value_;
    return (*this);
}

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

std::vector<Keyword> Keywords::Separate()
{
    std::vector<Keyword> res;
    String s = value_;
    while (s.find(_T('|')) != s.npos)
    {
        res.push_back(Keyword(s.substr(0, s.find(_T('|'))).c_str()));
        s.erase(0, s.find(_T('|')) + 1);
    }
    res.push_back(Keyword(s.c_str()));
    return res;
}
