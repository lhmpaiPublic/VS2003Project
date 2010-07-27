#if !defined(AFX_POPCUSTOMDLG_H__38458B1B_5439_4CFC_847B_0D705744B207__INCLUDED_)
#define AFX_POPCUSTOMDLG_H__38458B1B_5439_4CFC_847B_0D705744B207__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopCustomDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopCustomDlg dialog
#include "LBListBox.h"
#include "ScardInfo.h"	// Added by ClassView
#include "IdPassChage.h"	// Added by ClassView

class CPopCustomDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	GLDATA* GL;
	CPopCustomDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopCustomDlg)
	enum { IDD = IDD_DIALOG_CUSTOMER };
	CLBListBox	m_List;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopCustomDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	IdPassChage m_IdPassChange;
//	CScardInfo m_CardInfo;

	// Generated message map functions
	//{{AFX_MSG(CPopCustomDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	afx_msg LRESULT OnSelChangeListBox(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPCUSTOMDLG_H__38458B1B_5439_4CFC_847B_0D705744B207__INCLUDED_)
