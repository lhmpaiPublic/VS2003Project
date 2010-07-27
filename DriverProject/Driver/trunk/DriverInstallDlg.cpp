// WidgetSetupDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "DriverInstall.h"
#include "DriverInstallDlg.h"
#include "AnyDll.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#pragma comment( lib, "AnyDll.lib" )

#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"
#define  SVRTHREAD_TIMEOUT 5000
#define  SVRDRIVERWAIT_TIMEOUT  60000
#define  REGDELWAIT_TIMEOUT  10000

#define  WIN_TEXT	0
#define  WIN_CLOSE  1
#define  WIN_STOPEVENT  2

#define  MAINSTOPCOUNT 5
// CDriverInstallDlg 대화 상자

CDriverInstallDlg::CDriverInstallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDriverInstallDlg::IDD, pParent),
	pDriverThread(NULL),
	pServiceThread(NULL),
	pRegThread(NULL),
	m_bSilentMode(1),
	setuploop(0),
	bDriverUse(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDriverInstallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SETUPTEXT, mSetupTxt);
}

BEGIN_MESSAGE_MAP(CDriverInstallDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_END, OnBnClickedEnd)
	ON_BN_CLICKED(IDC_BUT_0, OnBnClickedBut0)
	ON_BN_CLICKED(IDC_BUT_1, OnBnClickedBut1)
	ON_BN_CLICKED(IDC_BUT_2, OnBnClickedBut2)
END_MESSAGE_MAP()


// CDriverInstallDlg 메시지 처리기

BOOL CDriverInstallDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.
	/*
	#define FILE_NOTIFY_CHANGE_FILE_NAME    0x00000001   
	#define FILE_NOTIFY_CHANGE_DIR_NAME     0x00000002   
	#define FILE_NOTIFY_CHANGE_ATTRIBUTES   0x00000004   
	#define FILE_NOTIFY_CHANGE_SIZE         0x00000008   
	#define FILE_NOTIFY_CHANGE_LAST_WRITE   0x00000010   
	#define FILE_NOTIFY_CHANGE_LAST_ACCESS  0x00000020   
	#define FILE_NOTIFY_CHANGE_CREATION     0x00000040   
	#define FILE_NOTIFY_CHANGE_SECURITY     0x00000100  */
	HANDLE hChange;
	hChange = FindFirstChangeNotification("C:\\",FALSE,FILE_NOTIFY_CHANGE_SIZE);
	if(WaitForSingleObject(hChange,INFINITE)==WAIT_OBJECT_0)
	{
		if(FindNextChangeNotification(hChange)==FALSE)
		{
			ExitProcess(GetLastError());
		}
	}

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	GetDriverVersion();
	ShowHideWndSet(MAINWIN_SHOW);
	SetupText("설치가 준비되었습니다");
	CenterWindow();
	// 장치의 모델번호 - 디폴트 값으로 0을 넣어준다.
	ANYQ_bSetModelInformation( 0 );
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CDriverInstallDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CDriverInstallDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CDriverInstallDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	KillTimer(WIN_TEXT);
	KillTimer(WIN_CLOSE);
	if(pDriverThread)
	{
		if(pDriverThread->m_hThread)
		{
			pDriverThread->PostThreadMessage(WM_QUIT, 0,0);
		}
	}
	if(pServiceThread)
	{
		if(pServiceThread->m_hThread)
		{
			pServiceThread->PostThreadMessage(WM_QUIT, 0,0);
		}
	}
	if(pRegThread)
	{
		if(pRegThread->m_hThread)
		{
			pRegThread->PostThreadMessage(WM_QUIT, 0,0);
		}
	}
	CDialog::OnClose();
}

void CDriverInstallDlg::OnDestroy()
{
	CDialog::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL CDriverInstallDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE:
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}



void CDriverInstallDlg::ShowHideWndSet(int flag)
{
	switch(flag)
	{
	case MAINWIN_HIDE:  m_bSilentMode=TRUE;	ShowWindow(SW_HIDE);
		break;
	case MAINWIN_SHOW: m_bSilentMode=FALSE; ShowWindow(SW_SHOWNORMAL);
		break;
		break;
	}
}
void CDriverInstallDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}

void CDriverInstallDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case WIN_CLOSE: PostMessage(WM_CLOSE);	KillTimer(WIN_CLOSE);
		break;
	}
	CDialog::OnTimer(nIDEvent);
}
void CDriverInstallDlg::SetupText(CString str)
{
	mSetupTxt.SetWindowText(str);
}

BOOL CDriverInstallDlg::StartRemoteRegistry(LPCTSTR lpServicName)
{
	SC_HANDLE scm = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);//SC_MANAGER_LOCK);//
	SC_HANDLE schRegistryService;
	SERVICE_STATUS ssRegistryStatus;
	LPQUERY_SERVICE_CONFIG lpRegistryConfig;
	DWORD dwConfigSize;
	lpRegistryConfig = (LPQUERY_SERVICE_CONFIG) LocalAlloc(LPTR, ONEKBYTE_BUF);
	if (lpRegistryConfig == NULL)
	{
		return FALSE;
	}

	schRegistryService = OpenService( scm, lpServicName, SERVICE_START | SERVICE_CHANGE_CONFIG| SERVICE_QUERY_STATUS|SERVICE_QUERY_CONFIG);
	if (schRegistryService == NULL)
	{
		return FALSE;
	}

	if (!QueryServiceConfig(schRegistryService, lpRegistryConfig, ONEKBYTE_BUF, &dwConfigSize))
	{
		return FALSE;
	}
	DWORD StartType=0;
	StartType = lpRegistryConfig->dwStartType;
	LocalFree(lpRegistryConfig);
	if (StartType == SERVICE_DISABLED||StartType == SERVICE_DEMAND_START)
	{
		if (!ChangeServiceConfig(schRegistryService, 
			SERVICE_NO_CHANGE, 
			SERVICE_AUTO_START, 
			SERVICE_NO_CHANGE, 
			NULL, NULL, NULL, NULL, NULL, NULL,NULL))
		{
			return FALSE;
		}
	}

	if (!QueryServiceStatus(schRegistryService, &ssRegistryStatus))
	{
		return FALSE;
	}
	if (ssRegistryStatus.dwCurrentState != SERVICE_RUNNING)
	{
		if (!MyStartService(schRegistryService, "Smart Card"))
			return FALSE;
	}
	CloseServiceHandle(schRegistryService); 
	return TRUE;
}
BOOL CDriverInstallDlg::MyStartService(SC_HANDLE schService, char* szServiceName)
{
	DWORD dwWaitTime;
	DWORD dwOldCheckPoint;
	DWORD dwStartTickCount;
	SERVICE_STATUS ssStatus;
	if (!(StartService(schService, 0, NULL)))
	{
		_SFILE::logfile ("Starting %s service failed!", szServiceName);
		return FALSE;
	}
	if (!(QueryServiceStatus(schService, &ssStatus)))
	{
		_SFILE::logfile ("Query %s service status failed!",szServiceName);
	}
	dwStartTickCount = GetTickCount();
	dwOldCheckPoint = ssStatus.dwCheckPoint;
	while ( ssStatus.dwCurrentState == SERVICE_START_PENDING)
	{
		dwWaitTime = ssStatus.dwWaitHint / 10;
		if( dwWaitTime < 1000 )
			dwWaitTime = 1000;
		else if ( dwWaitTime > 10000 )
			dwWaitTime = 10000;
		Sleep(dwWaitTime);
		// Check the status again. 
		if (!QueryServiceStatus(schService, &ssStatus))
			break; 
		if ( ssStatus.dwCheckPoint > dwOldCheckPoint )
		{
			// The service is making progress.
			dwStartTickCount = GetTickCount();
			dwOldCheckPoint = ssStatus.dwCheckPoint;
		}
		else
		{
			if(GetTickCount()-dwStartTickCount > ssStatus.dwWaitHint)
			{
				// No progress made within the wait hint
				break;
			}
		}
	}
	if ( ssStatus.dwCurrentState == SERVICE_RUNNING )
	{
		_SFILE::logfile ("%s service is started successfully! %s service is running!", szServiceName, szServiceName);
	}
	else
	{
		_SFILE::logfile ("%s service is not started!", szServiceName);
		return FALSE;
	}
	return TRUE;
}
void CDriverInstallDlg::ThreadDriverLoop()
{
	GetModuleFileName(AfxGetInstanceHandle(),_DCINFO::INFFILENAMEBUF,sizeof(_DCINFO::INFFILENAMEBUF));
	char * ActiveName =strrchr(_DCINFO::INFFILENAMEBUF,'\\');
	ActiveName++;
	strcpy(ActiveName,"AnyV2310.inf");
	if(_SFILE::IsFileFolder(_DCINFO::INFFILENAMEBUF))
	{
		SetupText("드라이버 설치 중입니다");
		SmartDriver();
	}
	else
	{
		AfxMessageBox("드라이버 설치 파일이 없습니다");
	}
}
UINT CDriverInstallDlg::ThreadDriverFunc (LPVOID pParam)
{
	CDriverInstallDlg* pdlg = (CDriverInstallDlg*) pParam;
	pdlg->ThreadDriverLoop();
	return 0;
}
BOOL CDriverInstallDlg::SmartDriver()
{
	BOOL b = TRUE;
	if(SetDriverThread())
	{
		DWORD wait = WaitForSingleObject(pDriverThread->m_hThread, SVRDRIVERWAIT_TIMEOUT);
		if(wait==WAIT_TIMEOUT)
		{
			b=FALSE;	StopDriverThread();
			MessageBox("드라이버 설치 실패","ok",MB_OK);
		}
		delete pDriverThread; pDriverThread = NULL;
	}
	return b;
}
BOOL CDriverInstallDlg::SetDriverThread()
{
	pDriverThread=NULL;
	pDriverThread = AfxBeginThread (ThreadDriverFunc, this);
	if(pDriverThread)
	{
		pDriverThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL CDriverInstallDlg::StopDriverThread()
{
	if(pDriverThread)
	{
		if(pDriverThread->m_hThread)
		{
			//TerminateThread(pDriverThread->m_hThread,0); 
			pDriverThread->PostThreadMessage(WM_QUIT, 0,0);
			WaitForSingleObject(pDriverThread->m_hThread, INFINITE);
		}
	}
	return 0;
}

BOOL CDriverInstallDlg::SmartService()
{
	BOOL b = TRUE;
	if(SetServiceThread())
	{
		DWORD wait = WaitForSingleObject(pServiceThread->m_hThread, SVRTHREAD_TIMEOUT);
		if(wait==WAIT_TIMEOUT)
		{
			MessageBox("서비스등록 실패","ok",MB_OK);
			//_SFILE::logfile("서비스등록 실패");
			b=FALSE;	StopServiceThread();
		}
		delete pServiceThread; pServiceThread = NULL;
	}
	return b;
}
BOOL CDriverInstallDlg::SetServiceThread()
{
	pServiceThread=NULL;
	pServiceThread = AfxBeginThread(ServiceThreadProc,(PVOID)this);
	if(pServiceThread)
	{
		pServiceThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL CDriverInstallDlg::StopServiceThread()
{
	if(pServiceThread)
	{
		if(pServiceThread->m_hThread)
		{
			//TerminateThread(pServiceThread->m_hThread,0); 
			pDriverThread->PostThreadMessage(WM_QUIT, 0,0);
			WaitForSingleObject(pServiceThread->m_hThread, INFINITE);
		}
	}
	return 0;
}
UINT CDriverInstallDlg::ServiceThreadProc(LPVOID param)
{
	CDriverInstallDlg* d=(CDriverInstallDlg*)param;
	if(d->StartRemoteRegistry(SCardSvr))
	{
		_SFILE::logfile("서비스등록 완료");
	}
	return TRUE;
}
void CDriverInstallDlg::OnBnClickedEnd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SetupText("프로그램 종료합니다");
	SetTimer(WIN_CLOSE, 1000,NULL);
}
void CDriverInstallDlg::ULCA_Vista()
{
	HANDLE hThreadToken;
	if(ImpersonateSelf( SecurityImpersonation ))
		_SFILE::logfile("ImpersonateSelf->" );
	if(OpenThreadToken( GetCurrentThread(), TOKEN_ALL_ACCESS, TRUE, &hThreadToken ))
		_SFILE::logfile( "OpenThreadToken->" );
	TOKEN_PRIVILEGES tkp; 
	if(LookupPrivilegeValue( NULL, SE_SHUTDOWN_NAME, &tkp.Privileges[0].Luid ))
	{
		_SFILE::logfile( "SE_ENABLE_DELEGATION_NAME->" );
		tkp.PrivilegeCount = 1;
		tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
		if(AdjustTokenPrivileges( hThreadToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0 ))
			_SFILE::logfile( "AdjustTokenPrivileges->" );
	}
}
void CDriverInstallDlg::OnBnClickedBut0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	XPVista_GetSpecialFolderPath();
	/*SetupText("서비스를 등록중입니다");
	SmartService();
	SetupText("서비스를 완료되었습니다");
	_MFILE::SetWaitTime(2000);
	SetupText("설치가 준비되었습니다");*/
	//_MFILE::AdminRunExe(_T("notepad.exe"));
}

void CDriverInstallDlg::OnBnClickedBut1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//_ADMIN::ChangeFileSecurity();
	//DriverInstallFunc();
}
BOOL CDriverInstallDlg::DriverInstallFunc()
{
	bDriverUse=FALSE;
	if(_MFILE::_tmain(MYQ_AQ20ADEVICE_NAME)==FALSE)
	{
		GetCurrentDirectory(INFMAXBUFF,_DCINFO::INFFILENAMEBUF);
		strcat(_DCINFO::INFFILENAMEBUF,"\\Drivers\\AnyV2310.inf"); 
		if(_SFILE::IsFileFolder(_DCINFO::INFFILENAMEBUF))
		{
			if(_DCINFO::FindExistingDevice("USB\\Vid_0471&Pid_040f",GUID_SMARTCARDSTRING))
			{
				SetupText("드라이버 설치 중입니다");
				SmartDriver();
				SetupText("드라이버 설치 완료 되었습니다");
				_MFILE::SetWaitTime(2000);
			}
			else
			{
				SetupText("카드를 꽂아주세요");
				_MFILE::SetWaitTime(1000);
			}
		}
		else
		{
			AfxMessageBox("드라이버 설치 파일이 없습니다");
		}
		SetTimer(WIN_CLOSE,1000,NULL);
	}
	else
	{
		bDriverUse = TRUE;
	}
	return bDriverUse;
}
void CDriverInstallDlg::OnBnClickedBut2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ULCA_Vista();
	if(_DCINFO::FindExistingDevice("USB\\Vid_0471&Pid_040f",GUID_SMARTCARDSTRING)==FALSE)
	{
		DWORD	dwStatus	= 0;
		SetupText("드라이버 삭제 중입니다");
		// 드라이버가 설치되어 있는지 확인한다.
		ANYQ_bIsInstalled( &dwStatus );
		if ( dwStatus == INSTALLED )
		{
			// 드라이버를 삭제한다.
			ANYQ_Uninstall(TRUE);
		}

		/*SetupText("드라이버 삭제 중입니다");
		SmartReg();
		SetupText("드라이버 삭제가 완료되었습니다");*/
		_MFILE::SetWaitTime(2000);
		SetupText("설치가 준비되었습니다");
	}
	else
	{
		SetupText("카드를 빼주세요");
		_MFILE::SetWaitTime(2000);
		SetupText("설치가 준비되었습니다");	
	}
}

