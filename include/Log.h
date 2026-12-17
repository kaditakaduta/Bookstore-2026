// Log.h: 日志类。

#pragma once

#include "WideChar.h"
#include "Users.h"
#include "Books.h"

#include <fstream>

class Log
{
    Myfstream file_;

public:
    Log(const String &name);
    ~Log();
    void InsertCmd(const UserID &userid, const String &cmd);
    void InsertErr(const String &err);
    void print();
};

class EmployeeLog
{
    FileMap<UserID, String_Static<200>> employeelog_;
    FileMap<String_Static<2>, std::pair<UserID, bool>> employeelst_;

public:
    EmployeeLog();
    void AddEmployee(const UserID &userid);
    void DeleteEmployee(const UserID &userid);
    void Insert(const UserID &userid, const String &cmd);
    void Show();
};

class FinanceLog
{
    // 财务日志文件类。
    FileMap<String_Static<15>, std::tuple<UserID, bool, Money, ISBN, Quantity>> finance_log_;

    // 当前财务记录数。
    long long cnt_;

public:
    // 初始化。
    FinanceLog();

    // 关闭文件。
    ~FinanceLog();

    // 记录一笔支出。
    void Spend(const Money &money_spent, const UserID &userid, const ISBN &isbn, const Quantity &quantity);

    // 记录一笔收入。
    void Earn(const Money &money_earned, const UserID &userid, const ISBN &isbn, const Quantity &quantity);

    // 查询。
    void Check();
};