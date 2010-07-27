#pragma once
#include "afxwin.h"


// CDriverInstallDlg 대화 상자입니다.
//윈도우 Show Hide 옵션 플래그
#define  MAINWIN_HIDE		0
#define  MAINWIN_SHOW		1
class CDriverInstallDlg : public CDialog
{
	DECLARE_DYNAMIC(CDriverInstallDlg)

public:
	CDriverInstallDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDriverInstallDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DRIVERINSTALL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void SetupText(CString str);
	CStatic mInstallText;
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();

	BOOL bDriverUse;
//**************************************************/
//드라이버 설치 함수
//**************************************************/
	//드라이버 설치 체크 함수
	BOOL DriverInstallFunc();
	void DriverInstallXp();
	void DriverInstallVista();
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

//*****************************************************************/
//*****************************************************************/
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT nIDEvent);

	//SHOW, HIDE
	void ShowHideWndSet(int flag);
	//HIDE SHOW 설정 상태
	BOOL m_bSilentMode;

	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
};