void CDriverInstallDlg::ThreadRegLoop()
{
	_DCINFO::RegDelete();
}
UINT CDriverInstallDlg::ThreadRegFunc (LPVOID pParam)
{
	CDriverInstallDlg* pdlg = (CDriverInstallDlg*) pParam;
	pdlg->ThreadRegLoop();
	return 0;
}
BOOL CDriverInstallDlg::SmartReg()
{
	BOOL b = TRUE;
	if(SetRegThread())
	{
		DWORD wait = WaitForSingleObject(pRegThread->m_hThread, REGDELWAIT_TIMEOUT);
		if(wait==WAIT_TIMEOUT)
		{
			MessageBox("Driver 삭제 실패","ok",MB_OK);
			b=FALSE;	StopRegThread();
		}
		delete pRegThread; pRegThread = NULL;
	}
	return b;
}
BOOL CDriverInstallDlg::SetRegThread()
{
	pRegThread=NULL;
	pRegThread = AfxBeginThread (ThreadRegFunc, this);
	if(pRegThread)
	{
		pRegThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL CDriverInstallDlg::StopRegThread()
{
	if(pRegThread)
	{
		if(pRegThread->m_hThread)
		{
			TerminateThread(pRegThread->m_hThread,0); 
			WaitForSingleObject(pRegThread->m_hThread, INFINITE);
		}
	}
	return 0;
}
BOOL CDriverInstallDlg::GetDriverVersion()
{
	CHAR szFileName[MAX_PATH]     = { 0, };
	CHAR szFileVersion[100]                           = { 0, };
	CHAR szFormat[100]                                  = { 0, };
	BYTE*                                           pVersionInfo;   // all version info
	VS_FIXEDFILEINFO            fixedFileInfo;
	DWORD                                         dwTransInfo;
	LPVOID                                          lpvi;
	DWORD                                         dwDummyHandle; // will always be set to zero
	UINT                                              nSize;
	sprintf( (char*)szFileName, "%s", "C:\\Windows\\System32\\Drivers\\AnyV2310.sys" );
	nSize = GetFileVersionInfoSize( szFileName, &dwDummyHandle );
	if( nSize <= 0 )
	{
		return FALSE; 
	}
	pVersionInfo = (BYTE *)malloc(sizeof(BYTE) * nSize);
	if ( pVersionInfo == NULL )
	{
		return FALSE;   
	}
	if( !GetFileVersionInfo( (char*)szFileName, 0, nSize, pVersionInfo ) ) 
	{
		return FALSE;
	}
	if( !VerQueryValue(pVersionInfo, "\\", &lpvi, &nSize) )
	{
		return FALSE;
	}
	memset(&fixedFileInfo, 0, sizeof(VS_FIXEDFILEINFO));
	memcpy(&fixedFileInfo, lpvi, nSize);
	sprintf( szFileVersion, "%d.%d.%d.%d", 
		HIWORD(fixedFileInfo.dwFileVersionMS), 
		LOWORD(fixedFileInfo.dwFileVersionMS), 
		HIWORD(fixedFileInfo.dwFileVersionLS), 
		LOWORD(fixedFileInfo.dwFileVersionLS) );
	if ( pVersionInfo != NULL )
	{
		free( pVersionInfo );
	}
	::SetDlgItemText(m_hWnd,IDC_E_VERSION, szFileVersion);
	return TRUE;
};


/*
#ifndef CSIDL_PERSONAL
#define CSIDL_PERSONAL                  0x0005      // My Documents
#endif

#ifndef CSIDL_MYMUSIC
#define CSIDL_MYMUSIC                   0x000d        // "My Music" folder
#endif

#ifndef CSIDL_APPDATA
#define CSIDL_APPDATA                   0x001A      // Application Data, new for NT4
#endif

#ifndef CSIDL_LOCAL_APPDATA

#define CSIDL_LOCAL_APPDATA             0x001C      // non roaming, user\Local Settings\Application Data
#define CSIDL_INTERNET_CACHE            0x0020
#define CSIDL_COOKIES                   0x0021
#define CSIDL_HISTORY                   0x0022
#define CSIDL_COMMON_APPDATA            0x0023      // All Users\Application Data
#define CSIDL_WINDOWS                   0x0024      // GetWindowsDirectory()
#define CSIDL_SYSTEM                    0x0025      // GetSystemDirectory()
#define CSIDL_PROGRAM_FILES             0x0026      // C:\Program Files
#define CSIDL_MYPICTURES                0x0027      // My Pictures, new for Win2K
#define CSIDL_PROGRAM_FILES_COMMON      0x002b      // C:\Program Files\Common 
#define CSIDL_COMMON_DOCUMENTS          0x002e      // All Users\Documents
#define CSIDL_RESOURCES                 0x0038      // %windir%\Resources\, For theme and other windows resources.
#define CSIDL_RESOURCES_LOCALIZED       0x0039      // %windir%\Resources\<LangID>, for theme and other windows specific resources.


#define CSIDL_FLAG_CREATE               0x8000      // new for Win2K, or this in to force creation of folder
#define CSIDL_COMMON_ADMINTOOLS         0x002f      // All Users\Start Menu\Programs\Administrative Tools
#define CSIDL_ADMINTOOLS                0x0030      // <user name>\Start Menu\Programs\Administrative Tools
#endif // CSIDL_LOCAL_APPDATA
//특정폴더 경로 가지고 오기
SHGetSpecialFolderPath()
*/