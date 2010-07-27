#if !defined(AFX_POPCARDINFODLG_H__1F3D4EB9_22B0_4782_B0AF_29D8F8C7798A__INCLUDED_)
#define AFX_POPCARDINFODLG_H__1F3D4EB9_22B0_4782_B0AF_29D8F8C7798A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopCardInfoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopCardInfoDlg dialog
#include "HoverButton.h"

class CPopCardInfoDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	GLDATA* GL;
	bool flag;
	CString Chipnum, AppVersion, SCardInfo;
	CString CardDivision(int kind , CString code);
	bool showflag;
	CPopCardInfoDlg(CWnd* pParent = NULL);   // standard constructor
	void Command();

// Dialog Data
	//{{AFX_DATA(CPopCardInfoDlg)
	enum { IDD = IDD_DIALOG_CARDINFO };
	CEdit	m_EditIssue;
	CEdit	m_EditCooper;
	CEdit	m_EditChipnum;
	CEdit	m_EditCardkind;
	CEdit	m_EditApp;
	CHoverButton	m_ButtonOK;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopCardInfoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPopCardInfoDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPCARDINFODLG_H__1F3D4EB9_22B0_4782_B0AF_29D8F8C7798A__INCLUDED_)
