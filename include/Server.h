// Server.h: 命令处理类

#pragma once

#include "Users.h"
#include "Books.h"
#include "Log.h"

// 命令处理类。
class Server
{
    // 员工日志。
    EmployeeLog elog_;

    // 用户管理器。
    UserManager user_manager_;

    // 书籍管理器。
    BookManager book_manager_;

    // 日志。
    Log log_;

    // 财务日志。
    FinanceLog flog_;

public:
    // 启动。
    Server();

    // 执行命令。
    bool Execute(const std::string &cmd);

    // 写入一条错误。
    void WriteLogErr(const std::string &err);
};