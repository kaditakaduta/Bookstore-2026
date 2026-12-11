#include "Command.h"

int main()
{
    String cmd;
    while (true)
    {
        getline(commandin, cmd);
        try
        {
            Command(cmd).Execute();
        }
        catch (...)
        {
            commandout << "Invalid\n";
        }
    }
}