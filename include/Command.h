#pragma once

#include <vector>
#include "String.h"

class Command
{
    std::vector<String> args_;

public:
    Command(String cmd);

    void Execute() const;
};