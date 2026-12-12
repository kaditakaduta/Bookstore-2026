// String.h: 定长字符串

#pragma once

#include "Wchar.h"
#include "Error.h"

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
            throw BookstoreError(_T("String_Static overflow!"));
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
