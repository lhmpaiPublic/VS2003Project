#if !defined(AFX_TABMODIFY_H__49C513B6_7299_40BE_B952_AE1701432B25__INCLUDED_)
#define AFX_TABMODIFY_H__49C513B6_7299_40BE_B952_AE1701432B25__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TabModify.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTabModify dialog

class CTabModify : public CDialog
{
// Construction
public:
	GLDATA* GL;
	CString m_date;
	//CString PinCheck();
	//CString AccessFlag(CString sendpin);
	//PCSCControl m_SCardControl;
	CTabModify(CWnd* pParent = NULL);   // standard constructor
	BOOL ChangePin();
	BOOL AccessFlag(CString sendpin);
	CString PWSCheck();
	BOOL BeforePWSCheck(CString pw);
	BOOL BeforePWSSave(CString pw);

// Dialog Data
	//{{AFX_DATA(CTabModify)
	enum { IDD = IDD_DIALOG_MODYFY };
	CString	m_editNewPass;
	CString	m_editPass;
	CString	m_editRePass;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTabModify)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTabModify)
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	//패스워드를 사용할수 있는 가를 먼저 검사한다(8자리인가 특수문자를 썻는가 0으로 시작하는 가등등)
	bool checkSCardPWD(CString oldpass, CString newpass, CString repass);
	//특수문자가 있는가 검사하는 함수다
	bool specialletters(CString tex);
	//Applet 패스워드를 바꾼다
	BOOL ChangeAppletPWD(CString oldpass, CString newpass);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TABMODIFY_H__49C513B6_7299_40BE_B952_AE1701432B25__INCLUDED_)
