#if !defined(AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_)
#define AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_

#include "PCSCControl.h"	// Added by ClassView
#include "HoverButton.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PasswordDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg dialog
class CSecurityDlg;
class CPasswordDlg : public CDialog
{
// Construction
public:
	CString RegFunc();
	//void RegistFunc();
	BOOL m_exitflag;
	CPasswordDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPasswordDlg)
	enum { IDD = IDD_DIALOG_PASSWORD };
	CHoverButton	m_buttonOK;
	CString	m_editPass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPasswordDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL PinCheck();
	CSecurityDlg* Scudlg;
//	PCSCControl *m_SCardControl;

	// Generated message map functions
	//{{AFX_MSG(CPasswordDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_)
