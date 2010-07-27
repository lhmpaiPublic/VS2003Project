// WidgetSetupDlg.h : 헤더 파일
//

#pragma once
#include "afxwin.h"
#include "d:\_projectserver\applecation\vs2003\plug\myq\driversetup\trunk\graphic\staticanimation.h"

#define  MAINWIN_HIDE		0
#define  MAINWIN_SHOW		1

#define MAX_COOPER			5
#define MAX_VERSION			13

//이미지 애니메이션 루프 타임
#define  MAINTHREAD_DELAYTIME 12
#define  ANI_LOOPTIME    12

// CDriverSetupDlg 대화 상자
class CDriverSetupDlg : public CDialog
{
// 생성
public:
	CDriverSetupDlg(CWnd* pParent = NULL);	// 표준 생성자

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

	HICON m_hIcon;
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

	//COOPER
	TCHAR Cooper[MAX_COOPER];
	TCHAR Version[MAX_VERSION];
public:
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
	void SetupText();
	BOOL installWidget();

	//서비스 등록(스마트카드)
	BOOL StartRemoteRegistry(LPCTSTR lpServicName);
	BOOL MyStartService(SC_HANDLE schService, char* szServiceName);

	//서비스 스래드
	BOOL SmartService();
	//윈스래드 객체
	CWinThread* pServiceThread;
	//스래드 설정
	BOOL SetServiceThread();
	//스래드 제거
	BOOL StopServiceThread();

	//스래드 함수
	static UINT ServiceThreadProc(LPVOID param);

	//윈스래드 객체
	CWinThread* pLoadThread;
	//스래드 this 루프
	BOOL LoadThreadLoop();
	//스래드 설정
	BOOL SetLoadThread();
	//스래드 제거
	BOOL StopLoadThread();
	//스래드 함수
	static UINT LoadThreadProc(LPVOID param);
	HANDLE LoadthreadEvent;
	void SetLoopTimeEvent(DWORD flag);
	//
	DWORD LoadLoopTime;
	BOOL SettingMask(DWORD mask);
	CStaticAnimation mAni;
	//자기 자신을 삭제한다
	BOOL SelfDelete();
};
