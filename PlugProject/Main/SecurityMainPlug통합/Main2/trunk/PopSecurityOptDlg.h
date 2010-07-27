#if !defined(AFX_POPSECURITYOPTDLG_H__742109D1_611A_4893_A06A_2878FC5EA65A__INCLUDED_)
#define AFX_POPSECURITYOPTDLG_H__742109D1_611A_4893_A06A_2878FC5EA65A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PopSecurityOptDlg.h : header file
//
#include "HoverButton.h"
#include "PictureEx.h"
#include "afxwin.h"

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityOptDlg dialog

class CPopSecurityOptDlg : public CDialog
{
// Construction
public:
	CSVMassangerDlg *SVdlg;
	bool flag;
	CPictureEx m_PictureEx;
	CString m_FilePathName;
	CPopSecurityOptDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPopSecurityOptDlg)
	enum { IDD = IDD_DIALOG_POPSECURITYDLG };
	CButton	m_ButtonFind;
	CHoverButton	m_ButtonOK;
	int		m_RadioLock;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPopSecurityOptDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPopSecurityOptDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnRadioOk();
	afx_msg void OnRadioCancel();
	afx_msg void OnButtonFind();
	afx_msg void OnPaint();
	virtual void OnCancel();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CButton m_cSet;
	CEdit m_cFindEdit;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POPSECURITYOPTDLG_H__742109D1_611A_4893_A06A_2878FC5EA65A__INCLUDED_)
