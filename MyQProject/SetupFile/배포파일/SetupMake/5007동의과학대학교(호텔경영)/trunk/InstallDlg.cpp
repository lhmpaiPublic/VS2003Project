// InstallDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "Install.h"
#include "InstallDlg.h"
#include ".\installdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CInstallDlg 대화 상자
#define  WM_INSTALLSTART_MSG WM_USER+41

//스래드 종료 유저 메시지
#define  WM_MYTHREADCLOSE	WM_USER+91
//메인 스래드 딜레이 타임
DWORD CInstallDlg::threaddelay=15;

CInstallDlg::CInstallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CInstallDlg::IDD, pParent),
	m_bSilentMode(TRUE),
	threadEvent(NULL),
	pThread(NULL),
	pDriverInstall(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osv); 
	_SFILE::logfile("21001_%d",osv.dwMajorVersion);
}

void CInstallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CInstallDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_CLOSE()
	ON_MESSAGE(WM_INSTALLSTART_MSG, InstallStartMsg)
	ON_MESSAGE(WM_WINDOWCLOSE_MSG, WindowCloseMsg)
END_MESSAGE_MAP()


// CInstallDlg 메시지 처리기

BOOL CInstallDlg::OnInitDialog()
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

void CInstallDlg::OnPaint() 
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
HCURSOR CInstallDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CInstallDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}
void CInstallDlg::initClass()
{
	pDriverInstall= new CInstallClassManager;
	if(pDriverInstall)
	{
		pDriverInstall->init();
		pDriverInstall->SetManger(pDriverInstall);
	}	
}
void CInstallDlg::DeleteClass()
{
	if(pDriverInstall)
	{
		delete pDriverInstall; pDriverInstall=NULL;
	}
}
BOOL CInstallDlg::SetThread()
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
UINT CInstallDlg::ThreadProc(LPVOID param)
{
	CInstallDlg* d=(CInstallDlg*)param;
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
			WaitForSingleObject(d->threadEvent,CInstallDlg::threaddelay);
			d->ThreadLoop();
		}
	}
	CloseHandle(d->threadEvent); d->threadEvent=NULL;
	return TRUE;
}
BOOL CInstallDlg::ThreadLoop()
{
	step();
	Draw();
	return TRUE;
}
BOOL CInstallDlg::StopDevFind()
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
void CInstallDlg::step()
{
	if(pDriverInstall)
		pDriverInstall->step(15);
}
void CInstallDlg::Draw()
{
	if(pDriverInstall)
		pDriverInstall->Draw();
}
void CInstallDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	StopDevFind();
	DeleteClass();
	_GRAPHICGDI::ResourceFreeLibrary();
	_SFILE::logfile("21018");
	CDialog::OnClose();
}

BOOL CInstallDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialog::PreTranslateMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CInstallDlg::InstallStartMsg(WPARAM wParam, LPARAM lParam)
{
	initClass();
	return S_OK;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CInstallDlg::WindowCloseMsg(WPARAM wParam, LPARAM lParam)
{
	if(_PROC::ExistProcess("MyQ.exe")==FALSE)
	{
		CString MYQexe=_SFILE::ProgramPathMake("AnyMyQWidget\\MyQ.exe");
		if(_RUN::ActiveExe(MYQexe,FALSE)==FALSE)
		{
			MessageBox("Widget 설치중에 설치파일 실행이 막혔습니다");
		}
	}
	PostMessage(WM_CLOSE);
	return S_OK;
}