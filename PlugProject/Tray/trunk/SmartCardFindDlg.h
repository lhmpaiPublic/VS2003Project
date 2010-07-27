#if !defined	__PROGRESSDLG__
#define			__PROGRESSDLG__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


// CSmartCardFindDlg 대화 상자입니다.

class CTrayDlg;
class CSmartCardFindDlg : public CDialog
{
	DECLARE_DYNAMIC(CSmartCardFindDlg)

public:
	CSmartCardFindDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSmartCardFindDlg();

	CTrayDlg* pTray;
	CSkinProgress* m_poSkinProgress;
	int progress;
	//쓰래드 이벤트
	BOOL Sus;
	HANDLE EVent;
	HANDLE hSmtThread;
	int		bProgress;
	DWORD  loopTime;
	BOOL Start(void);
	BOOL Stop(void);
	void Suspend();
	void Resume();
	BOOL RunProgress(int option);
	BOOL StepProgress(int progress);
	static DWORD WINAPI DevFindThreadProc(LPVOID param);
	BOOL SetDevFind();
	BOOL DevFind();
	BOOL StopDevFind();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_TRAY_PROGRESS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonCancel();
};
#endif //__PROGRESSDLG__