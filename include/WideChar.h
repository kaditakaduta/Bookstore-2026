// WideChar.h: 宽字节字符控制

#pragma once

#include <string>
#include <sstream>
#include <iostream>
#include <cstring>

// 切换此条来切换宽/窄字符。
#define USE_WIDE_CHAR

#ifdef USE_WIDE_CHAR

using String = std::wstring;
using Stringstream = std::wstringstream;
using Char = wchar_t;
#define consolein std::wcin
#define consoleout std::wcout
#define consoleerr std::wcerr
#define Strcmp wcscmp
#define Strlen wcslen
#define Strcpy wcscpy
#define ToString std::to_wstring
#define _T(x) L##x
#define Myostream std::wostream
#define Myfstream std::wfstream

#else

using String = std::string;
using Stringstream = std::stringstream;
using Char = char;
#define consolein std::cin
#define consoleout std::cout
#define consoleerr std::cerr
#define Strcmp strcmp
#define Strlen strlen
#define Strcpy strcpy
#define _T(x) x
#define ToString std::to_string
#define Myostream std::ostream
#define Myfstream std::fstream

#endif // USE_WIDE_CHAR
