#if !defined(AFX_POPCARDDLG_H__74C28748_B1D2_47CE_BC84_CC973A133B87__INCLUDED_)
#define AFX_POPCARDDLG_H__74C28748_B1D2_47CE_BC84_CC973A133B87__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopCardDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopCardDlg dialog
#include "LBListBox.h"
#include "PopAutoLoginDlg.h"	// Added by ClassView
#include "IdPassChage.h"	// Added by ClassView

class CPopCardDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	GLDATA* GL;
	CPopCardDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopCardDlg)
	enum { IDD = IDD_DIALOG_CARD };
	CLBListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopCardDlg)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	IdPassChage m_IdPassChange;
	CPopAutoLoginDlg m_AutoLoginDlg;

	// Generated message map functions
	//{{AFX_MSG(CPopCardDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPCARDDLG_H__74C28748_B1D2_47CE_BC84_CC973A133B87__INCLUDED_)
