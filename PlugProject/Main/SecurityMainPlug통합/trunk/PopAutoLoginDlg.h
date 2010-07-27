#if !defined(AFX_POPAUTOLOGINDLG_H__6242DA4A_4C96_468B_84B5_796B0EE85EC9__INCLUDED_)
#define AFX_POPAUTOLOGINDLG_H__6242DA4A_4C96_468B_84B5_796B0EE85EC9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopAutoLoginDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopAutoLoginDlg dialog

#include "HoverButton.h"

class CPopAutoLoginDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	bool m_bAutoLoginCheck;
	CString m_Pass;
	CString m_ID;
	CPopAutoLoginDlg(CWnd* pParent = NULL);   // standard constructor
	bool flag;
// Dialog Data
	//{{AFX_DATA(CPopAutoLoginDlg)
	enum { IDD = IDD_DIALOG_AUTOLOGIN };
	CStatic	m_staticBackFalse;
	CStatic	m_staticBack;
	CHoverButton	m_ButtonClose;
	CEdit	m_editRetryPass;
	CEdit	m_editPass;
	CEdit	m_editID;
	CHoverButton	m_ButtonSave;
	CHoverButton	m_ButtonCancel;
	//}}AFX_DATA
	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopAutoLoginDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPopAutoLoginDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonSave();
	afx_msg void OnButtonCancel();
	//afx_msg void OnActivateApp(BOOL bActive, HTASK hTask);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPAUTOLOGINDLG_H__6242DA4A_4C96_468B_84B5_796B0EE85EC9__INCLUDED_)
