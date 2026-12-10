// String.h 多字节字符串支持

#pragma once

#include <string>
#include <sstream>
#include <iostream>

#define USE_WIDE_CHAR

#ifdef USE_WIDE_CHAR

using String = std::wstring;
using Stringstream = std::wstringstream;
using Char = wchar_t;
#define cin std::wcin
#define cout std::wcout
#define _T(x) L##x

#elif

using String = std::string;
using Stringstream = std::stringstream;
using Char = char;
#define cin std::cin
#define cout std::cout
#define _T(x) x

#endif // USE_WIDE_CHAR
