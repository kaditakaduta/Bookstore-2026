// GuiBackend.h: GUI 与本体之间的桥接层
//
// 设计说明：
//   GUI 直接持有与 Server 相同的五个核心对象，接管 Server 的命令分发与 main 的生命周期。
//   前端只通过本文件与本体沟通，不侵入核心的业务逻辑；所有校验最终都复用核心类型
//   (UserID / ISBN / Money / Keywords ...) 的构造函数，保证与 CLI 完全一致。

#pragma once

#include "pch.h"
#include "Log.h"   // Log.h 已包含 Users.h 与 Books.h

#include <string>
#include <vector>

// 输入字段的校验种类
enum class FieldKind
{
    UserId,
    Password,
    UserName,
    Privilege,
    ISBN,
    BookName,
    Author,
    Keyword,
    Keywords,
    Quantity,
    Price,
    TotalCost,
    Count,
    Plain
};

// 一个输入字段的定义（标签文字与初始提示写在 .rc 中，这里只描述校验行为）
struct FieldDef
{
    FieldKind kind = FieldKind::Plain;
    bool optional = false;
    CString defaultValue;
};

// 一条命令的 id
enum class CommandId
{
    Su,
    Logout,
    CreateUser,
    Passwd,
    Delete,
    ShowBooks,
    Buy,
    Select,
    Modify,
    Import,
    ShowFinance,
    Log,
    ReportFinance,
    ReportEmployee
};

// 命令结果的呈现方式
enum class OutputKind
{
    None,         // 无输出
    Table,        // 表格（show / 报表）
    SingleEdit,   // 单个只读编辑框（buy）
    FinanceEdit,  // 两个只读编辑框：收入、支出（show finance）
    MultiEdit     // 多行只读编辑框（log）
};

// 一条命令的定义
struct CommandDef
{
    CommandId id = CommandId::Su;
    CString title;
    UINT dialogId = 0;           // 该命令专用的静态对话框资源 ID
    int requiredPrivilege = 0;   // 0 / 1 / 3 / 7
    OutputKind output = OutputKind::None;
    std::vector<FieldDef> fields;
};

// 命令执行结果
struct GuiResult
{
    bool ok = false;
    CString message;
    CString text;                       // 文本输出（buy / log）
    std::vector<CString> values;        // 简单字段输出（show finance: 收入、支出）
    std::vector<CString> columns;       // 表格表头
    std::vector<std::vector<CString>> rows;
};

// GUI 后端桥接层
class GuiBackend
{
    EmployeeLog elog_;
    UserManager users_;
    BookManager books_;
    Log log_;
    FinanceLog flog_;

public:
    GuiBackend();

    // 主窗口状态
    int PrivilegeLevel();
    CString CurrentUser();
    CString SelectedISBN();

    // 字段合法性检查：合法时 reason 为 "合法"，否则为具体原因
    static bool Validate(FieldKind kind, const CString& text, bool optional, CString& reason);

    // 执行命令（参数顺序与 CommandDef.fields 一致）
    GuiResult Execute(CommandId id, const std::vector<CString>& args);
};
