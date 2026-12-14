// Server.cpp: 命令处理类 实现文件

#include "Server.h"

Server::Server() : user_manager_(), book_manager_()
{
}

bool Server::Execute(const String &cmd)
{
    std::vector<String> args_;
    String arg;
    bool quote_flag = false;
    for (auto &c : cmd)
    {
        if (quote_flag)
        {
            if (c == _T('\"'))
            {
                quote_flag = false;
                arg += c;
                args_.push_back(arg);
                arg.clear();
            }
            else
            {
                arg += c;
            }
        }
        else
        {
            if (c == _T('\"'))
            {
                if (arg == _T("-name=") || arg == _T("-author=") || arg == _T("-keyword="))
                {
                    arg += c;
                    quote_flag = true;
                }
                else
                {
                    arg += c;
                }
            }
            else if (c == _T(' '))
            {
                if (!arg.empty())
                {
                    args_.push_back(arg);
                    arg.clear();
                }
            }
            else
            {
                arg += c;
            }
        }
    }

    if (quote_flag)
    {
        throw BookstoreError(_T("Server: Quote mark not closed."));
    }

    if (!arg.empty())
    {
        args_.push_back(arg);
    }

    if (args_.size() == 0)
    {
        return false;
    }
    auto &arg0 = args_[0];
    if (arg0 == _T("quit") || arg0 == _T("exit"))
    {
        if (args_.size() == 1)
        {
            return true;
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("su"))
    {
        if (args_.size() == 2)
        {
            user_manager_.Su(UserID(args_[1].c_str()), std::nullopt);
        }
        else if (args_.size() == 3)
        {
            user_manager_.Su(UserID(args_[1].c_str()), Password(args_[2].c_str()));
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("logout"))
    {
        if (args_.size() == 1)
        {
            user_manager_.Logout();
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("register"))
    {
        if (args_.size() == 4)
        {
            user_manager_.Register(UserID(args_[1].c_str()), Password(args_[2].c_str()), UserName(args_[3].c_str()));
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("passwd"))
    {
        if (args_.size() == 3)
        {
            user_manager_.Passwd(UserID(args_[1].c_str()), std::nullopt, Password(args_[2].c_str()));
        }
        else if (args_.size() == 4)
        {
            user_manager_.Passwd(UserID(args_[1].c_str()), Password(args_[2].c_str()), Password(args_[3].c_str()));
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("useradd"))
    {
        if (args_.size() == 5)
        {

            user_manager_.Useradd(UserID(args_[1].c_str()), Password(args_[2].c_str()), Privilege(args_[3]), UserName(args_[4].c_str()));
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("delete"))
    {
        if (args_.size() == 2)
        {
            user_manager_.Delete(UserID(args_[1].c_str()));
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("show"))
    {
        if (args_.size() == 1)
        {
            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError(_T("Show: Unauthorized."));
            }
            book_manager_.Show();
        }
        else if (args_.size() == 2)
        {
            if (args_[1] == _T("finance"))
            {
                if (!user_manager_.CheckPrivilege(7))
                {
                    throw BookstoreError(_T("Show Finance: Unauthorized."));
                }
                book_manager_.finance_log_.Check(std::nullopt);
                return false;
            }

            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError(_T("Show: Unauthorized."));
            }
            if (args_[1].substr(0, 6) == _T("-ISBN="))
            {
                if (args_[1].substr(6).empty())
                {
                    throw BookstoreError(_T("Show: ISBN empty."));
                }
                book_manager_.Show(ISBN(args_[1].substr(6).c_str()));
            }
            else if (args_[1].substr(0, 7) == _T("-name=\""))
            {
                if (args_[1].back() != _T('\"'))
                {
                    throw BookstoreError(_T("Server: Something behind right quote mark."));
                }
                if (args_[1].substr(7, args_[1].size() - 8).empty())
                {
                    throw BookstoreError(_T("Show: BookName empty."));
                }
                book_manager_.Show(std::nullopt, BookName(args_[1].substr(7, args_[1].size() - 8).c_str()));
            }
            else if (args_[1].substr(0, 9) == _T("-author=\""))
            {
                if (args_[1].back() != _T('\"'))
                {
                    throw BookstoreError(_T("Server: Something behind right quote mark."));
                }
                if (args_[1].substr(9, args_[1].size() - 10).empty())
                {
                    throw BookstoreError(_T("Show: Author empty."));
                }
                book_manager_.Show(std::nullopt, std::nullopt, Author(args_[1].substr(9, args_[1].size() - 10).c_str()));
            }
            else if (args_[1].substr(0, 10) == _T("-keyword=\""))
            {
                if (args_[1].back() != _T('\"'))
                {
                    throw BookstoreError(_T("Server: Something behind right quote mark."));
                }
                if (args_[1].substr(10, args_[1].size() - 11).empty())
                {
                    throw BookstoreError(_T("Show: keywords empty."));
                }
                book_manager_.Show(std::nullopt, std::nullopt, std::nullopt, Keyword(args_[1].substr(10, args_[1].size() - 11).c_str()));
            }
            else
            {
                throw BookstoreError(_T("Show: Unknown argument."));
            }
        }
        else if (args_.size() == 3)
        {
            if (args_[1] != _T("finance"))
            {
                throw BookstoreError(_T("Show: Unknown argument."));
            }
            if (!user_manager_.CheckPrivilege(7))
            {
                throw BookstoreError(_T("Show Finance: Unauthorized."));
            }
            long long count;
            if (args_[2].size() > 10)
            {
                throw BookstoreError(_T("Show Finance: count too long."));
            }
            for (auto &c : args_[2])
            {
                if (!(_T('0') <= c && c <= _T('9')))
                {
                    throw BookstoreError(_T("Show Finance: Invalid count."));
                }
            }
            try
            {
                count = std::stoull(args_[2]);
            }
            catch (...)
            {
                throw BookstoreError(_T("Show Finance: Invalid count."));
            }

            book_manager_.finance_log_.Check(count);
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("buy"))
    {
        if (args_.size() == 3)
        {
            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError(_T("Buy: Unauthorized."));
            }
            Quantity q;
            for (auto &c : args_[2])
            {
                if (!isdigit(c))
                {
                    throw BookstoreError("Quantity: Invalid character.");
                }
            }
            try
            {
                q = std::stoull(args_[2]);
            }
            catch (...)
            {
                throw BookstoreError(_T("Buy: Quantity wrong."));
            }
            book_manager_.Buy(ISBN(args_[1].c_str()), q);
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("select"))
    {
        if (args_.size() == 2)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError(_T("Select: Unauthorized."));
            }
            if (args_[1].empty())
            {
                throw BookstoreError(_T("Select: ISBN empty."));
            }
            book_manager_.Select(ISBN(args_[1].c_str()), user_manager_.UserCount());
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("modify"))
    {
        if (args_.size() > 1 && args_.size() < 7)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError(_T("Modify: Unauthorized."));
            }

            std::optional<ISBN> isbn;
            std::optional<BookName> bookname;
            std::optional<Author> author;
            std::optional<Keywords> keywords;
            std::optional<Price> price;

            for (int i = 1; i < args_.size(); ++i)
            {
                if (args_[i].substr(0, 6) == _T("-ISBN="))
                {
                    if (isbn.has_value())
                    {
                        throw BookstoreError(_T("Modify: Multiple same arguments."));
                    }
                    if (args_[i].substr(6).empty())
                    {
                        throw BookstoreError(_T("Modify: ISBN empty."));
                    }
                    isbn = ISBN(args_[i].substr(6).c_str());
                }
                else if (args_[i].substr(0, 7) == _T("-name=\""))
                {
                    if (bookname.has_value())
                    {
                        throw BookstoreError(_T("Modify: Multiple same arguments."));
                    }
                    if (args_[i].back() != _T('\"'))
                    {
                        throw BookstoreError(_T("Server: Something behind right quote mark."));
                    }
                    if (args_[i].substr(7, args_[i].size() - 8).empty())
                    {
                        throw BookstoreError(_T("Modify: BookName empty."));
                    }
                    bookname = BookName(args_[i].substr(7, args_[i].size() - 8).c_str());
                }
                else if (args_[i].substr(0, 9) == _T("-author=\""))
                {
                    if (author.has_value())
                    {
                        throw BookstoreError(_T("Modify: Multiple same arguments."));
                    }
                    if (args_[i].back() != _T('\"'))
                    {
                        throw BookstoreError(_T("Server: Something behind right quote mark."));
                    }
                    if (args_[i].substr(9, args_[i].size() - 10).empty())
                    {
                        throw BookstoreError(_T("Modify: Author empty."));
                    }
                    author = Author(args_[i].substr(9, args_[i].size() - 10).c_str());
                }
                else if (args_[i].substr(0, 10) == _T("-keyword=\""))
                {
                    if (keywords.has_value())
                    {
                        throw BookstoreError(_T("Modify: Multiple same arguments."));
                    }
                    if (args_[i].back() != _T('\"'))
                    {
                        throw BookstoreError(_T("Server: Something behind right quote mark."));
                    }
                    if (args_[i].substr(10, args_[i].size() - 11).empty())
                    {
                        throw BookstoreError(_T("Modify: keywords empty."));
                    }
                    keywords = Keywords(args_[i].substr(10, args_[i].size() - 11).c_str());
                }
                else if (args_[i].substr(0, 7) == _T("-price="))
                {
                    if (price.has_value())
                    {
                        throw BookstoreError(_T("Modify: Multiple same arguments."));
                    }
                    if ((args_[i].substr(7)).empty())
                    {
                        throw BookstoreError(_T("Modify: Price empty."));
                    }
                    price = Price((args_[i].substr(7)));
                }
                else
                {
                    throw BookstoreError(_T("Modify: Unknown argument."));
                }
            }
            book_manager_.Modify(isbn, bookname, author, keywords, price, user_manager_.UserCount());
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("import"))
    {
        if (args_.size() == 3)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError(_T("Import: Unauthorized."));
            }
            Quantity q;
            for (auto &c : args_[1])
            {
                if (!isdigit(c))
                {
                    throw BookstoreError("Quantity: Invalid character.");
                }
            }
            try
            {
                q = std::stoull(args_[1]);
            }
            catch (...)
            {
                throw BookstoreError(_T("Buy: Quantity wrong."));
            }
            book_manager_.Import(q, TotalCost((args_[2])), user_manager_.UserCount());
        }
        else
        {
            throw BookstoreError(_T("Server: Args count wrong!"));
        }
    }
    else if (arg0 == _T("log"))
    {
    }
    else if (arg0 == _T("report"))
    {
    }
    else
    {
        throw BookstoreError(_T("Server: Unknown argument."));
    }
    return false;
}
