// Server.h: 命令处理类

#pragma once

#include "Users.h"
#include "Books.h"
#include "Log.h"

class Server
{
    UserManager user_manager_;
    BookManager book_manager_;
    Log log_;
    FinanceLog flog_;
    EmployeeLog elog_;

public:
    Server();

    bool Execute(const String &cmd);
    void WriteLogErr(const String &err);
};