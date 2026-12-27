// GuiBackend.cpp: GUI 与本体之间的桥接层 实现文件
//

#include "pch.h"
#include "GuiBackend.h"

#include "Utf8.h"
#include "Error.h"

#include <atlconv.h>
#include <algorithm>
#include <climits>
#include <cstdint>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

// ---------- 编码转换 ----------

static std::string Narrow(const CString& s)
{
    CW2A utf8(s.GetString(), CP_UTF8);
    return std::string(utf8);
}

static CString Widen(const std::string& s)
{
    CA2W wide(s.c_str(), CP_UTF8);
    return CString(wide);
}

// 所有字符都属于 allowed
static bool ConsistedOf(const std::string& s, const std::string& allowed)
{
    for (unsigned char c : s)
    {
        if (allowed.find(static_cast<char>(c)) == std::string::npos)
        {
            return false;
        }
    }
    return true;
}

// 可见 ASCII（0x20 ~ 0x7E）
static bool PrintableAscii(const std::string& s)
{
    for (unsigned char c : s)
    {
        if (c < 0x20 || c > 0x7E)
        {
            return false;
        }
    }
    return true;
}

// 数字
static bool Digits(const std::string& s)
{
    return ConsistedOf(s, "0123456789");
}

// 捕获本体写到 stdout 的文本，供表格呈现
static std::string CaptureStdout(const std::function<void()>& action)
{
    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    // Windows GUI 子系统程序中 std::cout 常因无控制台而带 badbit；
    // 只换 rdbuf 不够，带错误位时 << 会被 sentry 跳过，捕获结果为空。
    std::cout.clear();
    try
    {
        action();
    }
    catch (...)
    {
        std::cout.rdbuf(old);
        throw;
    }
    std::cout.rdbuf(old);
    return oss.str();
}

// 解析本体 FinanceLog::Check() 的输出：
// 第 1 行是 "===... Finance Report ...===" 横幅，第 2 行是表头，第 3 行起是数据。
static void FinanceReportToTable(const std::string& text,
                                 std::vector<CString>& columns,
                                 std::vector<std::vector<CString>>& rows)
{
    std::istringstream in(text);
    std::string line;
    bool bannerSkipped = false;

    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        if (!bannerSkipped)
        {
            // 跳过标题横幅（含 "Finance Report" 的那一行）
            if (line.find("Finance Report") != std::string::npos)
            {
                bannerSkipped = true;
            }
            continue;
        }

        // 表头列名含空格（"Import Price"、"Sell Quant."），必须按 setw 固定宽度切分，
        // 否则会被拆成 11 列，导致 Profit / Storage 列错位为空。
        // 数据行同样按固定宽度切分；单元格超宽时按空白兜底。
        static const int widths[] = { 20, 15, 15, 15, 15, 15, 15 };
        std::vector<std::string> cells;
        size_t pos = 0;
        for (int width : widths)
        {
            size_t len = pos < line.size() ? std::min<size_t>(width, line.size() - pos) : 0;
            std::string cell = line.substr(pos, len);
            pos += len;
            // 去掉首尾空白
            size_t first = cell.find_first_not_of(" \t\r\n");
            if (first == std::string::npos)
            {
                cells.push_back(std::string());
            }
            else
            {
                size_t last = cell.find_last_not_of(" \t\r\n");
                cells.push_back(cell.substr(first, last - first + 1));
            }
        }

        if (columns.empty())
        {
            for (const auto& cell : cells)
            {
                columns.push_back(Widen(cell));
            }
        }
        else
        {
            std::vector<CString> row;
            for (const auto& cell : cells)
            {
                row.push_back(Widen(cell));
            }
            rows.push_back(std::move(row));
        }
    }
}

// ---------- 构造 ----------

GuiBackend::GuiBackend()
    : elog_(), users_(&elog_), books_(), log_("bkstolog.txt"), flog_() {}

int GuiBackend::PrivilegeLevel()
{
    if (users_.CheckPrivilege(Privilege(7))) return 7;
    if (users_.CheckPrivilege(Privilege(3))) return 3;
    if (users_.CheckPrivilege(Privilege(1))) return 1;
    return 0;
}

CString GuiBackend::CurrentUser()
{
    UserID id = users_.GetNowUserID();
    return Widen(id.value_);
}

CString GuiBackend::SelectedISBN()
{
    auto selected = books_.GetNowSelected();
    return selected.has_value() ? Widen(selected->value_) : CString();
}

// ---------- 字段校验 ----------

