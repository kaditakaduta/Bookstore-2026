#include "Command.h"

int main()
{
    String cmd;
    while (true)
    {
        getline(cin, cmd);
        try
        {
            Command(cmd).execute();
        }
        catch (...)
        {
            cout << "Invalid\n";
        }
    }
}