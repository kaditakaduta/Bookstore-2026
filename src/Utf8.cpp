#include "Utf8.h"

std::vector<char32_t> DecodeUtf8(const std::string &s)
{
    std::vector<char32_t> res;

    // 需要将 s 解析为正数，方便后续处理。
    const unsigned char *str = reinterpret_cast<const unsigned char *>(s.data());
    size_t ssize = s.size();

    for (size_t i = 0; i < ssize; ++i)
    {
        char32_t c0 = static_cast<char32_t>(str[i]);
        if (c0 <= 0x7F) // 标准 ASCII
        {
            res.push_back(c0);
        }
        else if (0xC2 <= c0 && c0 <= 0xDF) // 直接在此卡掉 C0 C1 全是 overlong
        {
            expect(i + 2).le(ssize);
            char32_t c1 = static_cast<char32_t>(str[++i]);
            expect(c1).ge(0x80).And.le(0xBF);
            res.push_back(((c0 & 0x1F) << 6) | (c1 & 0x3F));
        }
        else if (0xE0 <= c0 && c0 <= 0xEF)
        {
            expect(i + 3).le(ssize);
            char32_t c1 = static_cast<char32_t>(str[++i]);
            char32_t c2 = static_cast<char32_t>(str[++i]);
            expect(c1).ge(0x80).And.le(0xBF);
            expect(c2).ge(0x80).And.le(0xBF);
            if (c0 == 0xE0)
            {
                expect(c1).ge(0xA0); // 卡掉 overlong
            }
            if (c0 == 0xED)
            {
                expect(c1).le(0x9F); // 卡掉代理区 U+D800..U+DFFF
            }
            res.push_back(((c0 & 0x0F) << 12) | ((c1 & 0x3F) << 6) | (c2 & 0x3F));
        }
        else if (0xF0 <= c0 && c0 <= 0xF4)
        {
            expect(i + 4).le(ssize);
            char32_t c1 = static_cast<char32_t>(str[++i]);
            char32_t c2 = static_cast<char32_t>(str[++i]);
            char32_t c3 = static_cast<char32_t>(str[++i]);
            expect(c1).ge(0x80).And.le(0xBF);
            expect(c2).ge(0x80).And.le(0xBF);
            expect(c3).ge(0x80).And.le(0xBF);
            if (c0 == 0xF0)
            {
                expect(c1).ge(0x90); // 防 overlong
            }
            if (c0 == 0xF4)
            {
                expect(c1).le(0x8F); // 防超范围
            }
            res.push_back(((c0 & 0x07) << 18) | ((c1 & 0x3F) << 12) | ((c2 & 0x3F) << 6) | (c3 & 0x3F));
        }
        else
        {
            // 报错。
            expect(true).toBe(false);
        }
    }
    return res;
}

bool IsHan(char32_t ch)
{
    if (0x3400 <= ch && ch <= 0x4DBF)
    {
        return true; // Ext A
    }
    if (0x4E00 <= ch && ch <= 0x9FFF)
    {
        return true; // CJK Unified Ideographs
    }
    if (0xF900 <= ch && ch <= 0xFAFF)
    {
        return true; // CJK Compatibility Ideographs
    }
    if (0x20000 <= ch && ch <= 0x2EE5F)
    {
        return true; // Ext B C D E F I
    }
    if (0x2F800 <= ch && ch <= 0x2FA1F)
    {
        return true; // Compatibility Supplement
    }
    if (0x30000 <= ch && ch <= 0x3347F)
    {
        return true; // Ext G H J
    }
    return false;
}

bool IsValidCharacter(char32_t ch)
{
    if (0x00B7 == ch)
    {
        return true; // 间隔号
    }
    if (0x2014 == ch)
    {
        return true; // Em Dash
    }
    if (0xFF08 == ch)
    {
        return true; // 左括号
    }
    if (0xFF09 == ch)
    {
        return true; // 右括号
    }
    if (0xFF1A == ch)
    {
        return true; // 冒号
    }
    return false;
}

bool IsPrintAscii(char32_t ch)
{
    return (0x20 <= ch && ch <= 0x7E);
}
