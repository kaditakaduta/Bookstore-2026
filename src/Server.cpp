// Server.cpp: 命令处理类 实现文件

#include "Server.h"

#include <iostream>
#include <tuple>

// 输出书籍查询结果。
static void PrintBooks(const std::vector<BookInfo> &books)
{
    if (books.empty())
    {
        std::cout << "\n";
        return;
    }
    for (const auto &b : books)
    {
        std::cout << std::get<0>(b) << "\t"
                  << std::get<1>(b) << "\t"
                  << std::get<2>(b) << "\t"
                  << std::get<3>(b) << "\t"
                  << std::get<4>(b) << "\t"
                  << std::get<5>(b) << "\n";
    }
}

// 输出财务记录查询结果。空 optional 输出空行。
static void PrintFinance(const std::optional<std::pair<Money, Money>> &res)
{
    if (!res.has_value())
    {
        std::cout << "\n";
        return;
    }
    std::cout << "+ " << res->first << " - " << res->second << "\n";
}

// 初始化命令处理类。
Server::Server() : elog_(), user_manager_(&elog_), book_manager_(), log_("bkstolog.txt"), flog_() {}

// 执行命令 [cmd] 。
bool Server::Execute(const std::string &cmd)
{
    log_.InsertCmd(user_manager_.GetNowUserID(), cmd);
    // Part O: 检查字符集。
    for (unsigned char c : cmd)
    {
        // 拒绝不可见 ASCII。
        expect(c).ge(0x20);
        expect(c).Not().toBe(0x7F);
    }
    // 命令参数表
    std::vector<std::string> args_;

    // Part I: 分词。

    std::string arg; // 当前处理参数

    // 严格按空格分词
    for (auto c : cmd)
    {
        if (c == ' ')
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
    if (!arg.empty())
    {
        args_.push_back(arg);
    }

    // Part II: 命令解析

    // 空行
    if (args_.size() == 0)
    {
        return false;
    }

    // 按首个命令解析
    auto &arg0 = args_[0];

    // 退出。
    if (arg0 == "quit" || arg0 == "exit")
    {
        if (args_.size() == 1)
        {
            return true;
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 切换用户。
    else if (arg0 == "su")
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
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 登出。
    else if (arg0 == "logout")
    {
        if (args_.size() == 1)
        {
            user_manager_.Logout();
            book_manager_.selected_.resize(user_manager_.UserCount()); // 同步选择栈，思考是不是有更优雅的写法。
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 注册。
    else if (arg0 == "register")
    {
        if (args_.size() == 4)
        {
            user_manager_.Register(UserID(args_[1].c_str()), Password(args_[2].c_str()), UserName(args_[3].c_str()));
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 修改密码。
    else if (arg0 == "passwd")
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
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 添加用户。
    else if (arg0 == "useradd")
    {
        if (args_.size() == 5)
        {
            user_manager_.Useradd(UserID(args_[1].c_str()), Password(args_[2].c_str()), Privilege(args_[3]), UserName(args_[4].c_str()));
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 删除用户。
    else if (arg0 == "delete")
    {
        if (args_.size() == 2)
        {
            user_manager_.Delete(UserID(args_[1].c_str()));
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }

    // 查询书籍。
    else if (arg0 == "show")
    {
        if (args_.size() == 1)
        {
            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError("Show: Unauthorized.");
            }
            PrintBooks(book_manager_.Show());
        }
        else if (args_.size() == 2)
        {
            // 显示财务日志 (1)。
            if (args_[1] == "finance")
            {
                if (!user_manager_.CheckPrivilege(7))
                {
                    throw BookstoreError("Show Finance: Unauthorized.");
                }
                PrintFinance(book_manager_.finance_rec_.Check(std::nullopt));
                elog_.Insert(user_manager_.GetNowUserID(), cmd);
                return false;
            }

            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError("Show: Unauthorized.");
            }
            if (args_[1].substr(0, 6) == "-ISBN=")
            {
                if (args_[1].substr(6).empty())
                {
                    throw BookstoreError("Show: ISBN empty.");
                }
                PrintBooks(book_manager_.Show(ISBN(args_[1].substr(6).c_str())));
            }
            else if (args_[1].substr(0, 7) == "-name=\"")
            {
                if (args_[1].back() != '\"')
                {
                    throw BookstoreError("Server: Something behind right quote mark.");
                }
                if (args_[1].substr(7, args_[1].size() - 8).empty())
                {
                    throw BookstoreError("Show: BookName empty.");
                }
                PrintBooks(book_manager_.Show(std::nullopt, BookName(args_[1].substr(7, args_[1].size() - 8).c_str())));
            }
            else if (args_[1].substr(0, 9) == "-author=\"")
            {
                if (args_[1].back() != '\"')
                {
                    throw BookstoreError("Server: Something behind right quote mark.");
                }
                if (args_[1].substr(9, args_[1].size() - 10).empty())
                {
                    throw BookstoreError("Show: Author empty.");
                }
                PrintBooks(book_manager_.Show(std::nullopt, std::nullopt, Author(args_[1].substr(9, args_[1].size() - 10).c_str())));
            }
            else if (args_[1].substr(0, 10) == "-keyword=\"")
            {
                if (args_[1].back() != '\"')
                {
                    throw BookstoreError("Server: Something behind right quote mark.");
                }
                if (args_[1].substr(10, args_[1].size() - 11).empty())
                {
                    throw BookstoreError("Show: keywords empty.");
                }
                PrintBooks(book_manager_.Show(std::nullopt, std::nullopt, std::nullopt, Keyword(args_[1].substr(10, args_[1].size() - 11).c_str())));
            }
            else
            {
                throw BookstoreError("Show: Unknown argument.");
            }
        }
        else if (args_.size() == 3)
        {
            // 显示财务日志 (2)。
            expect(args_[1]).toBe("finance");
            if (!user_manager_.CheckPrivilege(7))
            {
                throw BookstoreError("Show Finance: Unauthorized.");
            }
            long long count;
            expect(args_[2].size()).le(10);
            expect(args_[2]).toBeConsistedOf("0123456789");
            try
            {
                count = std::stoull(args_[2]);
            }
            catch (...)
            {
                throw BookstoreError("Show Finance: Invalid count.");
            }
            expect(count).le(INT32_MAX);
            PrintFinance(book_manager_.finance_rec_.Check(count));
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 购买。
    else if (arg0 == "buy")
    {
        if (args_.size() == 3)
        {
            if (!user_manager_.CheckPrivilege(1))
            {
                throw BookstoreError("Buy: Unauthorized.");
            }
            Quantity q;
            expect(args_[2]).toBeConsistedOf("0123456789");
            expect(args_[2].size()).le(10);
            try
            {
                q = std::stoull(args_[2]);
            }
            catch (...)
            {
                throw BookstoreError("Buy: Quantity wrong.");
            }
            auto earned = book_manager_.Buy(ISBN(args_[1].c_str()), q);
            std::cout << earned << "\n";
            flog_.Earn(ISBN(args_[1].c_str()), earned, q);
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 选择。
    else if (arg0 == "select")
    {
        if (args_.size() == 2)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError("Select: Unauthorized.");
            }
            if (args_[1].empty())
            {
                throw BookstoreError("Select: ISBN empty.");
            }
            book_manager_.Select(ISBN(args_[1].c_str()), user_manager_.UserCount());
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 修改。
    else if (arg0 == "modify")
    {
        if (args_.size() > 1 && args_.size() < 7)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError("Modify: Unauthorized.");
            }

            std::optional<ISBN> isbn;
            std::optional<BookName> bookname;
            std::optional<Author> author;
            std::optional<Keywords> keywords;
            std::optional<Price> price;

            for (size_t i = 1; i < args_.size(); ++i)
            {
                if (args_[i].substr(0, 6) == "-ISBN=")
                {
                    if (isbn.has_value())
                    {
                        throw BookstoreError("Modify: Multiple same arguments.");
                    }
                    if (args_[i].substr(6).empty())
                    {
                        throw BookstoreError("Modify: ISBN empty.");
                    }
                    isbn = ISBN(args_[i].substr(6).c_str());
                }
                else if (args_[i].substr(0, 7) == "-name=\"")
                {
                    if (bookname.has_value())
                    {
                        throw BookstoreError("Modify: Multiple same arguments.");
                    }
                    if (args_[i].back() != '\"')
                    {
                        throw BookstoreError("Server: Something behind right quote mark.");
                    }
                    if (args_[i].substr(7, args_[i].size() - 8).empty())
                    {
                        throw BookstoreError("Modify: BookName empty.");
                    }
                    bookname = BookName(args_[i].substr(7, args_[i].size() - 8).c_str());
                }
                else if (args_[i].substr(0, 9) == "-author=\"")
                {
                    if (author.has_value())
                    {
                        throw BookstoreError("Modify: Multiple same arguments.");
                    }
                    if (args_[i].back() != '\"')
                    {
                        throw BookstoreError("Server: Something behind right quote mark.");
                    }
                    if (args_[i].substr(9, args_[i].size() - 10).empty())
                    {
                        throw BookstoreError("Modify: Author empty.");
                    }
                    author = Author(args_[i].substr(9, args_[i].size() - 10).c_str());
                }
                else if (args_[i].substr(0, 10) == "-keyword=\"")
                {
                    if (keywords.has_value())
                    {
                        throw BookstoreError("Modify: Multiple same arguments.");
                    }
                    if (args_[i].back() != '\"')
                    {
                        throw BookstoreError("Server: Something behind right quote mark.");
                    }
                    if (args_[i].substr(10, args_[i].size() - 11).empty())
                    {
                        throw BookstoreError("Modify: keywords empty.");
                    }
                    keywords = Keywords(args_[i].substr(10, args_[i].size() - 11).c_str());
                }
                else if (args_[i].substr(0, 7) == "-price=")
                {
                    if (price.has_value())
                    {
                        throw BookstoreError("Modify: Multiple same arguments.");
                    }
                    if ((args_[i].substr(7)).empty())
                    {
                        throw BookstoreError("Modify: Price empty.");
                    }
                    price = Price((args_[i].substr(7)));
                }
                else
                {
                    throw BookstoreError("Modify: Unknown argument.");
                }
            }
            book_manager_.Modify(isbn, bookname, author, keywords, price, user_manager_.UserCount());
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // 进货。
    else if (arg0 == "import")
    {
        if (args_.size() == 3)
        {
            if (!user_manager_.CheckPrivilege(3))
            {
                throw BookstoreError("Import: Unauthorized.");
            }
            Quantity q;
            expect(args_[1].size()).le(10);
            expect(args_[1]).toBeConsistedOf("0123456789");
            try
            {
                q = std::stoull(args_[1]);
            }
            catch (...)
            {
                throw BookstoreError("Buy: Quantity wrong.");
            }
            book_manager_.Import(q, TotalCost((args_[2])), user_manager_.UserCount());
            flog_.Spend(book_manager_.GetNowSelected().value(), TotalCost((args_[2])), q);
        }
        else
        {
            throw BookstoreError("Server: Args count wrong!");
        }
    }
    // todo: 日志。
    else if (arg0 == "log")
    {
        if (args_.size() != 1)
        {
            throw BookstoreError("Server: Args count wrong!");
        }
        if (!user_manager_.CheckPrivilege(7))
        {
            throw BookstoreError("Log: Unauthorized.");
        }
        log_.print();
    }
    // todo: 报表。
    else if (arg0 == "report")
    {
        if (args_.size() != 2)
        {
            throw BookstoreError("Server: Args count wrong!");
        }
        if (!user_manager_.CheckPrivilege(7))
        {
            throw BookstoreError("Report: Unauthorized.");
        }
        if (args_[1] == "finance")
        {
            flog_.Check();
        }
        else if (args_[1] == "employee")
        {
            elog_.Show();
        }
        else
        {
            throw BookstoreError("Server: Unknown argument.");
        }
    }
    else
    {
        throw BookstoreError("Server: Unknown argument.");
    }

    if (user_manager_.CheckPrivilege(3) && user_manager_.GetNowUserID() != UserID("root"))
    {
        elog_.Insert(user_manager_.GetNowUserID(), cmd);
    }
    return false;
}

void Server::WriteLogErr(const std::string &err)
{
    log_.InsertErr(err);
}
