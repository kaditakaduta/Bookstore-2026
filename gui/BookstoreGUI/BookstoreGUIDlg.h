
// BookstoreGUIDlg.h: 头文件
//

#pragma once

#include "GuiBackend.h"

#include <vector>

// CBookstoreGUIDlg 对话框
class CBookstoreGUIDlg : public CDialogEx
{
// 构造
public:
	CBookstoreGUIDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_BOOKSTOREGUI_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// GUI 后端：接管 Server 与 main 的职责
	GuiBackend m_backend;

	// 14 个按钮对应的命令定义
	std::vector<CommandDef> m_commands;

	// 状态显示
	CStatic m_userValue;
	CStatic m_isbnValue;
	CStatic m_privValue;

	void InitCommands();
	void RefreshStatus();

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnCommandButton(UINT nID);
	DECLARE_MESSAGE_MAP()
};
