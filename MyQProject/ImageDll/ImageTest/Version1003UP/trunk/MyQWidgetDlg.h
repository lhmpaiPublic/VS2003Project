// MyQWidgetDlg.h : 헤더 파일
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
#define  MAINWIN_TOMOSTSHOW 3
#define  MAINWIN_TOMOSTHIDE  4
#define  MAINWIN_NOTOMOSTSHOW 5
//스래드 루프타임
#define  MAINTHREAD_DELAYTIME 12
//트래이 아이콘 메시지
#define  WM_TRAYICON_MSG WM_USER + 1
//디바이스 컨넥트 user message
#define  WM_USER_MEDIACHANGED WM_USER + 11

//디바이스 컨넥트 user message
#define  WM_USER_DEVICECALL		WM_USER + 20
#define  WM_USER_CLOSE			WM_USER + 21

// CMyQWidgetDlg 대화 상자
class CSmartCardInfo;
class CDlgControl;
class CDownload;
class CUDLLControl;
class CServer;
class CPipeServer;
class CMyQWidgetDlg : public CDialog
{
// 생성
public:
	CMyQWidgetDlg(CWnd* pParent = NULL);	// 표준 생성자

// 대화 상자 데이터
	enum { IDD = IDD_MYQWIDGET_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원

// 구현
protected:
	//스마트카드 탐색
	BOOL bCallDevice;
	//중복실행 방지
	HANDLE m_hMutex;
	//HIDE SHOW 설정 상태
	BOOL m_bSilentMode;
	HICON m_hIcon;
	// 메시지 맵 함수를 생성했습니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg LRESULT TrayIconMsg(WPARAM wParam, LPARAM lParam);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnClose();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDestroy();
	afx_msg void OnMenuOpen();
	afx_msg void OnMenuOption();
	afx_msg void OnMenuEnd();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//디바이스 또는 장치를 올라오거나 빠질때 작동하는 메시지 함수이다
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
	//메인, 5개의 부메뉴 변수
	CStaticAnimation m_staticAni;
	CStaticAnimation mBut_One;
	CStaticAnimation mBut_Tow;
	CStaticAnimation mBut_Three;
	CStaticAnimation mBut_four;
	CStaticAnimation mBut_Five;
	//void DrawAlphaTransParentBitmap(CDC* pDC,CDC* pcDC, int x, int y, COLORREF transColor,BYTE Alpha);

	//void MSJDrawTransparentBitmap(CDC* pDC, CBitmap* pBitmap, int xStart, int yStart, COLORREF cTransparentColor) ;

	// 스마트카드 정보 클래스
	CSmartCardInfo* SCardinfo;
	//PopDlg 생성 클래스
	CDlgControl* mPopDlgInfo;
	//다운로드 관리 클래스
	//CDownload* mDownload;
	//메모리콘트롤 UDLL
	CUDLLControl* mMemory;
	//ini파일 클래스
	CBIniFile* mIni;
	//서버 생성
//	CServer* mServer;
	//파이프 서버
	CPipeServer* mPipeServer;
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
	//메인 전체 Draw함수
	//void AllDraw(void);
	//메인 아이템 클래스 초기화 함수
	void initMainItem();
	// Dll 로드 및 마스크 설정함수
	BOOL initDllOfMask(LPCTSTR dll);
	//마스트 설정함수
	BOOL SettingMask(DWORD mask);
	// 트라이 아이콘이 생성된 상태인가를 판단하는 변수
	BOOL  m_bIsTrayIcon;
	//메인 윈도우가 보여지는가 아닌가를 판단하는 변수
	CHoverButton mButHide;
	//마스크 타입
	DWORD MaskType;
	afx_msg void OnBnClickedButhide();
	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
	void MAINClicked(CPoint p);
	void ONEClicked(CPoint p);
	void TWOClicked(CPoint p);
	void THREEClicked(CPoint p);
	void FOURClicked(CPoint p);
	void FIVEClicked(CPoint p);
	//데이타 초기화 클래스 아이템 모든 초기화를 한다
	void DeleteClassItem();
	// 클래스 생성한다
	void initClassItem();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DWORD ThreadFlag;
	//메인 홈 링크
	BOOL bMainHomeLink;
	//스레드 감시 함수 아직 ....
	void ThreadFindding();
	//xp vista버전 별 EMV드라이버 탐색
	BOOL FindEMVDriver();
	//위젯이 실행 되고 장치가 들어 올때 실행 된다
	EACTIVEWINDOW SmartCardConnectAndDownLoad();

	afx_msg void OnActivateApp(BOOL bActive, DWORD dwThreadID);
	afx_msg HRESULT OnEnterSizeMove(WPARAM wParam, LPARAM lParam);
	afx_msg HRESULT OnExitSizeMove(WPARAM wParam, LPARAM lParam);
	//홈을 눌렀을 때 메뉴 확장 함수
	void ActiveMask1();
	//보안설정 상태에서 재부팅 했을때 
	BOOL Security_LoadDllWidget();
	//보안설정을 해지 할때
	BOOL Security_Absolute();
	//부팅시 자동실행 등록함수
	void CreateRun();
	//트라이이이콘 등록 해제 함수
	void SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip);
	//사용하려는 제휴사 dll이 있는가를 알아본다
	BOOL installWidget(CString strImageDll);
	//탐색을 할  카운드 MAX 3번
	int DeviceFindCount;
	HANDLE threadEvent;
	//비스타 메시지 등록함수
	void VistaMessageAdd();
	//엑티브 윈도우 한다(보안설정 해제시)
	void Absolute_ActiveWindow(BOOL bLogin=TRUE);
	//
	BOOL SmartDeviceFind();
	//
	BOOL cdromPluscooperversionnot(CString cooper);
	/*
	//메모리 장치 감지
	//USER메시지 함수
	afx_msg LRESULT OnMediaChanged(WPARAM wParam, LPARAM lParam);
	//메시지 추가
	void drive_add();
	//드라이버 ROOT네임 가지고 오기
	CString GetPathFromPIDL(DWORD pidl);
	//등록함수
	ULONG ulSHChangeNotifyRegister;
	//메시지 제거
	void driver_destroy();
	*/
	HANDLE MainEvent;
	EACTIVEWINDOW ActiveWindow;
	vector<int> WidgetPos;
	void MainLink();
};
