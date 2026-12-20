// main.cpp: 程序的入口点

#include "Server.h"
#include <iostream>

bool getline_ex(std::string &s)
{
    s.clear();
    char c;
    while (std::cin.get(c))
    {
        // LF 结束
        if (c == '\n')
        {
            return true;
        }
        // CR 结束
        if (c == '\r')
        {
            // CRLF 算一个
            if (std::cin.peek() == '\n')
                std::cin.get();
            return true;
        }
        s.push_back(c);
    }
    // 如果到达此处且 s 为空，判断为 EOF 。
    return !s.empty();
}

int main()
{
    Server server_;
    std::string cmd;

    while (getline_ex(cmd))
    {
        bool flag = false;
        try
        {
            flag = server_.Execute(cmd);
        }
        catch (BookstoreError &e)
        {
            server_.WriteLogErr(e.message());
            std::cout << "Invalid\n";
        }
        if (flag)
        {
            break;
        }
    }
    return 0;
}