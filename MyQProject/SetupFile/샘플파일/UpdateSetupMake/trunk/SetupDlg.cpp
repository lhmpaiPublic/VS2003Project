// SetupDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "Setup.h"
#include "SetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSetupDlg 대화 상자

#define  WM_INSTALLSTART_MSG WM_USER+41

//스래드 종료 유저 메시지
#define  WM_MYTHREADCLOSE	WM_USER+91
//메인 스래드 딜레이 타임
DWORD CSetupDlg::threaddelay=15;

CSetupDlg::CSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupDlg::IDD, pParent),
	m_bSilentMode(TRUE),
	threadEvent(NULL),
	pThread(NULL),
	pInstallManager(NULL)
{
//	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osv); 
	_SFILE::logfile("운영체제버전:%s",osv.dwMajorVersion == 6 ? "VISTA":osv.dwMajorVersion == 5?"XP":"버전모름");
}

void CSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CSetupDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_CLOSE()
	ON_MESSAGE(WM_INSTALLSTART_MSG, InstallStartMsg)
END_MESSAGE_MAP()


// CSetupDlg 메시지 처리기

BOOL CSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	_GRAPHICGDI::ResourceLoadLibrary(NULL);
	SetThread();
	PostMessage(WM_INSTALLSTART_MSG);
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CSetupDlg::OnPaint() 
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
HCURSOR CSetupDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}
void CSetupDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}
void CSetupDlg::initClass()
{
	pInstallManager= new CInstallClassManager;
	if(pInstallManager)
	{
		pInstallManager->init();
		pInstallManager->SetManger(pInstallManager);
	}	
}
void CSetupDlg::DeleteClass()
{
	if(pInstallManager)
	{
		delete pInstallManager; pInstallManager=NULL;
	}
}
BOOL CSetupDlg::SetThread()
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
UINT CSetupDlg::ThreadProc(LPVOID param)
{
	CSetupDlg* d=(CSetupDlg*)param;
	while(TRUE)
	{
		MSG msg;
		BOOL res=PeekMessage(&msg,NULL, 0,0,PM_REMOVE);
		if(res)
		{
			if(msg.message==WM_MYTHREADCLOSE)
			{
				break;
			}
		}
		else
		{
			WaitForSingleObject(d->threadEvent,CSetupDlg::threaddelay);
			d->ThreadLoop();
		}
	}
	CloseHandle(d->threadEvent); d->threadEvent=NULL;
	return TRUE;
}
BOOL CSetupDlg::ThreadLoop()
{
	step();
	Draw();
	return TRUE;
}
BOOL CSetupDlg::StopDevFind()
{
	if(pThread)
	{
		if(pThread->m_hThread)
		{
			pThread->PostThreadMessage(WM_MYTHREADCLOSE,0,0);
			if(threaddelay==INFINITE)
				SetEvent(threadEvent);
			WaitForSingleObject(pThread->m_hThread, INFINITE); 
		}
		delete pThread; pThread = NULL;
	}
	return 0;
}
void CSetupDlg::step()
{
	if(pInstallManager)
		pInstallManager->step(15);
}
void CSetupDlg::Draw()
{
	if(pInstallManager)
		pInstallManager->Draw();
}
void CSetupDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	StopDevFind();
	DeleteClass();
	_GRAPHICGDI::ResourceFreeLibrary();
	_SFILE::logfile("설치작업 모두 종료");
	if(SelfDelete())
	{
		_SFILE::logfile("자신 스스로 삭제 성공");
	}
	CDialog::OnClose();
}

BOOL CSetupDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::PreTranslateMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CSetupDlg::InstallStartMsg(WPARAM wParam, LPARAM lParam)
{
	initClass();
	PostMessage(WM_CLOSE);
	return S_OK;
}
#include <windows.h>
#include <shlobj.h>
BOOL CSetupDlg::SelfDelete()
{
	ShowWindow(SW_HIDE);
	AfxGetApp()->HideApplication();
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