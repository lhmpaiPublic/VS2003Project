// DriverInstall.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include <ShFolder.h>
#include "AnyQuitous.h"
#include "DriverInstall.h"


// CDriverInstallDlg 대화 상자입니다.

#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"

#define  SVRDRIVERWAIT_TIMEOUT  50000
#define  SVRTHREAD_TIMEOUT 5000

#define  WIN_CLOSE  1

IMPLEMENT_DYNAMIC(CDriverInstallDlg, CDialog)
CDriverInstallDlg::CDriverInstallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDriverInstallDlg::IDD, pParent),
	pDriverThread(NULL),
	bDriverUse(FALSE),
	m_bSilentMode(TRUE)
{
	Create(CDriverInstallDlg::IDD);
}

CDriverInstallDlg::~CDriverInstallDlg()
{
	DestroyWindow();
}

void CDriverInstallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_INSTALLTEXT, mInstallText);
}


BEGIN_MESSAGE_MAP(CDriverInstallDlg, CDialog)
	ON_WM_CLOSE()
	ON_WM_TIMER()
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()


// CDriverInstallDlg 메시지 처리기입니다.

void CDriverInstallDlg::SetupText(CString str)
{
	mInstallText.SetWindowText(str);
}
void CDriverInstallDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	StopDriverThread();
	KillTimer(WIN_CLOSE);
	CDialog::OnClose();
}

BOOL CDriverInstallDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetupText("드라이비를 검색중입니다");
	CenterWindow();
	ShowHideWndSet(MAINWIN_HIDE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


BOOL CDriverInstallDlg::DriverInstallFunc()
{
	TCHAR systemph[MAX_PATH]={0,};
	::SHGetSpecialFolderPath( NULL, systemph, CSIDL_SYSTEM , TRUE );
	bDriverUse=FALSE;
	if(_MFILE::_tmain(MYQ_AQ20ADEVICE_NAME)==FALSE)
	{
		if(_DCINFO::FindExistingDevice("USB\\Vid_0471&Pid_040f",GUID_SMARTCARDSTRING))
		{
			//_MFILE::EnablePrivilege(SE_LOAD_DRIVER_NAME);
			DriverInstallVista();
			if(bDriverUse)
			{
				SetupText("드라이버 설치 완료 되었습니다");
				_MFILE::SetWaitTime(1000);
				SetupText("스마트카드 서비스 등록중입니다");
				SmartService();
			}
			else
			{
				ShowHideWndSet(MAINWIN_SHOW);
				SetupText("드라이버 설치를 실패 했습니다");
			}
			_MFILE::SetWaitTime(2000);
		}
		/*else
		{
			ShowHideWndSet(MAINWIN_SHOW);
			SetupText("카드를 꽂아주세요");
			_MFILE::SetWaitTime(1000);
		}*/
	}
	else
	{
		bDriverUse = TRUE;
	}
	SetTimer(WIN_CLOSE,1000,NULL);
	return bDriverUse;
}
void CDriverInstallDlg::DriverInstallXp()
{
	ShowHideWndSet(MAINWIN_SHOW);
	memset(_DCINFO::INFFILENAMEBUF,0,sizeof(_DCINFO::INFFILENAMEBUF));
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
void CDriverInstallDlg::DriverInstallVista()
{
	ShowHideWndSet(MAINWIN_HIDE);
	TCHAR systemph[MAX_PATH]={0,};
	::SHGetSpecialFolderPath( NULL, systemph, CSIDL_SYSTEM , TRUE );
	TCHAR installfile[MAX_PATH]={0,};
	wsprintf(installfile, "%s\\%s",systemph,"Install.exe");
	if(_SFILE::IsFileFolder(installfile))
	{
		if(CStaticMyFile::ActiveExe(installfile,TRUE))
		{
			bDriverUse = TRUE;
		}
	}
	else
	{
		AfxMessageBox("드라이버 설치 파일이 없습니다");
	}
}
void CDriverInstallDlg::ThreadDriverLoop()
{
	if(_DCINFO::InstallDriver(HARDWARE_ID,_DCINFO::INFFILENAMEBUF,FALSE))
		bDriverUse = TRUE;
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
void CDriverInstallDlg::ShowHideWndSet(int flag)
{
	switch(flag)
	{
	case MAINWIN_HIDE: m_bSilentMode=TRUE;	ShowWindow(SW_HIDE);
		break;
	case MAINWIN_SHOW:  m_bSilentMode=FALSE;ShowWindow(SW_SHOW);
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
