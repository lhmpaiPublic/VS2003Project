#if !defined(AFX_POPPOINTDLG_H__C0AD210C_A3CF_4129_BCBA_7F827EC7E47F__INCLUDED_)
#define AFX_POPPOINTDLG_H__C0AD210C_A3CF_4129_BCBA_7F827EC7E47F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopPointDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopPointDlg dialog
#include "LBListBox.h"
#include "IdPassChage.h"	// Added by ClassView

class CPopPointDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	GLDATA* GL;
	CPopPointDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopPointDlg)
	enum { IDD = IDD_DIALOG_POINT };
	CLBListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopPointDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	IdPassChage m_IdPassChange;

	// Generated message map functions
	//{{AFX_MSG(CPopPointDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPPOINTDLG_H__C0AD210C_A3CF_4129_BCBA_7F827EC7E47F__INCLUDED_)
