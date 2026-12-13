// Server.h: 命令处理类

#pragma once

#include "Users.h"
#include "Books.h"

class Server
{
    UserManager user_manager_;
    BookManager book_manager_;

public:
    Server();

    bool Execute(const String &cmd);
};