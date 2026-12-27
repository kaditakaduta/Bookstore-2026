// CommandDlg.cpp: 通用命令子对话框 实现文件
//

#include "pch.h"
#include "framework.h"
#include "BookstoreGUI.h"
#include "CommandDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CCommandDlg::CCommandDlg(const CommandDef& def, GuiBackend* backend, CWnd* pParent)
    : CDialogEx(def.dialogId, pParent), m_def(def), m_backend(backend), m_closing(false) {}

void CCommandDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);

    // 只绑定该对话框资源里实际存在的控件
    const int n = FieldCount();
    for (int i = 0; i < n; ++i)
    {
        DDX_Control(pDX, IDC_FIELD_EDIT_1 + i, m_edits[i]);
        DDX_Control(pDX, IDC_FIELD_VALID_1 + i, m_validity[i]);
    }
    DDX_Control(pDX, IDC_CMD_STATUS, m_status);

    switch (m_def.output)
    {
    case OutputKind::Table:
        DDX_Control(pDX, IDC_RESULT_TABLE, m_result);
        break;
    case OutputKind::SingleEdit:
    case OutputKind::MultiEdit:
        DDX_Control(pDX, IDC_OUTPUT_EDIT, m_outputEdit);
        break;
    case OutputKind::FinanceEdit:
        DDX_Control(pDX, IDC_INCOME_EDIT, m_incomeEdit);
        DDX_Control(pDX, IDC_EXPENSE_EDIT, m_expenseEdit);
        break;
    case OutputKind::None:
    default:
        break;
    }
}

BEGIN_MESSAGE_MAP(CCommandDlg, CDialogEx)
    ON_CONTROL_RANGE(EN_CHANGE, IDC_FIELD_EDIT_1, IDC_FIELD_EDIT_5, &CCommandDlg::OnFieldChanged)
END_MESSAGE_MAP()

BOOL CCommandDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    const int count = FieldCount();

    for (int i = 0; i < count; ++i)
    {
        const FieldDef& field = m_def.fields[i];
        if (!field.defaultValue.IsEmpty())
        {
            m_edits[i].SetWindowText(field.defaultValue);
        }
        if (field.kind == FieldKind::Password)
        {
            m_edits[i].ModifyStyle(0, ES_PASSWORD);
        }
        RefreshValidity(i);
    }

    if (m_def.output == OutputKind::Table)
    {
        m_result.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    }

    // 新建用户：useradd 要求当前权限 > 目标权限，因此只有 {7} 能创建员工 {3}
    if (m_def.id == CommandId::CreateUser)
    {
        const bool canCreateEmployee = m_backend->PrivilegeLevel() > 3;
        CWnd* pEmployeeRadio = GetDlgItem(IDC_PRIV_EMPLOYEE);
        if (pEmployeeRadio != nullptr)
        {
            pEmployeeRadio->EnableWindow(canCreateEmployee ? TRUE : FALSE);
        }
        if (!canCreateEmployee && IsDlgButtonChecked(IDC_PRIV_EMPLOYEE) == BST_CHECKED)
        {
            CheckDlgButton(IDC_PRIV_CUSTOMER, BST_CHECKED);
        }
    }

    // 日志窗口无需点击执行：打开即显示，并锁定输入（保留“关闭”按钮）
    if (m_def.id == CommandId::Log)
    {
        RunCommand();
    }
    return TRUE;
}

void CCommandDlg::OnFieldChanged(UINT nID)
{
    int index = static_cast<int>(nID - IDC_FIELD_EDIT_1);
    if (index >= 0 && index < FieldCount())
    {
        RefreshValidity(index);
    }
}

void CCommandDlg::RefreshValidity(int index)
{
    CString text;
    m_edits[index].GetWindowText(text);

    CString reason;
    bool ok = GuiBackend::Validate(m_def.fields[index].kind, text,
                                   m_def.fields[index].optional, reason);
    m_validity[index].SetWindowText(CString(ok ? L"✓ " : L"✗ ") + reason);
}

