// TrayDlg.h : header file
//
#if !defined(AFX_TRAYDLG_H__1499A513_9C5C_462D_BE0B_853670577B35__INCLUDED_)
#define AFX_TRAYDLG_H__1499A513_9C5C_462D_BE0B_853670577B35__INCLUDED_


#include <map>
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CTrayDlg dialog
#include <afxsock.h>

//define문
#define TRAY_UDATE			100
#define TRAY_UDATE2			200
#define UM_USER_MSG			WM_USER+107
#define UM_SEND_USER_MSG	WM_USER+108
class CTrayDlg : public CDialog
{
// Construction
public:
	CTrayDlg(CWnd* pParent = NULL);	// standard constructor
	// Dialog Data
	//{{AFX_DATA(CTrayDlg)
	enum { IDD = IDD_TRAY_DIALOG };
	CStatic	m_cProgress1;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTrayDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL
	//스마트카드가 접속여부확인 , 
	BOOL CardConnect();
	//서버와 접속하여 다운로드 중에 메시지 받을 수 있게 하기 위한 함수
	BOOL PeekAndPump();
	//레지스트리에 tray에 등록된 제휴사에 Security 레지스트리가 TRUE, FALSE인가를 넘겨준다
	bool SecurityRegFunc();
	//접속한 제휴사 버전을 가지고 온다
	bool Getversion();
	//스마트메모리 메인플러그를 띄우는 함수이다 계속 루프 검사를 하기 때문에 따로 만들었다
	bool UpdateTplug();
	//tray가 부팅시 자동 실행 될수 있도록 등록하는 함수
	void CreateRun();
	//트라이 아이콘 등록
	void CreateTray();
	//시스템 
	void rebootWinKill(void);
	//정보 세팅함수
	BOOL foInfoset();
protected:
	//레지스트리에 값을 등록한다(제휴사 코드값)
	void RegCooperCode();
	//Tray이의 레지스터리에 등록된 값을 읽어온다(제휴사 코드값)
	CString ReadCooperCode();
	//OnDeviceChange로 스마트 카드 메시지를 받기 위해 등록한다
	void RegisterForDeviceNotifications();
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CTrayDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnClose();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	//실행시 버전정보를 로드하고 있는 저장소
	typedef std::map<CString, CString> mapf;
	typedef std::map<CString, CString>::iterator mapit;
	mapf verinf;
	//실행시 버전정보를 읽어 들인다
	bool ReadVersion();
	//업데이트를 하면 버전 inf파일을 갱신한다
	bool WriteVersion();
public:
	//서버와 접속에 connect에서 빠져나오지 못하는 것을 해결하기 위해서 
	//쓰레드를 썼다 서버업데이트부분
	static  DWORD WINAPI ThreadProc(LPVOID param);

	//스마트카드 로딩 쓰레드
	static  DWORD WINAPI DevThreadProc(LPVOID param);
	HANDLE hTrayThread;
	BOOL Sus;
	BOOL SetDevWatch();
	BOOL DevWatch();
	BOOL StopDevWatch();
	void Suspend();
	void Resume();
	//스마트카드로더 프로그래스바
	CSmartCardFindDlg pGress;

	//업데이트 Setup  스레드
	//쓰레드
	static  DWORD WINAPI SetupThreadProc(LPVOID param);
	HANDLE hSetupThread;
	BOOL SetupSus;
	int  Value;
	int BeforeValue;
	BOOL SetSetupWatch();
	BOOL SetupWatch();
	void SetupSuspend();
	void SetupResume();
	void CloseSetupThread();
	BOOL SetupExe();
	BOOL UpdateExe();
	BOOL MainExe();
	HANDLE SetupEVent;

	//공유메모리 작업 쓰래드 생성
	static DWORD WINAPI Loop_ThreadProc(LPVOID param);
	//디바이스 또는 장치를 올라오거나 빠질때 작동하는 메시지 함수이다
	afx_msg	BOOL OnDeviceChange( UINT nEventType, DWORD dwData );
	//USER메시지를 처리하는 함수이다(스마트메모리의 인스톨과 통신하기 위한 부분이다)
	afx_msg LRESULT GetUserMessage(WPARAM wParam, LPARAM lParam);
	
	//스마트카드 접속 시도 5번
	int retrycount;
	int case3cnt;
	//중복 실행 방지 뮤텍스
	HANDLE m_hMutex;
	//업데이트 중복호출 방지 이벤트
	HANDLE ghEvent;
	//스마트카드 통신로드 쓰래드 이벤트
	HANDLE EVent;
	//스마트카드 접속을 시도 할때는 OnDeviceChange에서 끊어지는 것을 처리하는 작업을 하지 못하게 한다
	BOOL MemoryBoostFlag;
	
	// 업데이트에서 프로그래스 바를 보여주는 클래스
	CSkinProgress* m_poSkinProgress;
	//스마스 카드 통신할 수 있게 만든 클래스
	PCSCControl m_SCControl;
	//윈도우버전
	OSVERSIONINFO osi;
	struct _infoTray
	{
		_infoTray():nDesktopWidth(0),nDesktopHeight(0),cooper("0000"),SmartType("0000"),bMemory(0){}
		void reset(){cooper="0000";SmartType="0000"; bMemory=FALSE;
		nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
		nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);}
		//윈도우 메트릭스(넓이, 높이를 저장하고 있는다)
		INT_PTR nDesktopWidth;
		INT_PTR nDesktopHeight;
		//접속한 제휴사 코드를 가지고 있는다
		CString cooper;
		//스마트카드 타입 //"0000" none "0001":"PokoUSB";"0003":"Smart Memory";"0004":"PokoUSBPlus";
		CString SmartType;
		//업데이트 서버 접속에서 쓰레드에 값을 넘기고 받고 할 값들이다(구조체)
		//메모리인가 아닌가?
		BOOL bMemory;
	}fo;
	
	struct _Threadsend
	{
		SOCKET socket;					//소켓
		HANDLE  Event[3];					//이벤트로 빠져 나왔는지 아닌지 판단
		char szVersion[6];				//접속 제휴사코드
		char szNewVersion[13];			//서버로 세롭게 받은 제휴사코드와 버전정보
		char szOldVersion[13];			//구형 제휴사코드와 버전정보
		char szTotalSize[11];			//업데이트를 해야하는 경우 파일 전체크기
		char szFileName[64];			//파일 이름
		char szTempName[64];			//파일이름 backup
		CFile* destFile;
	}*Date;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRAYDLG_H__1499A513_9C5C_462D_BE0B_853670577B35__INCLUDED_)
