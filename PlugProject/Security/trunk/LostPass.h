#if !defined(AFX_LOSTPASS_H__DD952446_D076_441E_B7C9_7921F3192A24__INCLUDED_)
#define AFX_LOSTPASS_H__DD952446_D076_441E_B7C9_7921F3192A24__INCLUDED_

#include "HoverButton.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LostPass.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLostPass dialog

class CLostPass : public CDialog
{
// Construction
public:
	void RegistFunc();
	CString CheckPassword(CString pin);
	CLostPass(CWnd* pParent = NULL);   // standard constructor
	BOOL m_exitflag;

// Dialog Data
	//{{AFX_DATA(CLostPass)
	enum { IDD = IDD_DIALOG_LOSTPASS };
	CHoverButton	m_buttonOK;
	CString	m_editPass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLostPass)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSecurityDlg* Scudlg;
	// Generated message map functions
	//{{AFX_MSG(CLostPass)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOSTPASS_H__DD952446_D076_441E_B7C9_7921F3192A24__INCLUDED_)
