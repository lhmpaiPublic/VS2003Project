#if !defined(AFX_POPSECURITYDLG_H__AF206F82_2AD2_495D_AC00_9C48931CB8A4__INCLUDED_)
#define AFX_POPSECURITYDLG_H__AF206F82_2AD2_495D_AC00_9C48931CB8A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopSecurityDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityDlg dialog

class CPopSecurityDlg : public CDialog
{
// Construction
public:
	bool flag;
	CPopSecurityDlg(CWnd* pParent = NULL);   // standard constructor

	CSVMassangerDlg *SVdlg;
// Dialog Data
	//{{AFX_DATA(CPopSecurityDlg)
	enum { IDD = IDD_DIALOG_SECURITYDLG };
	CHoverButton	m_ButtonOK;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopSecurityDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPopSecurityDlg)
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

#endif // !defined(AFX_POPSECURITYDLG_H__AF206F82_2AD2_495D_AC00_9C48931CB8A4__INCLUDED_)
