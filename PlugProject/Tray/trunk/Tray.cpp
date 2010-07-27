// Tray.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "SmartCardFindDlg.h"
#include "Tray.h"
#include "TrayDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTrayApp

BEGIN_MESSAGE_MAP(CTrayApp, CWinApp)
	//{{AFX_MSG_MAP(CTrayApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTrayApp construction

CTrayApp::CTrayApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
//////////////////////////////////////////////////////////////////////////
//
// 2007.01.13 jbc add
//
//////////////////////////////////////////////////////////////////////////
	m_bIsFirstApp=TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTrayApp object

CTrayApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTrayApp initialization


//////////////////////////////////////////////////////////////////////////
//
// 2007.01.13 jbc add
//
//////////////////////////////////////////////////////////////////////////
bool CTrayApp::FirstInstance()
{
	if(!m_bIsFirstApp) return true;

	m_bIsFirstApp=false;
	
	HANDLE hMutexOneInstance = ::CreateMutex(NULL, TRUE, _T("Tray")); 
	if(::GetLastError() == ERROR_ALREADY_EXISTS) 
	{
		CloseHandle(hMutexOneInstance);
		ExitProcess(0);	
	}

	if(hMutexOneInstance) ::ReleaseMutex(hMutexOneInstance); 
	
	return true;
}
BOOL CTrayApp::InitInstance()
{
	WNDCLASS wc;
	::GetClassInfo(AfxGetInstanceHandle(),_T("#32770"),&wc);
	wc.lpszClassName=_T("PokoClass");
	AfxRegisterClass(&wc);

//////////////////////////////////////////////////////////////////////////
//
// 2007.01.13 jbc add
//
//////////////////////////////////////////////////////////////////////////
	if (!FirstInstance())
	{
		return FALSE; 
	}

	AfxEnableControlContainer();

	SetRegistryKey(_T("AnyQuitous"));
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
	ZeroMemory(&sInfo, sizeof(STARTUPINFO));
	sInfo.cb                  = sizeof(STARTUPINFO); 
	sInfo.lpReserved      = NULL; 
	sInfo.lpReserved2    = NULL; 
	sInfo.cbReserved2   = 0; 
	sInfo.lpDesktop       = NULL; 
	sInfo.lpTitle             = NULL; 
	sInfo.dwFlags          = STARTF_USESHOWWINDOW|STARTF_USESTDHANDLES; 
	sInfo.dwX                = 0; 
	sInfo.dwY                = 0; 
	sInfo.dwFillAttribute  = 0; 
	sInfo.wShowWindow = SW_SHOW; 
	CStaticMyFile::logfile("Tray 시작");
	CTrayDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	CStaticMyFile::logfile("Tray 끝");
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

int CTrayApp::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	return CWinApp::ExitInstance();
}