bool GuiBackend::Validate(FieldKind kind, const CString& text, bool optional, CString& reason)
{
    std::string s = Narrow(text);

    if (s.empty())
    {
        if (optional)
        {
            reason = L"可留空";
            return true;
        }
        reason = L"不能为空";
        return false;
    }

    auto fail = [&](const wchar_t* msg) { reason = msg; return false; };

    try
    {
        switch (kind)
        {
        case FieldKind::UserId:
        case FieldKind::Password:
        {
            if (s.size() > 30) return fail(L"长度不能超过 30");
            if (!ConsistedOf(s, "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_"))
                return fail(L"只允许数字、字母和下划线");
            if (kind == FieldKind::UserId) { (void)UserID(s); }
            else { (void)Password(s); }
            break;
        }
        case FieldKind::UserName:
        {
            if (s.size() > 30) return fail(L"长度不能超过 30");
            if (!PrintableAscii(s)) return fail(L"只允许可见 ASCII 字符");
            (void)UserName(s);
            break;
        }
        case FieldKind::Privilege:
        {
            if (s != "1" && s != "3" && s != "7") return fail(L"只能是 1 / 3 / 7");
            (void)Privilege(s);
            break;
        }
        case FieldKind::ISBN:
        {
            if (s.size() > 20) return fail(L"长度不能超过 20");
            if (!PrintableAscii(s)) return fail(L"只允许可见 ASCII 字符");
            (void)ISBN(s);
            break;
        }
        case FieldKind::BookName:
        case FieldKind::Author:
        case FieldKind::Keyword:
        case FieldKind::Keywords:
        {
            if (s.find('"') != std::string::npos) return fail(L"不能包含英文双引号");
            if (kind == FieldKind::Keyword && s.find('|') != std::string::npos)
                return fail(L"单个关键词不能包含 |");

            std::vector<char32_t> chars = DecodeUtf8(s);
            if (chars.size() > 60) return fail(L"长度不能超过 60 个字符");
            for (char32_t ch : chars)
            {
                if (!(IsHan(ch) || IsValidCharacter(ch) || IsPrintAscii(ch)))
                    return fail(L"包含不允许的字符");
            }
            // 用核心类型做最终校验（含关键词分段的重复/空段检查）
            if (kind == FieldKind::BookName) { (void)BookName(s); }
            else if (kind == FieldKind::Author) { (void)Author(s); }
            else if (kind == FieldKind::Keyword) { (void)Keyword(s); }
            else { (void)Keywords(s); }
            break;
        }
        case FieldKind::Quantity:
        {
            if (!Digits(s)) return fail(L"只能是数字");
            if (s.size() > 10) return fail(L"长度不能超过 10");
            unsigned long long q = std::stoull(s);
            if (q > INT32_MAX) return fail(L"数值不能超过 2147483647");
            if (q < 1) return fail(L"必须大于 0");
            break;
        }
        case FieldKind::Count:
        {
            if (!Digits(s)) return fail(L"只能是数字");
            if (s.size() > 10) return fail(L"长度不能超过 10");
            unsigned long long c = std::stoull(s);
            if (c > INT32_MAX) return fail(L"数值不能超过 2147483647");
            break;
        }
        case FieldKind::Price:
        case FieldKind::TotalCost:
        {
            (void)Money(s);
            break;
        }
        case FieldKind::Plain:
        default:
        {
            break;
        }
    }
    }
    catch (const BookstoreError& e)
    {
        reason = Widen(std::string("非法：") + e.message());
        return false;
    }
    catch (const std::exception& e)
    {
        reason = Widen(std::string("非法：") + e.what());
        return false;
    }

    reason = L"合法";
    return true;
}

// ---------- 命令执行 ----------

static CString BuildCommandText(CommandId id, const std::vector<CString>& args)
{
    std::vector<std::string> parts;
    switch (id)
    {
    case CommandId::Su: parts.push_back("su"); break;
    case CommandId::Logout: parts.push_back("logout"); break;
    case CommandId::CreateUser: parts.push_back("newuser"); break;
    case CommandId::Passwd: parts.push_back("passwd"); break;
    case CommandId::Delete: parts.push_back("delete"); break;
    case CommandId::ShowBooks: parts.push_back("show"); break;
    case CommandId::Buy: parts.push_back("buy"); break;
    case CommandId::Select: parts.push_back("select"); break;
    case CommandId::Modify: parts.push_back("modify"); break;
    case CommandId::Import: parts.push_back("import"); break;
    case CommandId::ShowFinance: parts.push_back("show finance"); break;
    case CommandId::Log: parts.push_back("log"); break;
    case CommandId::ReportFinance: parts.push_back("report finance"); break;
    case CommandId::ReportEmployee: parts.push_back("report employee"); break;
    }

    for (const CString& arg : args)
    {
        std::string a = Narrow(arg);
        if (!a.empty())
        {
            parts.push_back(a);
        }
    }

    std::string result;
    for (size_t i = 0; i < parts.size(); ++i)
    {
        if (i) result += ' ';
        result += parts[i];
    }
    return Widen(result);
}

