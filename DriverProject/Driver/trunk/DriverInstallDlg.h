// WidgetSetupDlg.h : 헤더 파일
//

#pragma once

#define  MAINWIN_HIDE		0
#define  MAINWIN_SHOW		1
void XPVista_GetSpecialFolderPath();
// CDriverInstallDlg 대화 상자
class CDriverInstallDlg : public CDialog
{
// 생성
public:
	CDriverInstallDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_DRIVERINSTALL_DIALOG };
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원
// 구현
protected:
	BOOL m_bSilentMode;
	HICON m_hIcon;
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	int setuploop;
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	afx_msg void OnTimer(UINT nIDEvent);

	void ShowHideWndSet(int flag);

	CStatic mSetupTxt;
	void SetupText(CString str);

//**************************************************/
//서비스 등록 함수
//**************************************************/
	//서비스스래드 객체
	CWinThread* pServiceThread;
	//스래드 설정
	BOOL SetServiceThread();
	//스래드 제거
	BOOL StopServiceThread();
	//서비스 스래드
	BOOL SmartService();
	//서비스 스래드 함수
	//서비스 등록(스마트카드)
	BOOL StartRemoteRegistry(LPCTSTR lpServicName);
	BOOL MyStartService(SC_HANDLE schService, char* szServiceName);
	static UINT ServiceThreadProc(LPVOID param);
//**************************************************/
//드라이버 설치 함수
//**************************************************/
	//드라이버 스래드
	CWinThread* pDriverThread;
	//드라이버 스래드 함수
	static UINT ThreadDriverFunc (LPVOID pParam);
	//드라이버 스래드 루프
	void ThreadDriverLoop();
	//드라이버 설치 함수
	BOOL SmartDriver();
	//드라이버 스래드 생성
	BOOL SetDriverThread();
	//드라이버 드래드  제거
	BOOL StopDriverThread();
	//드라이버 설치 상태
	BOOL bDriverUse;
	BOOL DriverInstallFunc();

//**************************************************/
//드라이버 설치 함수
//**************************************************/
	//드라이버 스래드
	CWinThread* pRegThread;
	//드라이버 스래드 함수
	static UINT ThreadRegFunc (LPVOID pParam);
	//드라이버 스래드 루프
	void ThreadRegLoop();
	//드라이버 설치 함수
	BOOL SmartReg();
	//드라이버 스래드 생성
	BOOL SetRegThread();
	//드라이버 드래드  제거
	BOOL StopRegThread();

	//권한상승
	void ULCA_Vista();
	//드라이버 버전
	BOOL GetDriverVersion();
    
	afx_msg void OnBnClickedEnd();
	afx_msg void OnBnClickedBut0();
	afx_msg void OnBnClickedBut1();
	afx_msg void OnBnClickedBut2();
};
