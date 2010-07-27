#include "stdAfx.h"
#include "DriverInstall.h"
#include "../AnyDll.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  AQDRIVERFILE _T("C:\\Documents and Settings\\All Users\\Application Data")
#define  WM_DRIVERINSTALLCLOSE	WM_USER+301
//스래드 딜레이 타임
DWORD CDriverInstall::threaddelay=INFINITE;

#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"
#define  SVRTHREAD_TIMEOUT 5000

//생성자
CDriverInstall::CDriverInstall(void):
m_hAnyQDll(NULL),
threadEvent(NULL),
pThread(NULL),
StartType(0),
hWaitEvent(NULL),
threadflag(DRIVER_DEFAULT)
{
}
//소멸자
CDriverInstall::~CDriverInstall(void)
{
	AppDeleteFile();
	StopDevFind();
}
/***************초기화 함수******************************************************/
BOOL CDriverInstall::init()
{
	SetThread();
	return TRUE;
}
BOOL CDriverInstall::reinit()
{
	return TRUE;
}
BOOL CDriverInstall::initMenu()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CDriverInstall::step(BYTE et)
{
}
void CDriverInstall::Draw()
{
}
BOOL CDriverInstall::CallFunc(UINT flag)
{
	BOOL b=FALSE;
	switch(flag)
	{
	case DRIVER_FILECOPY:
		{
			if(AppMakeFileProc())
				b=TRUE;
		}
		break;
	case DRIVER_DELETEDIRECTORY:
		{
			if(AppDeleteFile())
				b=TRUE;
		}
		break;
	case DRIVER_INSTALL:
		{
			if(InstallProc())
				b=TRUE;
		}
		break;
	case DRIVER_UNINSTALL:
		{
			if(UnInstallProc())
				b=TRUE;
		}break;
	case DRIVER_CONNECTED:
		{
			if(ConnectProc())
				b=TRUE;
		}
		break;
	case DRIVER_SCARDSERVICE:
		{
			if(ServiceProc())
				b=TRUE;
		}
		break;
	case DRIVER_LOADLIBRARY:
		{
			if(installLoadlibrary())
				b=TRUE;
		}
		break;
	}
	return b;
}
#define  DRIVERSETUPFILE	"AnyDll.dll"
BOOL CDriverInstall::AppMakeFile()
{
	TCHAR szMakePath[MAX_PATH];
	memset(szMakePath,0,sizeof(TCHAR)*MAX_PATH);
	::SHGetSpecialFolderPath( NULL, szMakePath, CSIDL_SYSTEM , TRUE );
	//GetCurrentDirectory(sizeof(szMakePath),szMakePath);
	for(int v=0; v < 5; v++)
	{
		if(_GRAPHICGDI::ResourceMakeFile(IDR_DLL_ANYDLL+v,"ANYQDRIVER",IDS_DLL_ANAYDLL+v,szMakePath)==FALSE)
			return FALSE;
	}
	return TRUE;
}
BOOL CDriverInstall::installLoadlibrary()
{
	TCHAR szMakePath[MAX_PATH];
	memset(szMakePath,0,sizeof(TCHAR)*MAX_PATH);
	::SHGetSpecialFolderPath( NULL, szMakePath, CSIDL_SYSTEM , TRUE );
	//GetCurrentDirectory(sizeof(szMakePath),szMakePath);
	TCHAR DriveFilePath[MAX_PATH];
	memset(DriveFilePath,0,sizeof(TCHAR)*MAX_PATH);
	sprintf(DriveFilePath,"%s\\%s",szMakePath,DRIVERSETUPFILE);
	_SFILE::logfile("DLL위치:%s",DriveFilePath);
	if(_SFILE::ExistFile(DriveFilePath))
	{
		_SFILE::logfile("파일 있다");
		_SFILE::logfile("파일경로:%s",DriveFilePath);
	}
	m_hAnyQDll = LoadLibrary( DriveFilePath);
	if ( m_hAnyQDll == NULL )
	{
		_SFILE::logfile("21005_%d",GetLastError());
		_SFILE::logfile("파일 있다 3초 대기 다시 dll 로드");
		_GRAPHICGDI::SetWaitTime(3000);	
		m_hAnyQDll = LoadLibrary( DRIVERSETUPFILE);
		if(m_hAnyQDll == NULL)
		{
			_SFILE::logfile("파일경로:%s",DriveFilePath);
			_SFILE::logfile("21005_%d",GetLastError());
			if ( (m_hAnyQDll = LoadLibraryEx(DriveFilePath, NULL, LOAD_LIBRARY_AS_DATAFILE)) == NULL) 
			{  
				_SFILE::logfile("21005_%d",GetLastError());
				MessageBox(NULL,"드라이버 설치 DLL 로드 실패 잠시 대기","ok",MB_OK);
				return FALSE;
			}
		}
	}
	m_ANYQ_bInstall			= (BOOL(*)(PCHAR))GetProcAddress( m_hAnyQDll, "ANYQ_bInstall" );
	m_ANYQ_Uninstall		= (BOOL(*)(BOOL))GetProcAddress( m_hAnyQDll, "ANYQ_Uninstall" );
	m_ANYQ_bIsInstalled		= (BOOL(*)(PDWORD))GetProcAddress( m_hAnyQDll, "ANYQ_bIsInstalled" );
	m_ANYQ_bIsConnected		= (BOOL(*)(VOID))GetProcAddress( m_hAnyQDll, "ANYQ_bIsConnected" );
	return TRUE;
}
BOOL CDriverInstall::AppDeleteFile()
{
	TCHAR szMakePath[MAX_PATH];
	memset(szMakePath,0,sizeof(TCHAR)*MAX_PATH);
	::SHGetSpecialFolderPath( NULL, szMakePath, CSIDL_SYSTEM , TRUE );
	//GetCurrentDirectory(sizeof(szMakePath),szMakePath);
	if(m_hAnyQDll)
	{
		FreeLibrary(m_hAnyQDll); m_hAnyQDll=NULL;
	}
	for(int v=0; v < 5; v++)
	{
		_GRAPHICGDI::ResourceRemoveFile(IDS_DLL_ANAYDLL+v,szMakePath);
	}
	return FALSE;
}
// 드라이버 설치
BOOL CDriverInstall::DriverInstall() 
{
	TCHAR szMakePath[MAX_PATH];
	memset(szMakePath,0,sizeof(TCHAR)*MAX_PATH);
	::SHGetSpecialFolderPath( NULL, szMakePath, CSIDL_SYSTEM , TRUE );
	//GetCurrentDirectory(sizeof(szMakePath),szMakePath);
	BOOL	bRet				= FALSE;
	bRet = m_ANYQ_bInstall( (PCHAR)szMakePath );
	return bRet;
}