GuiResult GuiBackend::Execute(CommandId id, const std::vector<CString>& args)
{
    CString commandText = BuildCommandText(id, args);
    log_.InsertCmd(users_.GetNowUserID(), Narrow(commandText));

    GuiResult result;
    try
    {
        switch (id)
        {
        case CommandId::Su:
        {
            UserID uid(Narrow(args[0]));
            std::optional<Password> passwd;
            if (!args[1].IsEmpty())
            {
                passwd = Password(Narrow(args[1]));
            }
            users_.Su(uid, passwd);
            result.message = L"登录成功。";
            break;
        }
        case CommandId::Logout:
        {
            users_.Logout();
            // 与 Server 一致：同步选择栈
            books_.selected_.resize(users_.UserCount());
            result.message = L"已注销。";
            break;
        }
        case CommandId::CreateUser:
        {
            UserID uid(Narrow(args[0]));
            Password pwd(Narrow(args[1]));
            if (args[2].IsEmpty() || args[2] == CString(L"1"))
            {
                // 顾客 {1} => 注册普通顾客（无需登录权限）
                users_.Register(uid, pwd, UserName(Narrow(args[3])));
                result.message = L"注册成功（权限 {1}）。";
            }
            else
            {
                // 填写权限 => 创建员工 {3}，需要 {3} 权限
                if (!users_.CheckPrivilege(Privilege(3)))
                {
                    throw BookstoreError("CreateUser: Unauthorized.");
                }
                users_.Useradd(uid, pwd, Privilege(Narrow(args[2])), UserName(Narrow(args[3])));
                result.message = L"创建用户成功。";
            }
            break;
        }
        case CommandId::Passwd:
        {
            UserID uid(Narrow(args[0]));
            std::optional<Password> cur;
            if (!args[1].IsEmpty())
            {
                cur = Password(Narrow(args[1]));
            }
            users_.Passwd(uid, cur, Password(Narrow(args[2])));
            result.message = L"密码修改成功。";
            break;
        }
        case CommandId::Delete:
        {
            users_.Delete(UserID(Narrow(args[0])));
            result.message = L"用户已删除。";
            break;
        }
        case CommandId::ShowBooks:
        {
            if (!users_.CheckPrivilege(Privilege(1)))
            {
                throw BookstoreError("Show: Unauthorized.");
            }
            int filled = 0;
            for (int i = 0; i < 4; ++i) { if (!args[i].IsEmpty()) ++filled; }
            if (filled > 1)
            {
                throw BookstoreError("Show: Only one filter allowed.");
            }

            std::optional<ISBN> isbn;
            std::optional<BookName> name;
            std::optional<Author> author;
            std::optional<Keyword> keyword;
            if (!args[0].IsEmpty()) isbn = ISBN(Narrow(args[0]));
            if (!args[1].IsEmpty()) name = BookName(Narrow(args[1]));
            if (!args[2].IsEmpty()) author = Author(Narrow(args[2]));
            if (!args[3].IsEmpty()) keyword = Keyword(Narrow(args[3]));

            std::vector<BookInfo> books = books_.Show(isbn, name, author, keyword);
            result.columns = { CString(L"ISBN"), CString(L"书名"), CString(L"作者"),
                               CString(L"关键词"), CString(L"单价"), CString(L"库存") };
            for (const BookInfo& b : books)
            {
                result.rows.push_back({
                    Widen(std::get<0>(b).value_),
                    Widen(std::get<1>(b).value_),
                    Widen(std::get<2>(b).value_),
                    Widen(std::get<3>(b).value_),
                    Widen(std::to_string(std::get<4>(b))),
                    Widen(std::to_string(std::get<5>(b)))
                });
            }
            result.ok = true;
            result.message = result.rows.empty() ? L"没有符合条件的图书。" : L"查询完成。";
            return result;
        }
        case CommandId::Buy:
        {
            if (!users_.CheckPrivilege(Privilege(1)))
            {
                throw BookstoreError("Buy: Unauthorized.");
            }
            ISBN isbn(Narrow(args[0]));
            Quantity q = std::stoull(Narrow(args[1]));
            Money earned = books_.Buy(isbn, q);
            flog_.Earn(isbn, earned, q);

            result.text = Widen(std::to_string(earned));
            result.message = L"购买成功，金额 " + result.text;
            break;
        }
        case CommandId::Select:
        {
            if (!users_.CheckPrivilege(Privilege(3)))
            {
                throw BookstoreError("Select: Unauthorized.");
            }
            books_.Select(ISBN(Narrow(args[0])), users_.UserCount());
            result.message = L"已选中图书。";
            break;
        }
        case CommandId::Modify:
        {
            if (!users_.CheckPrivilege(Privilege(3)))
            {
                throw BookstoreError("Modify: Unauthorized.");
            }
            int filled = 0;
            for (int i = 0; i < 5; ++i) { if (!args[i].IsEmpty()) ++filled; }
            if (filled == 0)
            {
                throw BookstoreError("Modify: No field given.");
            }

            std::optional<ISBN> isbn;
            std::optional<BookName> name;
            std::optional<Author> author;
            std::optional<Keywords> keywords;
            std::optional<Price> price;
            if (!args[0].IsEmpty()) isbn = ISBN(Narrow(args[0]));
            if (!args[1].IsEmpty()) name = BookName(Narrow(args[1]));
            if (!args[2].IsEmpty()) author = Author(Narrow(args[2]));
            if (!args[3].IsEmpty()) keywords = Keywords(Narrow(args[3]));
            if (!args[4].IsEmpty()) price = Price(Narrow(args[4]));

            books_.Modify(isbn, name, author, keywords, price, users_.UserCount());
            result.message = L"图书信息已更新。";
            break;
        }
        case CommandId::Import:
        {
            if (!users_.CheckPrivilege(Privilege(3)))
            {
                throw BookstoreError("Import: Unauthorized.");
            }
            Quantity q = std::stoull(Narrow(args[0]));
            TotalCost cost(Narrow(args[1]));
            books_.Import(q, cost, users_.UserCount());

            auto selected = books_.GetNowSelected();
            if (selected.has_value())
            {
                flog_.Spend(selected.value(), cost, q);
            }
            result.message = L"进货成功。";
            break;
        }
        case CommandId::ShowFinance:
        {
            if (!users_.CheckPrivilege(Privilege(7)))
            {
                throw BookstoreError("ShowFinance: Unauthorized.");
            }
            std::optional<long long> count;
            if (!args[0].IsEmpty())
            {
                count = std::stoull(Narrow(args[0]));
            }
            auto finance = books_.finance_rec_.Check(count);
            if (finance.has_value())
            {
                result.values.push_back(Widen(std::to_string(finance->first)));
                result.values.push_back(Widen(std::to_string(finance->second)));
            }
            else
            {
                result.values.push_back(CString(L""));
                result.values.push_back(CString(L""));
            }
            result.ok = true;
            result.message = L"财务查询完成。";
            return result;
        }
        case CommandId::Log:
        {
            if (!users_.CheckPrivilege(Privilege(7)))
            {
                throw BookstoreError("Log: Unauthorized.");
            }
            std::string text = log_.GetContent();
            result.text = Widen(text);
            result.ok = true;
            result.message = L"日志记录。";
            return result;
        }
        case CommandId::ReportFinance:
        {
            if (!users_.CheckPrivilege(Privilege(7)))
            {
                throw BookstoreError("ReportFinance: Unauthorized.");
            }
            std::string text = CaptureStdout([this]() { flog_.Check(); });
            FinanceReportToTable(text, result.columns, result.rows);
            result.ok = true;
            result.message = L"财务报表。";
            return result;
        }
        case CommandId::ReportEmployee:
        {
            if (!users_.CheckPrivilege(Privilege(7)))
            {
                throw BookstoreError("ReportEmployee: Unauthorized.");
            }
            std::string text = CaptureStdout([this]() { elog_.Show(); });
            result.text = Widen(text);
            result.ok = true;
            result.message = L"员工工作报表。";
            return result;
        }
        }

        result.ok = true;

        // 与 Server 一致：员工（非 root）的成功操作写入员工日志
        if (PrivilegeLevel() >= 3 && CurrentUser() != CString(L"root"))
        {
            elog_.Insert(users_.GetNowUserID(), Narrow(commandText));
        }
    }
    catch (const BookstoreError& e)
    {
        log_.InsertErr(e.message());
        result.ok = false;
        result.message = L"操作失败：" + Widen(e.message());
    }
    catch (const std::exception& e)
    {
        log_.InsertErr(e.what());
        result.ok = false;
        result.message = L"操作失败：" + Widen(e.what());
    }

    return result;
}
