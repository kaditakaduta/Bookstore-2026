// Utf8.h: 汉字兼容

#pragma once

#include "Error.h"
#include "Validator.h"

// Utf8 解码
std::vector<char32_t> DecodeUtf8(const std::string &str);

// 判断汉字
bool IsHan(char32_t ch);

// 判断白名单标点
bool IsValidCharacter(char32_t ch);

// 判断可见 ASCII
bool IsPrintAscii(char32_t ch);