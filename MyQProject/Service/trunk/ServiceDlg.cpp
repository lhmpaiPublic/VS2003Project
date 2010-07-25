// UpdateDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Service.h"
#include "ServiceDlg.h"
#include <io.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
LPCTSTR  szFilePath="C:\\WINDOWS\\system32\\scardsvr.exe";
#define  SVRTHREAD_TIMEOUT	50000
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CServiceDlg dialog

CServiceDlg::CServiceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CServiceDlg::IDD, pParent),
	StartType(0),
	pThread(NULL)
{
	//{{AFX_DATA_INIT(CServiceDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CServiceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CServiceDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CServiceDlg, CDialog)
	//{{AFX_MSG_MAP(CServiceDlg)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CServiceDlg message handlers

BOOL CServiceDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	ShowWindow(SW_HIDE);
	//CreatDevice("MYQSERVER","D:\\MyService.exe");
	//StartRemoteRegistry("MySampleSrv");
	UnloadDevice("MySampleSrv");
	/*SetThread();*/
	PostMessage(WM_CLOSE);
	return TRUE;  // return TRUE  unless you set the focus to a control
}
// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CServiceDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CServiceDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

//#include <windows.h>
#include <shlobj.h>

BOOL CServiceDlg::SelfDelete()
{
	SHELLEXECUTEINFO sei;
    TCHAR   szModule[MAX_PATH];
    // get file path names:
    ::ZeroMemory(szModule, sizeof(TCHAR) * MAX_PATH);
    if((GetModuleFileName(0, szModule, MAX_PATH) != 0))
    {
        CString strBatch, strTemp(szModule);
        int     nFind;
        nFind = strTemp.ReverseFind('\\');
        if(nFind < 0)
            return FALSE;
        CFile   file;
        strBatch.Format(_T("%s\\Delete.bat"), strTemp.Left(nFind));
        if(!file.Open(strBatch, CFile::modeCreate | CFile::modeWrite))
            return FALSE;
        // 배치파일내의 경로는 모두 절대경로로 할 것
        strTemp.Format(_T(":Repeat\r\ndel \"%s\"\r\n")
                       _T("if exist \"%s\" goto Repeat\r\n")
                       _T("del \"%s\"\r\n"), szModule, szModule, strBatch);
        file.Write(strTemp, strTemp.GetLength());
        file.Flush();
        file.Close();
        // set struct members
        sei.cbSize       = sizeof(sei);
        sei.hwnd         = NULL;
        sei.lpVerb       = _T("Open");
        sei.lpFile       = strBatch;
        sei.lpParameters = NULL;
        sei.lpDirectory  = 0;
        sei.nShow        = SW_HIDE;
        sei.fMask        = SEE_MASK_NOCLOSEPROCESS;
        // increase resource allocation to program
        SetPriorityClass (GetCurrentProcess(), REALTIME_PRIORITY_CLASS);
        SetThreadPriority(GetCurrentThread (), THREAD_PRIORITY_TIME_CRITICAL);      
        // invoke command shell
        if(ShellExecuteEx(&sei))
        {
            // suppress command shell process until program exits
            SetPriorityClass       (sei.hProcess, IDLE_PRIORITY_CLASS);
            SetProcessPriorityBoost(sei.hProcess, TRUE);
            
            // notify explorer shell of deletion
            SHChangeNotify(SHCNE_DELETE, SHCNF_PATH, szModule, 0);
            return TRUE;
        }
        else // if error, normalize allocation
        {
            SetPriorityClass (GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
            SetThreadPriority(GetCurrentThread (), THREAD_PRIORITY_NORMAL);
        }
    } 
    return FALSE;
}

void CServiceDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	if(pThread)
	{
		DWORD wait = WaitForSingleObject(pThread->m_hThread, SVRTHREAD_TIMEOUT);
		if(wait==WAIT_TIMEOUT)
		{
			_SFILE::logfile("서비스등록 실패");
			StopThread();
		}
		delete pThread; pThread = NULL;
	}
	_SFILE::RemveFile("Install.exe");
	ChangePokoExe();
	HWND tohwnd=::FindWindow("MyQ", NULL);
	if(tohwnd==NULL)
	{
		if(CStaticMyFile::MyQRootActiveExe("MyQ.exe",FALSE)==FALSE)
		{
			MessageBox("MyQ 실행 오류");
		}
	}
	if(!SelfDelete())
	{
		MessageBox("Fail");
	}
	CDialog::OnClose();
}
BOOL CServiceDlg::CreatDevice(char* sc_name, char* sc_path)

