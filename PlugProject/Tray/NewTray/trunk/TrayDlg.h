// TrayDlg.h : 헤더 파일
//

#pragma once

//스래드 플래그들
#define  MYQ_NON			0x0001
#define  MYQ_MAIN			0x0002
#define  MYQ_DOWNLOAD		0x0003
#define  MYQ_CLOSE			0x0004
//윈도우 Show Hide 옵션 플래그
#define  MAINWIN_HIDE		0
#define  MAINWIN_SHOW		1
#define  MAINWIN_NONHIDE	2
//스래드 루프타임
#define  MAINTHREAD_DELAYTIME 12
//트래이 아이콘 메시지
#define  WM_TRAYICON_MSG WM_USER + 1

// CTrayDlg 대화 상자
class CSmartCardInfo;
class CDlgControl;
class CDownload;
class CUDLLControl;
class CTrayDlg : public CDialog
{
// 생성
public:
	CTrayDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_TRAY_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원


// 구현
protected:
	//스마트카드 탐색
	BOOL bCallDeviceCount;
	//중복실행 방지
	HANDLE m_hMutex;
	//HIDE SHOW 설정 상태
	BOOL m_bSilentMode;
	HICON m_hIcon;
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg LRESULT TrayIconMsg(WPARAM wParam, LPARAM lParam);
	afx_msg void OnClose();
	afx_msg void OnDestroy();
	afx_msg void OnMenuEnd();
	//디바이스 또는 장치를 올라오거나 빠질때 작동하는 메시지 함수이다
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );

	// 스마트카드 정보 클래스
	CSmartCardInfo* SCardinfo;
	//PopDlg 생성 클래스
	CDlgControl* mPopDlgInfo;
	//다운로드 관리 클래스
	CDownload* mDownload;
	//메모리콘트롤 UDLL
	CUDLLControl* mMemory;
	//ini파일 클래스
	CBIniFile* mIni;

	//Plug inf파일 정보 클래스
	CInfFileReg* mInf;

	//메인 루프 스래드
	//윈스래드 객체
	CWinThread* pThread;
	//스래드 this 루프
	BOOL ThreadLoop();
	//스래드 설정
	BOOL SetThread();
	//스래드 제거
	BOOL StopDevFind();
	//스래드 함수
	static UINT ThreadProc(LPVOID param);
	//SHOW, HIDE
	void ShowHideWndSet(int flag);
	//Dlg Close
	void DlgClose();
	//메인 전체 스텝 함수
	void AllstepLoop();

	//메인 아이템 클래스 초기화 함수
	void initMainItem();

	// 트라이 아이콘이 생성된 상태인가를 판단하는 변수
	BOOL  m_bIsTrayIcon;
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	//데이타 초기화 클래스 아이템 모든 초기화를 한다
	void DeleteClassItem();
	// 클래스 생성한다
	void initClassItem();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DWORD ThreadFlag;
	//스레드 감시 함수 아직 ....
	void ThreadFindding();
	//xp vista버전 별 EMV드라이버 탐색
	BOOL FindEMVDriver();
	//위젯이 실행 되고 장치가 들어 올때 실행 된다
	EACTIVEWINDOW SmartCardConnectAndDownLoad();
	//핸
	HANDLE threadEvent;
	//보안설정 상태에서 재부팅 했을때 
	BOOL Security_LoadExePlug();

	void CreateRun();
	//트라이이이콘 등록 해제 함수
	void SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip);
	//사용하려는 제휴사 dll이 있는가를 알아본다
	BOOL installPlug(CString strPlugExe);

	//poko
	void ThreadFindding_ini();
	BOOL bFindMyQ;
	BOOL bDeviceMessage;
	int DeviceFindCount;
};