bool CCommandDlg::AllValid() const
{
    for (int i = 0; i < FieldCount(); ++i)
    {
        CString text;
        m_edits[i].GetWindowText(text);
        CString reason;
        if (!GuiBackend::Validate(m_def.fields[i].kind, text, m_def.fields[i].optional, reason))
        {
            return false;
        }
    }
    return true;
}

std::vector<CString> CCommandDlg::CollectArgs() const
{
    std::vector<CString> args;
    for (int i = 0; i < FieldCount(); ++i)
    {
        CString text;
        m_edits[i].GetWindowText(text);
        args.push_back(text);
    }
    // 单选按钮的权限值插入第 3 个参数位置，保持后端 newuser 的参数顺序
    if (m_def.id == CommandId::CreateUser)
    {
        args.insert(args.begin() + 2,
                    IsDlgButtonChecked(IDC_PRIV_EMPLOYEE) == BST_CHECKED ? CString(L"3") : CString(L"1"));
    }
    return args;
}

void CCommandDlg::ShowResult(const GuiResult& result)
{
    switch (m_def.output)
    {
    case OutputKind::Table:
    {
        m_result.DeleteAllItems();
        while (m_result.DeleteColumn(0)) {}

        for (int i = 0; i < static_cast<int>(result.columns.size()); ++i)
        {
            m_result.InsertColumn(i, result.columns[i], LVCFMT_LEFT, 100);
        }
        for (size_t r = 0; r < result.rows.size(); ++r)
        {
            int row = m_result.InsertItem(static_cast<int>(r), result.rows[r][0]);
            for (size_t c = 1; c < result.rows[r].size(); ++c)
            {
                m_result.SetItemText(row, static_cast<int>(c), result.rows[r][c]);
            }
        }
        if (m_result.GetHeaderCtrl() != nullptr)
        {
            for (int i = 0; i < m_result.GetHeaderCtrl()->GetItemCount(); ++i)
            {
                m_result.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
            }
        }
        break;
    }
    case OutputKind::SingleEdit:
        m_outputEdit.SetWindowText(result.text);
        break;
    case OutputKind::MultiEdit:
    {
        // Windows 多行 EDIT 只认 CRLF；stdout 捕获的是裸 LF，需统一转换
        CString text = result.text;
        text.Replace(L"\r\n", L"\n");
        text.Replace(L"\n", L"\r\n");
        m_outputEdit.SetWindowText(text);
        break;
    }
    case OutputKind::FinanceEdit:
        m_incomeEdit.SetWindowText(result.values.size() > 0 ? result.values[0] : CString(L""));
        m_expenseEdit.SetWindowText(result.values.size() > 1 ? result.values[1] : CString(L""));
        break;
    case OutputKind::None:
    default:
        break;
    }
}

void CCommandDlg::LockExceptClose()
{
    m_closing = true;

    // 成功后禁用除“关闭”以外的所有控件，窗口保持打开，禁止重复操作。
    // 只读的输出编辑框与结果表格保留启用，以便滚动、查看、复制查询结果。
    CWnd* pChild = GetWindow(GW_CHILD);
    while (pChild != nullptr)
    {
        const int ctrlId = pChild->GetDlgCtrlID();
        if (ctrlId != IDCANCEL && ctrlId != IDC_OUTPUT_EDIT && ctrlId != IDC_RESULT_TABLE)
        {
            pChild->EnableWindow(FALSE);
        }
        pChild = pChild->GetWindow(GW_HWNDNEXT);
    }
}

void CCommandDlg::RunCommand()
{
    if (m_closing)
    {
        return;
    }

    if (!AllValid())
    {
        m_status.SetWindowText(L"输入不合法，请检查标有 ✗ 的字段。");
        MessageBox(L"存在不合法的字段，请修正后再执行。", m_def.title, MB_ICONWARNING);
        return;
    }

    GuiResult result = m_backend->Execute(m_def.id, CollectArgs());
    m_status.SetWindowText(CString(result.ok ? L"✓ " : L"✗ ") + result.message);

    if (!result.ok)
    {
        return;   // 失败时保持可操作，方便修正
    }

    ShowResult(result);
    LockExceptClose();
}

void CCommandDlg::OnOK()
{
    RunCommand();
}
