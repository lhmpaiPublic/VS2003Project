#if !defined(AFX_POPCERTIGUIDE_H__E207E3BB_ED40_418E_9774_B3B561EC513D__INCLUDED_)
#define AFX_POPCERTIGUIDE_H__E207E3BB_ED40_418E_9774_B3B561EC513D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopCertiGuide.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopCertiGuide dialog

class CPopCertiGuide : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	bool flag;
	CPopCertiGuide(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopCertiGuide)
	enum { IDD = IDD_DIALOG_CERTIGUIDE };
	CHoverButton	m_ButtonOK;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopCertiGuide)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPopCertiGuide)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPCERTIGUIDE_H__E207E3BB_ED40_418E_9774_B3B561EC513D__INCLUDED_)
