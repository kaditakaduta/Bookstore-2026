#include "Command.h"

Command::Command(String cmd)
{
    Stringstream iss(cmd);
    String arg;
    while (iss >> arg)
    {
        args_.push_back(arg);
    }
}

void Command::Execute() const
{
    if (args_.size() == 0)
    {
        return; // 啥都不干
    }
    auto &arg0 = args_[0];
    if (arg0 == _T("quit") || arg0 == _T("exit"))
    {
        exit(0); // 正常退出
    }
    else if (arg0 == _T("su"))
    {
    }
    else if (arg0 == _T("logout"))
    {
    }
    else if (arg0 == _T("register"))
    {
    }
    else if (arg0 == _T("passwd"))
    {
    }
    else if (arg0 == _T("useradd"))
    {
    }
    else if (arg0 == _T("delete"))
    {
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
        throw std::exception();
    }
}