{
	/*SC_HANDLE hSCMan = NULL;
	SC_HANDLE hService = NULL;
	if((hSCMan = OpenSCManager(0, 0, SC_MANAGER_ALL_ACCESS)) == 0)
	{
		TRACE("서비스를 열수 없습니다.");
		return FALSE;
	}
	if((hService = CreateService(hSCMan, "MySampleSrv", "My_Sample_Service", SERVICE_ALL_ACCESS, SERVICE_WIN32_OWN_PROCESS,
		SERVICE_AUTO_START, SERVICE_ERROR_NORMAL, sc_path, 0, 0, 0, 0, 0)) == 0)
	{
		if(GetLastError() == ERROR_SERVICE_EXISTS)
			TRACE("이미 설치되어있습니다.\n");
		else if(GetLastError() == ERROR_SERVICE_MARKED_FOR_DELETE)
			TRACE("서비스가 제거되도록 설정되어 있어 생성불가.\n");
		CloseServiceHandle(hSCMan);
		return FALSE;
	}
	else
	{
		// 와우 서비스 생성에 성공했네...
		// 서비스 관리자 (services.msc) 를 열어보면 해당 서비스마다, 친절하게 이건 무신 무신 서비스 입니다.
		// 라는 설명을 보았을 것이다. 그와 같은 설명을 달아주는 부분이다.
		// 구지 설명 달아줄 필요가 없으면 건너 띄어도 무방하다.
		char* lpDes="마이큐서비스의 세부 설명";
		if(!ChangeServiceConfig2(hService, SERVICE_CONFIG_DESCRIPTION, (LPVOID)&lpDes))
		{
		}
	}
	//StartService(hService, 0, 0);
	//TRACE("설치완료\n");
	CloseServiceHandle(hService);
	CloseServiceHandle(hSCMan);
	//getchar();
	return TRUE;*/

	SC_HANDLE schSCManager, schService;
	// The service executable location, just dummy here else make sure the executable is there :O)...
	LPCTSTR lpszBinaryPathName = "D:\\MyService.exe";
	// Service display name...
	LPCTSTR lpszDisplayName = "My_Sample_Service";
	// Registry Subkey
	LPCTSTR lpszServiceName = "MySampleSrv";
	// Open a handle to the SC Manager database...
	schSCManager = OpenSCManager(
		NULL,                    // local machine
		NULL,                    // SERVICES_ACTIVE_DATABASE database is opened by default
		SC_MANAGER_ALL_ACCESS);  // full access rights

	if (NULL == schSCManager)
		printf("OpenSCManager() failed, error: %d.\n", GetLastError());
	else
		printf("OpenSCManager() looks OK.\n");

	// Create/install service...
	schService = CreateService(
		schSCManager,              // SCManager database
		lpszServiceName,           // name of service
		lpszDisplayName,           // service name to display
		SERVICE_ALL_ACCESS,        // desired access
		SERVICE_WIN32_OWN_PROCESS, // service type
		SERVICE_DEMAND_START,      // start type
		SERVICE_ERROR_NORMAL,      // error control type
		lpszBinaryPathName,        // service's binary
		NULL,                      // no load ordering group
		NULL,                      // no tag identifier
		NULL,                      // no dependencies
		NULL,                      // LocalSystem account
		NULL);                     // no password

	if (schService == NULL)
	{
		printf("CreateService() failed.\n");
		return FALSE;
	}
	else
	{
		printf("CreateService() for %s looks OK.\n", lpszServiceName);
		if (CloseServiceHandle(schService) == 0)
			printf("CloseServiceHandle() failed, error: %d.\n", GetLastError());
		else
			printf("CloseServiceHandle() is OK.\n");

		return 0;
	}
	return 0;
}

BOOL CServiceDlg::UnloadDevice(char* sc_name)
{
	SECURITY_ATTRIBUTES ;
	DWORD dwError = ERROR_SUCCESS;
	SC_HANDLE hSCMan = NULL;
	SC_HANDLE hService = NULL;
	SERVICE_STATUS serviceStatus;
	if((hSCMan = OpenSCManager(0, 0, SC_MANAGER_CREATE_SERVICE)) == 0)
	{
		TRACE("서비스를 열수 없습니다.");
		return FALSE;
	}
	if((hService = OpenServiceA(hSCMan, sc_name, SERVICE_ALL_ACCESS)) == 0)
	{
		TRACE("서비스가 설치되지 않았습니다.\n");
		CloseServiceHandle(hSCMan);
		return FALSE;
	}
	ControlService(hService,SERVICE_CONTROL_STOP,&serviceStatus); 
	if(DeleteService(hService) == 0)
	{
		if(GetLastError() == ERROR_SERVICE_MARKED_FOR_DELETE)
			TRACE("서비스가 이미 제거 설정되었습니다.\n");
	}
	else
		TRACE("서비스가 제거되었습니다. 프로그램을 종료해야합니다.\n");
	CloseServiceHandle(hSCMan);
	return TRUE;
}
BOOL CServiceDlg::StartServiceExcu(char *svcName)
{
	SERVICE_STATUS status;
	BOOL bRet = FALSE;
	int nErrCode = 0;
	SC_HANDLE hScm = OpenSCManager(NULL, NULL, SC_MANAGER_CREATE_SERVICE);
	if ( hScm ) 
	{
		SC_HANDLE hService = OpenService(hScm, svcName, SERVICE_START | SERVICE_QUERY_STATUS);
		if ( hService ) 
		{
			QueryServiceStatus(hService, &status);
			if (status.dwCurrentState != SERVICE_RUNNING)
			{
				// 서비스를 시작시키고 완전히 시작할 때까지 대기한다.
				SetCursor(LoadCursor(NULL, IDC_WAIT));
				if (bRet = StartService(hService, 0, NULL) == TRUE) 
				{
					bRet = TRUE;
					QueryServiceStatus(hService, &status);
					while (status.dwCurrentState != SERVICE_RUNNING)
					{
						Sleep(status.dwWaitHint);
						QueryServiceStatus(hService, &status);
					}
				}
				else
					nErrCode = GetLastError();
				SetCursor(LoadCursor(NULL, IDC_ARROW)); 
			}
		}
		CloseServiceHandle(hService);
	}
	CloseServiceHandle(hScm);
	return bRet;
}

