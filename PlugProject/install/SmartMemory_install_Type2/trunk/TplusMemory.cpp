// TplusMemory.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "TplusMemory.h"
#include "TplusMemoryDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
HANDLE hMutex=NULL;
/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryApp

BEGIN_MESSAGE_MAP(CTplusMemoryApp, CWinApp)
	//{{AFX_MSG_MAP(CTplusMemoryApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryApp construction

CTplusMemoryApp::CTplusMemoryApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTplusMemoryApp object

CTplusMemoryApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryApp initialization

BOOL CTplusMemoryApp::InitInstance()
{
	HWND hwnd=FindWindow("MainClass", NULL);
	if(hwnd)
	{
		CStaticMyFile::logfile("MainClass실행중일때 실행방지");
		SetForegroundWindow(hwnd);
		return FALSE;
	}
	hwnd=FindWindow("AutoRunClass", NULL);
	if(hwnd)
	{
		CStaticMyFile::logfile("AutoRunClass실행중일때 실행방지");
		SetForegroundWindow(hwnd);
		return FALSE;
	}
	AfxEnableControlContainer();
	WNDCLASS wc;
	::GetClassInfo(AfxGetInstanceHandle(),_T("#32770"),&wc);
	wc.lpszClassName=_T("AutoRunClass");
	AfxRegisterClass(&wc);
	SetRegistryKey(_T("AnyQuitous"));
	RegSetting = AfxGetApp()->GetProfileString("Setting","PlugInstall");
	if(RegSetting=="")
		AfxGetApp()->WriteProfileString("Setting","PlugInstall","FALSE");
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
	char dir[128];
	GetModuleFileName(0,dir,sizeof(dir));
	char * ActiveName =strrchr(dir,'\\');
	ActiveName++;
	strcpy(ActiveName,"ConnectionCord.bt");
	CStaticMyFile::logfile("%s\n",dir);
	FILE *f=NULL;
	if((f=fopen(dir,"rt")) == NULL) 
	{
		AfxMessageBox("파일이 없습니다 재부팅해주세요");
		return false;
	}
	fread(COOPER,12,1,f);
	fclose(f); f=NULL;
	CStaticMyFile::logfile("스마트인스톨을 시작:%s", COOPER);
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
	CTplusMemoryDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
		CStaticMyFile::logfile("끝:OnOK");
		ExitInstance();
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

int CTplusMemoryApp::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if(hMutex)
	{
		ReleaseMutex(hMutex); CloseHandle(hMutex); hMutex=NULL;
	}
	CStaticMyFile::logfile("스마트인스톨을 끝:%s", COOPER);
	return CWinApp::ExitInstance();
}
