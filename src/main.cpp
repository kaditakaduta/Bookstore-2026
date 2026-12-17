// main.cpp: 程序的入口点

#include "Server.h"

int main()
{
    Server server_;
    String cmd;

    while (getline(consolein, cmd))
    {
        bool flag = false;
        try
        {
            flag = server_.Execute(cmd);
        }
        catch (BookstoreError &e)
        {
            server_.WriteLogErr(e.message());
            consoleout << _T("Invalid\n");
        }
        if (flag)
        {
            break;
        }
    }
    return 0;
}