#pragma once


// CTrayOptionDlg 대화 상자입니다.

class CTrayOptionDlg : public CDialog
{
	DECLARE_DYNAMIC(CTrayOptionDlg)

public:
	CTrayOptionDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CTrayOptionDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TRAYOPTIONDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg void OnBnClickedCheckTopmost();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};
