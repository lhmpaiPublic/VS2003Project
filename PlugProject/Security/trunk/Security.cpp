// Security.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Security.h"
#include "staticmyfile.h"
#include "SecurityDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSecurityApp

BEGIN_MESSAGE_MAP(CSecurityApp, CWinApp)
	//{{AFX_MSG_MAP(CSecurityApp)
	//}}AFX_MSG_MAP
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSecurityApp construction

CSecurityApp::CSecurityApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CSecurityApp object

CSecurityApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CSecurityApp initialization

BOOL CSecurityApp::InitInstance()
{
	WNDCLASS wc;
	::GetClassInfo(AfxGetInstanceHandle(),_T("#32770"),&wc);
	wc.lpszClassName=_T("SecurityClass");
	AfxRegisterClass(&wc);
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	CStaticMyFile::logfile("Security ½ÃÀÛ");
	CSecurityDlg::cooper="0001";//CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\Poko\\Setting","Cooper");
	CSecurityDlg::hUse  = ::LoadLibrary(CSecurityDlg::cooper +"ImageDll.dll" );
	if(CSecurityDlg::hUse==NULL)
	{
		return FALSE;
	}
	CSecurityDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	CStaticMyFile::logfile("Security ³¡");
	if(CSecurityDlg::hUse)
		FreeLibrary(CSecurityDlg::hUse);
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

BOOL CSecurityApp::ProcessMessageFilter(int code, LPMSG lpMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(m_hAccel)
	{
		if(TranslateAccelerator(m_pMainWnd->m_hWnd, m_hAccel, lpMsg))
			return(TRUE);
	}
	
	return CWinApp::ProcessMessageFilter(code, lpMsg);
}

void CSecurityApp::WinHelp(DWORD dwData, UINT nCmd) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	//CWinApp::WinHelp(dwData, nCmd);
}
