// String.h 字符串支持

#pragma once

#include <string>
#include <sstream>
#include <iostream>
#include <cstring>

#define USE_WIDE_CHAR

#ifdef USE_WIDE_CHAR

using String = std::wstring;
using Stringstream = std::wstringstream;
using Char = wchar_t;
#define commandin std::wcin
#define commandout std::wcout
#define Strcmp wcscmp
#define Strlen wcslen
#define Strcpy wcscpy
#define _T(x) L##x

#else

using String = std::string;
using Stringstream = std::stringstream;
using Char = char;
#define commandin std::cin
#define commandout std::cout
#define Strcmp strcmp
#define Strlen strlen
#define Strcpy strcpy
#define _T(x) x

#endif // USE_WIDE_CHAR

// comparable static length string.
template <unsigned int length>
class String_Static
{
public:
    Char value_[length + 1];

    String_Static() { value_[0] = '\0'; }

    String_Static(const Char *cstring)
    {
        if (Strlen(cstring) > length)
        {
            throw "String_Static overflow!";
        }
        Strcpy(value_, cstring);
    }

    bool operator<(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) < 0;
    }

    bool operator<=(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) <= 0;
    }

    bool operator>(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) > 0;
    }

    bool operator>=(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) >= 0;
    }

    bool operator==(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) == 0;
    }

    bool operator!=(const String_Static &rhs) const
    {
        return Strcmp(value_, rhs.value_) != 0;
    }
};
