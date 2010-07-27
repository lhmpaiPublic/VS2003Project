// WidgetSetupDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"

#define  MAINWIN_HIDE		0
#define  MAINWIN_SHOW		1

#define MAX_COOPER			5
#define MAX_VERSION			13

// CWidgetSetupDlg 대화 상자
class CWidgetSetupDlg : public CDialog
{
// 생성
public:
	CWidgetSetupDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_WIDGETSETUP_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	CBIniFile inatallini;
	//HIDE SHOW 설정 상태
	BOOL m_bSilentMode;
	
	DWORD StartType;

	//드라이버가 깔려 있으면 TRUE, 아니면 FALSE
	BOOL bDriver;
	//드라이버가 깔려 있으면 TRUE, 아니면 FALSE
	BOOL bWidget;
	HICON m_hIcon;

	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	int setuploop;
	CWinThread* pThread;
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	static UINT ThreadFunc (LPVOID pParam);
	void ThreadLoop();
	BOOL ActiveInstall();
	void ShowHideWndSet(int flag);
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	CStatic mSetupTxt;
	afx_msg void OnTimer(UINT nIDEvent);
	CString settext;
	void SetupText();
	BOOL installWidget();

	//서비스 등록(스마트카드)
	BOOL StartRemoteRegistry(LPCTSTR lpServicName);
	BOOL MyStartService(SC_HANDLE schService, char* szServiceName);

	//Poko.exe 업데이트
	BOOL ChangePokoExe();
	//서비스 스래드
	BOOL SmartService();
	//윈스래드 객체
	CWinThread* pServiceThread;
	//스래드 설정
	BOOL SetServiceThread();
	//스래드 제거
	BOOL StopServiceThread();
	//메인 Stop Event
	HANDLE MainStopEvent;
	//스래드 함수
	static UINT ServiceThreadProc(LPVOID param);
};