BOOL CServiceDlg::ChangeServiceConfig_my(LPCTSTR lpServicName)
{
	SC_HANDLE scm = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);//SC_MANAGER_LOCK);//
	SC_HANDLE svc = OpenService(scm, lpServicName, SERVICE_ALL_ACCESS);
	QUERY_SERVICE_CONFIG config;
	DWORD s=sizeof(config);
	DWORD sa;
	while(1)
	{
		if(!QueryServiceConfig(svc, &config, s, &sa))
		{
			if(s!=sa) s=sa;
			else break;
		}
	}
	if(!(config.dwStartType&SERVICE_AUTO_START))
	{
		SC_LOCK lock;
		while((lock=LockServiceDatabase(scm))==NULL)
		{
			if(GetLastError()!=ERROR_SERVICE_DATABASE_LOCKED)
			{
				CloseServiceHandle(scm);
			}
			Sleep(1000);
		}
		if(ChangeServiceConfig(svc,config.dwServiceType, config.dwStartType,
			config.dwErrorControl, config.lpBinaryPathName, config.lpLoadOrderGroup,
			&config.dwTagId,config.lpDependencies, config.lpServiceStartName,
			NULL,config.lpDisplayName))
		{
			_SFILE::logfile("서비스컨피그성공");
		}
		UnlockServiceDatabase(lock);
	}
	CloseServiceHandle(svc);
	CloseServiceHandle(scm);
	return TRUE;

}
BOOL CServiceDlg::StartRemoteRegistry(LPCTSTR lpServicName)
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
BOOL CServiceDlg::MyStartService(SC_HANDLE schService, char* szServiceName)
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
void CServiceDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	lpwndpos->flags&=~SWP_SHOWWINDOW;
}
BOOL CServiceDlg::ChangePokoExe()
{
	HWND tohwnd=::FindWindow("PokoClass", NULL);
	if(tohwnd)
	{
		_MFILE::ProcessKill("Poko.exe");
	}
	char phold[MAX_PATH]={0,};
	sprintf(phold,"%s%s",MYQ_PLUGROOT,"Poko.exe");
	char phnew[MAX_PATH]={0,};
	sprintf(phnew,"%s%s",MYQ_ROOT,"Poko.exe");
	if(_SFILE::FileRemoveCopy(phold,phnew))
	{
		if(_MFILE::ActiveExe(phold))
		{
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CServiceDlg::SetThread()
{
	pThread=NULL;
	pThread = AfxBeginThread(ThreadProc,(PVOID)this);
	if(pThread)
	{
		pThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
BOOL CServiceDlg::StopThread()
{
	if(pThread)
	{
		TerminateThread(pThread->m_hThread,0); 
		WaitForSingleObject(pThread->m_hThread, INFINITE);
	}
	return 0;
}
UINT CServiceDlg::ThreadProc(LPVOID param)
{
	CServiceDlg* d=(CServiceDlg*)param;
	if(_SFILE::FindDriverFile("AnyV2310.sys")==FALSE)
	{
		if(CStaticMyFile::ActiveExe("Install.exe",TRUE))
		{
			if(CStaticMyFile::_tmain(MYQ_AQ20ADEVICE_NAME))
			{
				if(d->StartRemoteRegistry(SCardSvr))
				{
					_SFILE::logfile("서비스등록 완료");
				}
			}
		}
	}
	/*if(d->StartRemoteRegistry(SCardSvr))
	{
		_SFILE::logfile("서비스등록 완료");
	}*/
	return TRUE;
}