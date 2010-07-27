#if !defined(AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_)
#define AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


// CSecurityDlg 대화 상자입니다.

class CSecurityDlg : public CDialog
{
	DECLARE_DYNAMIC(CSecurityDlg)
typedef int (WINAPI *FuncSetHookingMode)(BOOL command);
public:
	CSecurityDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSecurityDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SEUCURITYMAIN };
public:
	//모니터 좌표
	static POS Monitor[4];
	static int idx;
	//보안설정 DLL로드 함수
	FuncSetHookingMode SetHookingMode;
	FuncSetHookingMode SetHookingMode1;
	FuncSetHookingMode SetHookingMode2;
	static BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor,HDC hdcMonitor,LPRECT lprcMonitor,LPARAM dwData);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	BOOL bSecuLoop;
	BOOL SecuritySet;
	CSVMassangerDlg *SVdlg;
	CSecurityPassDlg dlg;
	//초기화 flag
	int flag;
	//보안설정상태를 본다
	BOOL Secu;
	//화면 해상도
	INT_PTR nDesktopWidth;
	INT_PTR nDesktopHeight;
	//보안설정 DLL
	HINSTANCE m_hDll;
	//모니터 갯수
	int cMon;
	//가상화면 크기
	RECT VitualScreen;
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	void GetMonitorsDisplay();
	BOOL CallPass();
	void CallLostPass();
	void SetSecurity();
	void SetdisSecurity();
	//보안 로그인 스래드
	BOOL ThreadLoop();
	static DWORD WINAPI ThreadProc(LPVOID param);
	BOOL SetThread();
protected:
	virtual void OnCancel();
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
	HANDLE  hThread;
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SECURITYDLG_H__4FB8D9BD_F83E_4AF8_A525_2EF9447730AE__INCLUDED_)