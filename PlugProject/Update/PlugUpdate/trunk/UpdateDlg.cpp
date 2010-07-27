// UpdateDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Update.h"
#include "UpdateDlg.h"
#include <windows.h>
#include <shlwapi.h>
#include "staticmyfile.h"
#pragma comment(lib, "shlwapi.lib")


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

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
// CUpdateDlg dialog

CUpdateDlg::CUpdateDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUpdateDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUpdateDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
}

void CUpdateDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUpdateDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CUpdateDlg, CDialog)
	//{{AFX_MSG_MAP(CUpdateDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUpdateDlg message handlers

BOOL CUpdateDlg::OnInitDialog()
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
	CString st;
	GetWindowText(st);
	ShowWindow(SW_HIDE);
	AfxGetApp()->HideApplication();

	CString cooper;
	cooper = CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\Poko\\Setting","Cooper");
	CStaticMyFile::logfile("제휴사코드:%s",cooper);
	CStaticMyFile::ProcessKill("Poko.exe");
	CStaticMyFile::ProcessKill(cooper + "PokoUSB.e");

	char RootPath[]="C:\\Program Files\\AnyQuitous\\PokoUSB\\";
	CString StrRoot=RootPath;
	CString StrRootCooper=StrRoot+cooper;

	char Poko[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\Poko.exe";
	char Setup[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\Setup.exe";

	CStaticMyFile::RemveFile(Setup);
	CStaticMyFile::FileRemoveandRename(StrRoot,"Poko.exe", "Poko1.exe");
	CStaticMyFile::FileRemoveandRename(StrRoot,"UDLL.dll", "UDLL1.dll");

	CStaticMyFile::FileRemoveandRename(StrRootCooper,"PokoUSB.e", "PokoUSB1.e");
	//CStaticMyFile::FileRemoveandRename(StrRootCooper,"Security.e", "Security1.e");
	CStaticMyFile::FileRemoveandRename(StrRootCooper,"ImageDll.dll", "ImageDll1.dll");
	CStaticMyFile::RemveFile(StrRootCooper+"Security.e");
	Sleep(2000);

	char ch[256];
	strcpy(ch,StrRootCooper+"PokoUSB.e");
	if(CStaticMyFile::FindFileAndFolder(ch))
	{
		PROCESS_INFORMATION ProcessInfo; 
		STARTUPINFO   sInfo; 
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
		BOOL b=::CreateProcess(ch, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(!b)
		{
			AfxMessageBox("Can't execute MainPlug.exe program."); 
		}
		else 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 1000);
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess );
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread );
			CStaticMyFile::logfile("MainPlug실행:%s",ch);
		}			
	}
	SendMessage(WM_CLOSE,0,0);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CUpdateDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CUpdateDlg::OnPaint() 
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
HCURSOR CUpdateDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

#include <windows.h>
#include <shlobj.h>

BOOL CUpdateDlg::SelfDelete()
{
	ShowWindow(SW_HIDE);
	AfxGetApp()->HideApplication();
	
	//AfxMessageBox("PokoUSB Update가 완료되었습니다.\n\nPokoUSB를 삽입해주세요.", MB_OK);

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

void CUpdateDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	if(!SelfDelete())
	{
		MessageBox("Fail");
	}
	
	CDialog::OnClose();
}
