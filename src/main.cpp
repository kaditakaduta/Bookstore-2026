// main.cpp: 程序的入口点

#include "Server.h"

int main()
{
    Server server_;
    String cmd;

    while (getline(consolein, cmd))
    {
        consoleerr << cmd << _T("\n");
        bool flag = false;
        try
        {
            flag = server_.Execute(cmd);
        }
        catch (BookstoreError &e)
        {
            consoleout << _T("Invalid\n");
            consoleerr << _T("[ERRMSG] ") << e.message() << _T("\n");
        }
        if (flag)
        {
            break;
        }
    }
    return 0;
}