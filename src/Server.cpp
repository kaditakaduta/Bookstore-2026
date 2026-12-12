// Server.cpp: 命令处理类 实现文件

#include "Server.h"

Server::Server() : user_manager_()
{
}

void Server::Execute(const String &cmd)
{
    Stringstream iss(cmd);
    String arg;
    std::vector<String> args_;
    while (iss >> arg)
    {
        args_.push_back(arg);
    }

    if (args_.size() == 0)
    {
        return;
    }
    auto &arg0 = args_[0];
    if (arg0 == _T("quit") || arg0 == _T("exit"))
    {
        if (args_.size() == 1)
        {
            exit(0);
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
            user_manager_.Su(UserID(args_[1].c_str()), UserID(args_[2].c_str()));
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
            user_manager_.Useradd(UserID(args_[1].c_str()), Password(args_[2].c_str()), Privilege(stoi(args_[3])), UserName(args_[4].c_str()));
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
        // todo: show finance
    }
    else if (arg0 == _T("buy"))
    {
    }
    else if (arg0 == _T("select"))
    {
    }
    else if (arg0 == _T("modify"))
    {
    }
    else if (arg0 == _T("import"))
    {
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
}
