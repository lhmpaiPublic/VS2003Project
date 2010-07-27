// WidgetSetupDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "DriverSetup.h"
#include "DriverSetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//서비스 등록 상수값
#define  SCardSvr		"SCardSvr"
#define  SCardDrv		"SCardDrv"
#define  SVRTHREAD_TIMEOUT 5000
//타이머 상수값
#define  WIN_CLOSE  1

//진행 애니메이션 이벤트 설정 flag 상수값
#define  ANITHREAD_HIDE	0
#define  ANITHREAD_SHOW 1
#define  ANITHREAD_CLOSE 2

// CDriverSetupDlg 대화 상자


CDriverSetupDlg::CDriverSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDriverSetupDlg::IDD, pParent),
	pThread(NULL),
	bDriver(FALSE),
	m_bSilentMode(1),
	StartType(0),
	LoadLoopTime(INFINITE),
	pLoadThread(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDriverSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMAGEANIMATE, mAni);
}

BEGIN_MESSAGE_MAP(CDriverSetupDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CDriverSetupDlg 메시지 처리기

BOOL CDriverSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	ShowHideWndSet(MAINWIN_HIDE);
	CenterWindow();
	//진행화면 스래드 생성부분
	//CStaticGDI::hUse = ::AfxGetInstanceHandle();
	//SettingMask(IDR_IMAG1_MASK);
	//mAni.init(NULL,this,IDR_IMAG1_1,16,IDS_LOADPOS,NULL,30,TRUE);
	//LoadthreadEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
	char ph[MAX_PATH];
	GetModuleFileName(0,ph,MAX_PATH);
	char * ActiveName =strrchr(ph,'\\');
	ActiveName++;
	strcpy(ActiveName,"install.exe");
	_SFILE::logfile ("드라이버경로:%s",ph);
	if(_SFILE::FindFileAndFolder(ph))
	{
		//SetLoopTimeEvent(ANITHREAD_SHOW);
		//SetLoadThread();
		pThread = AfxBeginThread (ThreadFunc, this);
	}
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CDriverSetupDlg::OnPaint() 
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
HCURSOR CDriverSetupDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CDriverSetupDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(pThread)
	{
		if(pThread->m_hThread)
			pThread->PostThreadMessage(WM_QUIT, 0,0);
	}
	StopLoadThread();
	_MFILE::SetWaitTime(1000);
	TCHAR currentph[MAX_PATH];
	GetCurrentDirectory(MAX_PATH, currentph);
	TCHAR removeph[MAX_PATH];
	wsprintf(removeph,"%s\\%s",currentph,"Install.exe");
	_SFILE::RemoveDirectoryS(removeph,m_hWnd);
	_MFILE::SetWaitTime(1000);
	SelfDelete();
	CDialog::OnClose();
}

void CDriverSetupDlg::OnDestroy()
{
	CDialog::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL CDriverSetupDlg::PreTranslateMessage(MSG* pMsg)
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
UINT CDriverSetupDlg::ThreadFunc (LPVOID pParam)
{
	CDriverSetupDlg* pdlg = (CDriverSetupDlg*) pParam;
	pdlg->ThreadLoop();
	return 0;
}
void CDriverSetupDlg::ThreadLoop()
{	
	if(_MFILE::ActiveExe("Install.exe",TRUE))
	{
		if(_MFILE::_tmain(MYQ_AQ20ADEVICE_NAME)==0)
		{
			MessageBox("드라이버 설치를 실패!!");
		}
		else
		{
			bDriver=TRUE;
		}
	}
	SetTimer(WIN_CLOSE, 1000,NULL);
}
BOOL CDriverSetupDlg::ActiveInstall()
{
	bDriver = _SFILE::FindDriverFile("AnyV2310.sys");
	if(bDriver)
	{
		return TRUE;
	}
	return FALSE;
}
void CDriverSetupDlg::ShowHideWndSet(int flag)
{
	switch(flag)
	{
	case MAINWIN_HIDE:  m_bSilentMode=TRUE;	ShowWindow(SW_HIDE);
		break;
	case MAINWIN_SHOW: m_bSilentMode=FALSE; ShowWindow(SW_SHOWNORMAL);
		break;
	}
}
void CDriverSetupDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}

void CDriverSetupDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case WIN_CLOSE: PostMessage(WM_CLOSE);	KillTimer(WIN_CLOSE);
		break;
	}
	CDialog::OnTimer(nIDEvent);
}

BOOL CDriverSetupDlg::StartRemoteRegistry(LPCTSTR lpServicName)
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
BOOL CDriverSetupDlg::MyStartService(SC_HANDLE schService, char* szServiceName)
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

BOOL CDriverSetupDlg::SmartService()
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
BOOL CDriverSetupDlg::SetServiceThread()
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
BOOL CDriverSetupDlg::StopServiceThread()
{
	if(pServiceThread)
	{
		TerminateThread(pServiceThread->m_hThread,0); 
		WaitForSingleObject(pServiceThread->m_hThread, INFINITE);
	}
	return 0;
}
UINT CDriverSetupDlg::ServiceThreadProc(LPVOID param)
{
	CDriverSetupDlg* d=(CDriverSetupDlg*)param;
	if(d->StartRemoteRegistry(SCardSvr))
	{
		_SFILE::logfile("서비스등록 완료");
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Loadding 진행화면 스래드
//|
//---------------------------------------------------------------
BOOL CDriverSetupDlg::SetLoadThread()
{
	pLoadThread = AfxBeginThread(LoadThreadProc,(PVOID)this);
	if(pLoadThread)
	{
		pLoadThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
UINT CDriverSetupDlg::LoadThreadProc(LPVOID param)
{
	CDriverSetupDlg* d=(CDriverSetupDlg*)param;
	_SFILE::logfile("스래드 생성");
	while(TRUE)
	{
		MSG msg;
		BOOL res=PeekMessage(&msg,NULL, 0,0,PM_REMOVE);
		WaitForSingleObject(d->LoadthreadEvent,d->LoadLoopTime);
		if(res)
		{
			if(msg.message==WM_MYTHREADCLOSE)
			{
				break;
			}
		}
		else
		{
			d->LoadThreadLoop();
		}
	}
	CloseHandle(d->LoadthreadEvent); d->LoadthreadEvent=NULL;
	return TRUE;
}
void CDriverSetupDlg::SetLoopTimeEvent(DWORD flag)
{
	switch(flag)
	{
	case ANITHREAD_HIDE:
		{
			ShowHideWndSet(MAINWIN_HIDE);LoadLoopTime=INFINITE;
		}
		break;
	case ANITHREAD_SHOW:
		{
			ShowHideWndSet(MAINWIN_SHOW); LoadLoopTime=ANI_LOOPTIME;	SetEvent(LoadthreadEvent);
		}
		break;
	case ANITHREAD_CLOSE:
		{
			ShowHideWndSet(MAINWIN_HIDE);
			if(LoadLoopTime==INFINITE)
			{
				LoadLoopTime=ANI_LOOPTIME;	SetEvent(LoadthreadEvent);
			}
		}
		break;
	}
}
BOOL CDriverSetupDlg::LoadThreadLoop()
{
	mAni.stepLoop(MAINTHREAD_DELAYTIME);
	return TRUE;
}

BOOL CDriverSetupDlg::StopLoadThread()
{
	if(pLoadThread)
	{
		if(pLoadThread->m_hThread)
		{
			SetLoopTimeEvent(ANITHREAD_CLOSE);
			pLoadThread->PostThreadMessage(WM_MYTHREADCLOSE,0,0);
			WaitForSingleObject(pLoadThread->m_hThread, INFINITE); 
			delete pLoadThread; pLoadThread = NULL;
		}
	}
	return 0;
}
BOOL CDriverSetupDlg::SettingMask(DWORD mask)
{
	CImage Image;
	CBitmap mpMask;
	if(CStaticGDI::ImageLoad(CStaticGDI::hUse,mask,"IMAGE",Image))
	{
		if(!Image.IsNull())
		{
			mpMask.Attach(HBITMAP(Image));
			COLORREF TansColor1=RGB(254,254,254);
			COLORREF TansColor2=RGB(1,1,1);
			CStaticGDI::SetShapeBitmap(m_hWnd,mpMask,TansColor1,TansColor2,TRUE,TRUE);
			mpMask.Detach();
			Image.Destroy();
			return TRUE;
		}
	}
	return FALSE;
}
#include <shlobj.h>
BOOL CDriverSetupDlg::SelfDelete()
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