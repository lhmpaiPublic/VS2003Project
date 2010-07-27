#if !defined(AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_)
#define AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// CSecurityPassDlg 대화 상자입니다.

class CSecurityPassDlg : public CDialog
{
	DECLARE_DYNAMIC(CSecurityPassDlg)

public:
	CSecurityPassDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSecurityPassDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SECURITYPASSPIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL flag;
	CHoverButton m_buttonOK;
	virtual BOOL OnInitDialog();
	BOOL PinCheck();
protected:
	virtual void OnOK();
public:
	CString m_strPass;
	void Memorylogin(CString pass);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSWORDDLG_H__D173DE97_2A7C_48BF_984D_81CD9D21A18F__INCLUDED_)