// 장치 연결 후 클릭
BOOL CDriverInstall::DeviceLinked() 
{
	if( m_ANYQ_bIsConnected() == TRUE )
	{
		return TRUE;
	}
	return FALSE;
}

// 드라이버 삭제!
BOOL CDriverInstall::DriverUnstall() 
{
	if ( m_ANYQ_Uninstall(TRUE) == TRUE )
	{
		return TRUE;
	}
	return FALSE;
}
DWORD CDriverInstall::DriverStatus() 
{
	DWORD	dwStatus	= 0;
	m_ANYQ_bIsInstalled( &dwStatus );
    return dwStatus;
}
BOOL CDriverInstall::SetThread()
{
	if(pThread==NULL)
	{
		threadEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		pThread = AfxBeginThread(ThreadProc,(PVOID)this);
		if(pThread)
		{
			pThread->m_bAutoDelete = FALSE;
			return TRUE;
		}
	}
	return FALSE;
}
UINT CDriverInstall::ThreadProc(LPVOID param)
{
	CDriverInstall* d=(CDriverInstall*)param;
	while(TRUE)
	{
		MSG msg;
		BOOL res=PeekMessage(&msg,NULL, 0,0,PM_REMOVE);
		if(res)
		{
			if(msg.message==WM_DRIVERINSTALLCLOSE)
			{
				break;
			}
		}
		else
		{
			WaitForSingleObject(d->threadEvent,CDriverInstall::threaddelay);
			d->ThreadLoop();
			if(!(CDriverInstall::threaddelay==INFINITE))
				CDriverInstall::threaddelay=INFINITE;
		}
	}
	CloseHandle(d->threadEvent); d->threadEvent=NULL;
	return TRUE;
}
BOOL CDriverInstall::ThreadLoop()
{
	switch(threadflag)
	{
	case DRIVER_FILECOPY:
		{
			if(AppMakeFile())
			{
				SetEvent(hWaitEvent);
			}
		}
		break;
	case DRIVER_INSTALL:
		{
			if(DriverInstall())
			{
				SetEvent(hWaitEvent);
			}
		}
		break;
	case DRIVER_UNINSTALL:
		{
			if(DriverUnstall())
			{
				SetEvent(hWaitEvent);
			}
		}break;
	case DRIVER_CONNECTED:
		{
			if(DeviceLinked())
			{
				SetEvent(hWaitEvent);
			}
		}
		break;
	case DRIVER_SCARDSERVICE:
		{
			if(SCardService())
			{
				SetEvent(hWaitEvent);
			}
		}
		break;
	default:
		{
			SetWaitEvent(20);
		}break;
	}
	return TRUE;
}
BOOL CDriverInstall::StopDevFind()
{
	if(pThread)
	{
		pThread->PostThreadMessage(WM_DRIVERINSTALLCLOSE,0,0);
		if(threaddelay==INFINITE)
			SetEvent(threadEvent);
		WaitForSingleObject(pThread->m_hThread, INFINITE); 
		delete pThread; pThread = NULL;
	}
	return 0;
}
BOOL CDriverInstall::StartRemoteRegistry(LPCTSTR lpServicName)
{
	SC_HANDLE scm = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);//SC_MANAGER_LOCK);//
	SC_HANDLE schRegistryService;
	SERVICE_STATUS ssRegistryStatus;
	LPQUERY_SERVICE_CONFIG lpRegistryConfig;
	DWORD dwConfigSize;
	lpRegistryConfig = (LPQUERY_SERVICE_CONFIG) LocalAlloc(LPTR, MYHELP_BUFOK);
	if (lpRegistryConfig == NULL)
	{
		return FALSE;
	}

	schRegistryService = OpenService( scm, lpServicName, SERVICE_START | SERVICE_CHANGE_CONFIG| SERVICE_QUERY_STATUS|SERVICE_QUERY_CONFIG);
	if (schRegistryService == NULL)
	{
		return FALSE;
	}

	if (!QueryServiceConfig(schRegistryService, lpRegistryConfig, MYHELP_BUFOK, &dwConfigSize))
	{
		return FALSE;
	}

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
BOOL CDriverInstall::MyStartService(SC_HANDLE schService, char* szServiceName)
{
	DWORD dwWaitTime;
	DWORD dwOldCheckPoint;
	DWORD dwStartTickCount;
	SERVICE_STATUS ssStatus;
	if (!(StartService(schService, 0, NULL)))
	{
		_SFILE::logfile ("24001");
		return FALSE;
	}
	if (!(QueryServiceStatus(schService, &ssStatus)))
	{
		_SFILE::logfile ("24002_%s",szServiceName);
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
		_SFILE::logfile ("24003_%s",szServiceName);
		return TRUE;
	}
	_SFILE::logfile ("24004_%s", szServiceName);
	return FALSE;
}
BOOL CDriverInstall::ServiceProc()
{
	BOOL b=FALSE;
	threadflag=DRIVER_SCARDSERVICE;
	if(threaddelay==INFINITE)
		SetEvent(threadEvent);
	if(SetWaitEvent(5000))
	{
		_SFILE::logfile("24005");
		threadflag=DRIVER_DEFAULT;
		b=TRUE;
	}
	return b;
}
BOOL CDriverInstall::InstallProc()
{
	BOOL b=FALSE;
	threadflag=DRIVER_INSTALL;
	if(threaddelay==INFINITE)
		SetEvent(threadEvent);
	if(SetWaitEvent(50000))
	{
		_SFILE::logfile("21006");
		threadflag=DRIVER_DEFAULT;
		b=TRUE;
	}
	return b;
}
BOOL CDriverInstall::AppMakeFileProc()
{
	BOOL b=FALSE;
	threadflag=DRIVER_FILECOPY;
	if(threaddelay==INFINITE)
		SetEvent(threadEvent);
	if(SetWaitEvent(5000))
	{
		_SFILE::logfile("21006");
		threadflag=DRIVER_DEFAULT;
		b=TRUE;
	}
	return b;
}
BOOL CDriverInstall::UnInstallProc()
{
	BOOL b=FALSE;
	threadflag=DRIVER_UNINSTALL;
	if(threaddelay==INFINITE)
		SetEvent(threadEvent);
	if(SetWaitEvent(5000))
	{
		_SFILE::logfile("21007");
		threadflag=DRIVER_DEFAULT;
		b=TRUE;
	}
	return b;
}
BOOL CDriverInstall::ConnectProc()
{
	BOOL b=FALSE;
	threadflag=DRIVER_CONNECTED;
	if(threaddelay==INFINITE)
		SetEvent(threadEvent);
	if(SetWaitEvent(3000))
	{
		_SFILE::logfile("21008");
		threadflag=DRIVER_DEFAULT;
		b=TRUE;
	}
	return b;
}
BOOL CDriverInstall::SCardService()
{
	if(StartRemoteRegistry(SCardSvr))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CDriverInstall::SetWaitEvent(DWORD wait)
{
	BOOL b=FALSE;
	DWORD waitobject=0;
	hWaitEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	if(hWaitEvent)
	{
		waitobject = WaitForSingleObject(hWaitEvent,wait);
		if(waitobject==WAIT_TIMEOUT)
		{
			b=FALSE;
		}
		else if(waitobject==WAIT_OBJECT_0)
		{
			b=TRUE;
		}
		CloseHandle(hWaitEvent); hWaitEvent=NULL;
	}
	return b;
}