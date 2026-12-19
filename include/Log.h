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
    FileMap<String_Static<2>, std::pair<UserID, bool>, 1> employeelst_;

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
    FileMap<ISBN, std::tuple<Money, Quantity, Money, Quantity>> finance_log_;

    // ISBN 记录
    FileMap<String_Static<2>, ISBN, 1> isbnlist_;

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