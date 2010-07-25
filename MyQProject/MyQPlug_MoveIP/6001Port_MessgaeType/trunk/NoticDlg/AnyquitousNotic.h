#pragma once


// CAnyquitousNoticDlg 대화 상자입니다.
class CWTLIExplorer;
class CAnyquitousNoticDlg : public CDialog
{
	DECLARE_DYNAMIC(CAnyquitousNoticDlg)

public:
	CAnyquitousNoticDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAnyquitousNoticDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ANYQUITOUSNOTIC };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	BYTE flag;
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButton1();
	void ActiveNotic();
	void CloseNotic();
	CWTLIExplorer* pBrowser;
	BOOL bWindowCreate;
	static CString NoticFiles;
	afx_msg void OnTimer(UINT nIDEvent);
	int urlcount;
};
