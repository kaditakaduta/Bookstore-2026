// CommandDlg.h: 通用命令子对话框
//
// 每条命令对应一个独立的静态对话框资源，控件位置全部在资源编辑器中排好。
// 本类只用 DDX 绑定，不在运行时创建或移动任何控件。

#pragma once

#include "pch.h"
#include "GuiBackend.h"

class CCommandDlg : public CDialogEx
{
public:
    CCommandDlg(const CommandDef& def, GuiBackend* backend, CWnd* pParent = nullptr);

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();

    afx_msg void OnFieldChanged(UINT nID);

    DECLARE_MESSAGE_MAP()

private:
    static const int MAX_FIELDS = 5;

    CommandDef m_def;
    GuiBackend* m_backend;
    bool m_closing = false;      // 成功后锁定，禁止重复操作

    CEdit m_edits[MAX_FIELDS];
    CStatic m_validity[MAX_FIELDS];

    CListCtrl m_result;
    CEdit m_outputEdit;          // 单值 / 多行日志
    CEdit m_incomeEdit;
    CEdit m_expenseEdit;
    CStatic m_status;

    int FieldCount() const { return static_cast<int>(m_def.fields.size()); }

    void RefreshValidity(int index);
    bool AllValid() const;
    std::vector<CString> CollectArgs() const;
    void RunCommand();
    void ShowResult(const GuiResult& result);
    void LockExceptClose();
};
