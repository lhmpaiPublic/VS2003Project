#if !defined(AFX_TABRESISTDLG_H__1AB02843_33FA_4F31_BB41_D106D368297E__INCLUDED_)
#define AFX_TABRESISTDLG_H__1AB02843_33FA_4F31_BB41_D106D368297E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabResistDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTabResistDlg dialog
#include "XTabCtrl.h"
class CXTabCtrl;
class CTabModify;
class CTabResist;
class CSVMassangerDlg;
class CTabResistDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	CTabModify* m_tabModify;
	CTabResist* m_tabResist;
	CTabResistDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTabResistDlg)
	enum { IDD = IDD_DIALOG_TABRESISTDLG };
	CXTabCtrl	m_tabctrl;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabResistDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTabResistDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnClose();
	afx_msg void OnSelchangingTab1(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	BOOL bvisible;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABRESISTDLG_H__1AB02843_33FA_4F31_BB41_D106D368297E__INCLUDED_)
