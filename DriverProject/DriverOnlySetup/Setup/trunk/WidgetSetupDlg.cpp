// WidgetSetupDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "WidgetSetup.h"
#include "WidgetSetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"
#define  SVRTHREAD_TIMEOUT 5000

#define  WIN_TEXT	0
#define  WIN_CLOSE  1
// CWidgetSetupDlg 대화 상자

CWidgetSetupDlg::CWidgetSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWidgetSetupDlg::IDD, pParent),
	pThread(NULL),
	bDriver(FALSE),
	m_bSilentMode(1),
	bWidget(FALSE),
	setuploop(0),
	StartType(0),
	MainStopEvent(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CWidgetSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SETUPTEXT, mSetupTxt);
}

BEGIN_MESSAGE_MAP(CWidgetSetupDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CWidgetSetupDlg 메시지 처리기

BOOL CWidgetSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	ShowHideWndSet(MAINWIN_HIDE);
	CenterWindow();
	if(ActiveInstall()==FALSE)
	{
		settext="설치 준비중";
		ShowHideWndSet(MAINWIN_SHOW);
		SetTimer(WIN_TEXT, 200,NULL);
		pThread = AfxBeginThread (ThreadFunc, this);
		return TRUE;
	}
	PostMessage(WM_CLOSE);
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CWidgetSetupDlg::OnPaint() 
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
HCURSOR CWidgetSetupDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CWidgetSetupDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	KillTimer(WIN_TEXT);
	KillTimer(WIN_CLOSE);
	if(pThread)
		pThread->PostThreadMessage(WM_QUIT, 0,0);
	CDialog::OnClose();
}

void CWidgetSetupDlg::OnDestroy()
{
	CDialog::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL CWidgetSetupDlg::PreTranslateMessage(MSG* pMsg)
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
UINT CWidgetSetupDlg::ThreadFunc (LPVOID pParam)
{
	CWidgetSetupDlg* pdlg = (CWidgetSetupDlg*) pParam;
	pdlg->ThreadLoop();
	return 0;
}
void CWidgetSetupDlg::ThreadLoop()
{
	TCHAR ph[MAX_PATH]={0,};
	GetCurrentDirectory(MAX_PATH,ph);
	TCHAR fromph[MAX_PATH]={0,};
	wsprintf(fromph, "%s\\%s",ph,"SetupFile\\*.*");
	TCHAR tempph[MAX_PATH]={0,};
	::SHGetSpecialFolderPath( NULL, tempph, CSIDL_COMMON_APPDATA , TRUE );
	_SFILE::FileCopy2(m_hWnd, fromph,tempph);
	if(bDriver==FALSE)
	{
		if(CStaticMyFile::_tmain(MYQ_AQ20ADEVICE_NAME)==0)
		{
			settext="드라이버 설치 중";
			TCHAR exedriverph[MAX_PATH];
			wsprintf(exedriverph, "%s\\%s",tempph,"MyQWidget\\DriverSetup.exe");
			if(CStaticMyFile::ActiveExe(exedriverph,TRUE))
			{
				if(CStaticMyFile::_tmain(MYQ_AQ20ADEVICE_NAME))
				{
					settext="스마트카드 서비스 등록중입니다";
					SmartService();
					bDriver=TRUE;
				}
			}
		}
	}
	if(bDriver)
	{
		settext="설치가 완료되었습니다!!";
	}
	TCHAR removeph[MAX_PATH]={0,};
	wsprintf(removeph, "%s\\%s",tempph,"MyQWidget");
	_SFILE::RemoveDirectoryS(removeph, m_hWnd);
	SetTimer(WIN_CLOSE, 1000,NULL);
}
BOOL CWidgetSetupDlg::ActiveInstall()
{
	bDriver = _SFILE::FindDriverFile("AnyV2310.sys");
	if(bDriver)
	{
		return TRUE;
	}
	return FALSE;
}
void CWidgetSetupDlg::ShowHideWndSet(int flag)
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
void CWidgetSetupDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}

void CWidgetSetupDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case WIN_TEXT: SetupText();
		break;
	case WIN_CLOSE: PostMessage(WM_CLOSE);	KillTimer(WIN_CLOSE);
		break;
	}
	CDialog::OnTimer(nIDEvent);
}
void CWidgetSetupDlg::SetupText()
{
	CString buf;
	switch(setuploop)
	{
	case 0: buf=".";
		break;
	case 1: buf="..";
		break;
	case 2:  buf="...";
		break;
	}
	mSetupTxt.SetWindowText(settext+buf);
	setuploop++;
	setuploop%=3;
}
BOOL CWidgetSetupDlg::installWidget()
{
	return FALSE;
}
BOOL CWidgetSetupDlg::StartRemoteRegistry(LPCTSTR lpServicName)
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
BOOL CWidgetSetupDlg::MyStartService(SC_HANDLE schService, char* szServiceName)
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
BOOL CWidgetSetupDlg::ChangePokoExe()
{
	HWND tohwnd=::FindWindow("PokoClass", NULL);
	if(tohwnd)
	{
		_MFILE::ProcessKill("Poko.exe");
	}
	char phold[MAX_PATH]={0,};
	sprintf(phold,"%s%s",MYQ_PLUGROOT,"Poko.exe");
	char phnew[MAX_PATH];
	GetModuleFileName(0,phnew,MAX_PATH);
	char * ActiveName =strrchr(phnew,'\\');
	ActiveName++;
	strcpy(ActiveName,"Poko.exe");
	_SFILE::logfile("%s",phnew);
	if(_SFILE::FileRemoveCopy(phold,phnew,FALSE))
	{
		if(_MFILE::ActiveExe(phold))
		{
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CWidgetSetupDlg::SmartService()
{
	BOOL b = TRUE;
	if(SetServiceThread())
	{
		DWORD wait = WaitForSingleObject(pServiceThread->m_hThread, SVRTHREAD_TIMEOUT);
		if(wait==WAIT_TIMEOUT)
		{
			_SFILE::logfile("서비스등록 실패");
			b=FALSE;	StopServiceThread();
		}
		delete pServiceThread; pServiceThread = NULL;
	}
	return b;
}
BOOL CWidgetSetupDlg::SetServiceThread()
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
BOOL CWidgetSetupDlg::StopServiceThread()
{
	if(pServiceThread)
	{
		TerminateThread(pServiceThread->m_hThread,0); 
		WaitForSingleObject(pServiceThread->m_hThread, INFINITE);
	}
	return 0;
}
UINT CWidgetSetupDlg::ServiceThreadProc(LPVOID param)
{
	CWidgetSetupDlg* d=(CWidgetSetupDlg*)param;
	if(d->StartRemoteRegistry(SCardSvr))
	{
		_SFILE::logfile("서비스등록 완료");
	}
	return TRUE;
}