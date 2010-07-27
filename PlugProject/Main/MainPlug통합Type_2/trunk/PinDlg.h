#if !defined(AFX_PINDLG_H__EBC17C42_8700_4F3A_BB2E_BEF47E45BEB2__INCLUDED_)
#define AFX_PINDLG_H__EBC17C42_8700_4F3A_BB2E_BEF47E45BEB2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PinDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPinDlg dialog

class CSVMassangerDlg;
class CPinDlg : public CDialog
{
// Construction
public:
	CRgn m_Rgn;
	CSVMassangerDlg *SVdlg;
	CTabResistDlg m_ResistDlg;
	BOOL m_exitflag;
	CPinDlg(CWnd* pParent = NULL);   // standard constructor
	~CPinDlg();
	BOOL PinCheck1(CString edittext);
	BOOL PinLogin(CString pass);
	BOOL BeforePWSCheck(CString pw);
	CString PWSCheck();

// Dialog Data
	//{{AFX_DATA(CPinDlg)
	enum { IDD = IDD_DIALOG_PIN };
	CEdit	m_PinControl;
	CHoverButton	m_ButtonModify;
	CHoverButton	m_ButtonPin;
	CString	m_editPin;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPinDlg)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	void PinCrypt(CString pin);
	// Generated message map functions
	//{{AFX_MSG(CPinDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnButtonModify();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg void OnTimer(UINT nIDEvent);
	int alpha;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PINDLG_H__EBC17C42_8700_4F3A_BB2E_BEF47E45BEB2__INCLUDED_)
