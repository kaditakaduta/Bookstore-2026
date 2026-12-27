
// BookstoreGUIDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "BookstoreGUI.h"
#include "BookstoreGUIDlg.h"
#include "CommandDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CBookstoreGUIDlg 对话框


CBookstoreGUIDlg::CBookstoreGUIDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BOOKSTOREGUI_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CBookstoreGUIDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_USER_VALUE, m_userValue);
	DDX_Control(pDX, IDC_ISBN_VALUE, m_isbnValue);
	DDX_Control(pDX, IDC_PRIV_VALUE, m_privValue);
}

BEGIN_MESSAGE_MAP(CBookstoreGUIDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_BUTTON1, IDC_BUTTON14, &CBookstoreGUIDlg::OnCommandButton)
END_MESSAGE_MAP()


// CBookstoreGUIDlg 消息处理程序

void CBookstoreGUIDlg::InitCommands()
{
	m_commands.clear();

	// ---- 用户系统指令 ----
	{
		CommandDef def;
		def.id = CommandId::Su;
		def.title = L"切换用户 (su)";
		def.dialogId = IDD_CMD_SU;
		def.output = OutputKind::None;
		def.requiredPrivilege = 0;
		def.fields = {
			{ FieldKind::UserId, false, L"" },
			{ FieldKind::Password, true, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Logout;
		def.title = L"注销 (logout)";
		def.dialogId = IDD_CMD_LOGOUT;
		def.output = OutputKind::None;
		def.requiredPrivilege = 1;
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::CreateUser;
		def.title = L"新建用户 (register / useradd)";
		def.dialogId = IDD_CMD_CREATEUSER;
		def.output = OutputKind::None;
		def.requiredPrivilege = 0;
		// 权限由对话框中的单选按钮（顾客 {1} / 员工 {3}）提供
		def.fields = {
			{ FieldKind::UserId, false, L"" },
			{ FieldKind::Password, false, L"" },
			{ FieldKind::UserName, false, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Passwd;
		def.title = L"修改密码 (passwd)";
		def.dialogId = IDD_CMD_PASSWD;
		def.output = OutputKind::None;
		def.requiredPrivilege = 1;
		def.fields = {
			{ FieldKind::UserId, false, L"" },
			{ FieldKind::Password, true, L"" },
			{ FieldKind::Password, false, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Delete;
		def.title = L"删除用户 (delete)";
		def.dialogId = IDD_CMD_DELETE;
		def.output = OutputKind::None;
		def.requiredPrivilege = 7;
		def.fields = {
			{ FieldKind::UserId, false, L"" }
		};
		m_commands.push_back(def);
	}

	// ---- 图书系统指令 ----
	{
		CommandDef def;
		def.id = CommandId::ShowBooks;
		def.title = L"查询图书 (show)";
		def.dialogId = IDD_CMD_SHOWBOOKS;
		def.output = OutputKind::Table;
		def.requiredPrivilege = 1;
		def.fields = {
			{ FieldKind::ISBN, true, L"" },
			{ FieldKind::BookName, true, L"" },
			{ FieldKind::Author, true, L"" },
			{ FieldKind::Keyword, true, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Buy;
		def.title = L"购买图书 (buy)";
		def.dialogId = IDD_CMD_BUY;
		def.output = OutputKind::SingleEdit;
		def.requiredPrivilege = 1;
		def.fields = {
			{ FieldKind::ISBN, false, L"" },
			{ FieldKind::Quantity, false, L"1" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Select;
		def.title = L"选择图书 (select)";
		def.dialogId = IDD_CMD_SELECT;
		def.output = OutputKind::None;
		def.requiredPrivilege = 3;
		def.fields = {
			{ FieldKind::ISBN, false, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Modify;
		def.title = L"修改图书信息 (modify)";
		def.dialogId = IDD_CMD_MODIFY;
		def.output = OutputKind::None;
		def.requiredPrivilege = 3;
		def.fields = {
			{ FieldKind::ISBN, true, L"" },
			{ FieldKind::BookName, true, L"" },
			{ FieldKind::Author, true, L"" },
			{ FieldKind::Keywords, true, L"" },
			{ FieldKind::Price, true, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Import;
		def.title = L"图书进货 (import)";
		def.dialogId = IDD_CMD_IMPORT;
		def.output = OutputKind::None;
		def.requiredPrivilege = 3;
		def.fields = {
			{ FieldKind::Quantity, false, L"1" },
			{ FieldKind::TotalCost, false, L"" }
		};
		m_commands.push_back(def);
	}

	// ---- 日志系统指令 ----
	{
		CommandDef def;
		def.id = CommandId::ShowFinance;
		def.title = L"显示财务信息 (show finance)";
		def.dialogId = IDD_CMD_SHOWFINANCE;
		def.output = OutputKind::FinanceEdit;
		def.requiredPrivilege = 7;
		def.fields = {
			{ FieldKind::Count, true, L"" }
		};
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::Log;
		def.title = L"显示日志 (log)";
		def.dialogId = IDD_CMD_LOG;
		def.output = OutputKind::MultiEdit;
		def.requiredPrivilege = 7;
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::ReportFinance;
		def.title = L"财务报表 (report finance)";
		def.dialogId = IDD_CMD_REPORTFINANCE;
		def.output = OutputKind::Table;
		def.requiredPrivilege = 7;
		m_commands.push_back(def);
	}
	{
		CommandDef def;
		def.id = CommandId::ReportEmployee;
		def.title = L"员工工作报表 (report employee)";
		def.dialogId = IDD_CMD_REPORTEMPLOYEE;
		def.output = OutputKind::MultiEdit;
		def.requiredPrivilege = 7;
		m_commands.push_back(def);
	}
}

void CBookstoreGUIDlg::RefreshStatus()
{
	CString user = m_backend.CurrentUser();
	CString isbn = m_backend.SelectedISBN();
	m_userValue.SetWindowText(user.IsEmpty() ? CString(L"<游客>") : user);
	m_isbnValue.SetWindowText(isbn.IsEmpty() ? CString(L"<未选中>") : isbn);

	int priv = m_backend.PrivilegeLevel();
	CString privText;
	switch (priv)
	{
	case 7: privText = L"7 - 店主"; break;
	case 3: privText = L"3 - 员工"; break;
	case 1: privText = L"1 - 顾客"; break;
	default: privText = L"0 - 游客"; break;
	}
	m_privValue.SetWindowText(privText);

	// 核心要求：在主窗口中直接禁用当前权限无法执行的按钮
	for (size_t i = 0; i < m_commands.size(); ++i)
	{
		UINT buttonId = IDC_BUTTON1 + static_cast<UINT>(i);
		CWnd* button = GetDlgItem(buttonId);
		if (button == nullptr)
		{
			continue;
		}

		bool enabled = priv >= m_commands[i].requiredPrivilege;

		// 修改 / 进货 依赖“当前选中图书”，未选中时禁用
		if (enabled && isbn.IsEmpty() &&
			(m_commands[i].id == CommandId::Modify || m_commands[i].id == CommandId::Import))
		{
			enabled = false;
		}

		button->EnableWindow(enabled);
	}
}

BOOL CBookstoreGUIDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	InitCommands();
	RefreshStatus();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CBookstoreGUIDlg::OnCommandButton(UINT nID)
{
	size_t index = static_cast<size_t>(nID - IDC_BUTTON1);
	if (index >= m_commands.size())
	{
		return;
	}

	if (m_backend.PrivilegeLevel() < m_commands[index].requiredPrivilege)
	{
		return;
	}

	CCommandDlg dlg(m_commands[index], &m_backend, this);
	dlg.DoModal();

	// 命令可能改变了登录状态或选中图书，刷新主窗口
	RefreshStatus();
}

void CBookstoreGUIDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CBookstoreGUIDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CBookstoreGUIDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}
