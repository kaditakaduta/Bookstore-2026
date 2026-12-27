// Log.h: 日志类。

#pragma once

#include "Users.h"
#include "Books.h"

#include <fstream>

// 日志类。
class Log
{
    // 日志文件。
    std::fstream file_;
    
    // 日志文件名。
    std::string filename_;

public:
    // 初始化/打开日志文件。
    Log(const std::string &name);

    // 关闭文件。
    ~Log();

    // 记录一条命令。
    void InsertCmd(const UserID &userid, const std::string &cmd);

    // 记录一条错误。
    void InsertErr(const std::string &err);

    // 打印整份文件。
    void print();

    // 返回日志全文。每行以 \r\n 结尾。
    std::string GetContent();
};

// 员工工作日志类。
class EmployeeLog
{
    // 员工工作记录表。
    FileMap<UserID, String_Static<200>> employeelog_;

    // 员工及删除状态列表。
    FileSet<std::pair<UserID, bool>> employeelst_;

public:
    // 初始化/打开员工工作日志。
    EmployeeLog();

    // 添加一个员工。
    void AddEmployee(const UserID &userid);

    // 记录一个员工的删除。
    void DeleteEmployee(const UserID &userid);

    // 记录员工的一条行为。
    void Insert(const UserID &userid, const std::string &cmd);

    // 显示工作日志。
    void Show();
};

// 财务日志类。
class FinanceLog
{
    // 财务日志。
    FileMap<ISBN, std::tuple<Money, Quantity, Money, Quantity>> finance_log_;

    // ISBN 记录。
    FileSet<ISBN> isbnlist_;

public:
    // 初始化。
    FinanceLog();

    // 记录一笔支出。
    void Spend(const ISBN &isbn, const Money &money_spent, const Quantity &quantity);

    // 记录一笔收入。
    void Earn(const ISBN &isbn, const Money &money_earned, const Quantity &quantity);

    // 查询。
    void Check();
};