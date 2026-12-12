// Server.h: 命令处理类

#pragma once

#include "Users.h"

class Server
{
    UserManager user_manager_;

public:
    Server();

    void Execute(const String &cmd);
};