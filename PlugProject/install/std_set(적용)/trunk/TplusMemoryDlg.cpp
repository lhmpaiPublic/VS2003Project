// TplusMemoryDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TplusMemory.h"
#include "TplusMemoryDlg.h"
#include <shlwapi.h>
#include <dbt.h>
#include "staticmyfile.h"
#pragma comment(lib, "shlwapi.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
//USER 메시지 define 값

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
// CTplusMemoryDlg dialog

CTplusMemoryDlg::CTplusMemoryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTplusMemoryDlg::IDD, pParent),
	m_Installdata(NULL),
	cooper("0000"),
	m_hMutex(NULL),
	driverfindcount(0),
	count(0),
	step(0),
	EVent(NULL),
	loopTime(INFINITE)
{
	//{{AFX_DATA_INIT(CTplusMemoryDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
}

void CTplusMemoryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTplusMemoryDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CTplusMemoryDlg, CDialog)
	//{{AFX_MSG_MAP(CTplusMemoryDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	//USER 메시지 처리
	ON_MESSAGE(WM_TRAYMESSAGE, GetUserMessage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTplusMemoryDlg message handlers
//int _tmain( int argc, CString DeviceName);
BOOL CTplusMemoryDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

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
	m_hMutex = CreateMutex(NULL, FALSE, "SmartMemoryAutoRun"); //do early
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnClose(); return FALSE; 
	}
	// Add "About..." menu item to system menu.
	SetWindowText("Anyqinstall");
	CStaticMyFile::RegisterForDeviceNotifications(m_hWnd);
	CString temp =COOPER;
	CString ProgramRoot="C:\\Program Files\\AnyQuitous\\PokoUSB\\";
	cooper=temp.Mid(1,4);
	if(CStaticMyFile::FindFileAndFolder(ProgramRoot+cooper+"PokoUSB.e"))
	{
		if(CStaticMyFile::ExistProcess("Poko.exe"))
		{
			CStaticMyFile::logfile("%s->이미 프로그램이 설치되어져 있다",cooper);
			OnOK(); return FALSE; 
		}
		else
		{
			if(SecurityRegFunc()&&CStaticMyFile::FindFileAndFolder(ProgramRoot+"Poko.exe"))
			{
				CStaticMyFile::logfile("%s->이미 프로그램이 설치되어져 있다",cooper);
				OnOK(); return FALSE; 
			}
		}
	}
	SetTimer(3,500,NULL);
	SetTimer(1,500,NULL);
	CStaticMyFile::logfile("프로그램 없다 설치");
	if(!SecurityRegFunc())
	{
		m_Installdata = new CInstalldata;
		if(m_Installdata)
		{
			if(m_Installdata->initPCSCControl())
			{
				
			}
			delete m_Installdata; m_Installdata=NULL;
		}
	}
	else
	{
		OnClose(); return FALSE; 	
	}
	SetTimer(4,10000,NULL);
	SetDevinstall();
	////////////////////////////////////// Dialog Hide /////////////////////////////////
	SetWindowPos(NULL,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN),0,0,SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CTplusMemoryDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CTplusMemoryDlg::OnPaint() 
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
HCURSOR CTplusMemoryDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}


/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////  장치관리자 이름 불러오기 /////////////////////////////

#include <setupapi.h>
#include <stdio.h>
void CTplusMemoryDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
	case 1:
		{
			KillDriveWindow();
		}break;
	case 3 : //윈도우 창을 하이드 시켜라
		{
			MoveWindow(CRect(0,0,0,0));			AfxGetApp()->HideApplication();			ShowWindow(SW_HIDE);			KillTimer(3);
		}break;
		//정한 시간안에 장치를 못찾았을때는 프로그램을 죽어라
	case 4:
		{
			SendMessage(WM_CLOSE); 
		}break;
	}
	CDialog::OnTimer(nIDEvent);
}

void CTplusMemoryDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default

	StopDevinstall();
	Sleep(1);
	CStaticMyFile::logfile("종료이벤트 발생해서 들어왔다");
	if(m_Installdata) 
		delete m_Installdata;
	m_Installdata=NULL;
	KillTimer(1);
	KillTimer(3);
	KillTimer(4);
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);
		CloseHandle(m_hMutex); 
		m_hMutex=NULL;
	}
	CDialog::OnClose();
}

void CTplusMemoryDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	// TODO: Add your message handler code here
	KillTimer(1);
	KillTimer(3);
	KillTimer(4);
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);
		CloseHandle(m_hMutex); 
		m_hMutex=NULL;
	}
}
//USER 메시지 처리 함수 정의 부분
HRESULT CTplusMemoryDlg::GetUserMessage(WPARAM wParam, LPARAM lParam)
{
	switch(wParam)
	{
	case 1:	
		{
		
		}break;
	case 9:	
		{
		}break;
	}	
	return S_OK;
}
//--------------------------------------------------------------
//|
//|제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
bool CTplusMemoryDlg::SecurityRegFunc()
{
	CString setting;
	CString subk="Software\\AnyQuitous\\";
	setting=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,subk+cooper+"PokoUSB\\Setting","Security");
	if(setting == "TRUE")
		return TRUE;
	else if(setting == "FALSE")
		return FALSE;
	return FALSE;
}
void CTplusMemoryDlg::KillDriveWindow(void)
{
	CWnd* d=NULL;
	char WinName[64];
	for(int i =0; i< 12; i++)
	{
		sprintf(WinName,"SmartMemory (%c:)", 'E'+i);
		d=NULL;
		d = FindWindow(NULL, WinName);
		if(d)
		{
			d->SendNotifyMessage( WM_SYSCOMMAND, SC_CLOSE, 0);
		}
	}
	if(osi.dwMajorVersion == 6)
	{
		d=NULL;
		d=CWnd::FindWindow(NULL, "자동 실행");
		if(d) d->SendMessage(WM_CLOSE);
	}
}
//--------------------------------------------------------------
//|
//|디바이 installing  Thread 함수
//|
//---------------------------------------------------------------
DWORD WINAPI CTplusMemoryDlg::DevinstallThreadProc(LPVOID param)
{
	CStaticMyFile::logfile("install 스마트카드--쓰래드-------------시작");
	CTplusMemoryDlg* d=(CTplusMemoryDlg*)param;
	bool loop=1;
	while(loop)
	{
		DWORD result=WaitForSingleObject(d->EVent,d->loopTime);
		switch(result)
		{
		case WAIT_OBJECT_0:	loop=0;CStaticMyFile::logfile("--install 스마트카드--쓰래드종료이벤트받았다----------");	break;
		case WAIT_TIMEOUT: if(!d->Devinstall()) SetEvent(d->EVent);
		}
	}
	CloseHandle(d->EVent); d->EVent=NULL;
	CStaticMyFile::logfile("install 스마트카드--쓰래드------------종료");
	return 0;
}
BOOL CTplusMemoryDlg::SetDevinstall()
{
	if(EVent==NULL)
	{
		DWORD ThreadId=NULL;	HANDLE hThread=NULL;
		EVent=CreateEvent(NULL, FALSE, FALSE, NULL);
		hThread = CreateThread(NULL, 0,DevinstallThreadProc, (PVOID)this, 0, &ThreadId);
		CloseHandle(hThread);
		loopTime=200;
		return TRUE;
	}
	return FALSE;
}
BOOL CTplusMemoryDlg::Devinstall()
{
	switch(step)
	{
	case 0:
		{
			driverfindcount++;
			if(CStaticMyFile::ExistProcess("Poko.exe"))
			{
				if(CStaticMyFile::_tmain(DEVICE_NAME,0)||CStaticMyFile::_tmain( VISTA_DEVICE_NAME,0))
				{
					driverfindcount=0; step=1;
				}
				else if(CStaticMyFile::_tmain(AFTER_DEVICE_NAME))
				{
					SendMessage(WM_CLOSE); return FALSE;
				}
				else if(CStaticMyFile::_tmain(""))
				{
					driverfindcount=0; step=1;
				}
				else
				{
					static int a=0; a++;
					if(a>5)
					{
						MessageBox("스마트카드장치를 인식하지 못했습니다 다시 장작해주세요"); SendMessage(WM_CLOSE); return FALSE;
					}
				}
			}
			else
			{
				PokoExecution();
			}
			if(driverfindcount>20)
			{
				AfxMessageBox("Poko.exe를 실행에 실패했습니다, 제품을 빼었다가 잠시후 다시 껴주세요");
				SendMessage(WM_CLOSE); return FALSE;
			}
		}
		break;
	case 1:
		{
			CStaticMyFile::logfile("install.exe실행 해라");
			if(DriverExecution())
			{
				SendMessage(WM_CLOSE); return FALSE;
			}
			if(driverfindcount>20)
			{
				AfxMessageBox("드라이버설치파일 실행에 실패했습니다");
				SendMessage(WM_CLOSE); return FALSE;
			}
		}
		break;
	default:
		{
			step=0;	
		}
	}	
	return TRUE;
}
BOOL CTplusMemoryDlg::StopDevinstall()
{
	if(EVent)
	{
		CStaticMyFile::logfile("---install 스마트카드--쓰래드종료이벤트발생------------------");
		SetEvent(EVent); 
	}
	return 0;
}
BOOL CTplusMemoryDlg::DriverExecution()
{
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,"install.exe");
	CStaticMyFile::logfile("%s를 살려라!!",Path);
	if(CStaticMyFile::FindFileAndFolder(Path))
	{
		PROCESS_INFORMATION ProcessInfo;
		BOOL b=::CreateProcess(Path, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(!b)
		{
			char p[256];	sprintf(p,"%s",Path);	AfxMessageBox(p); 
		}
		else 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 2000);
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess );
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread );
		}	
	}
	else
	{
		CStaticMyFile::logfile("%s가 없다!!",Path);	 return FALSE;
	}
	if(CStaticMyFile::ExistProcess("install.exe"))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CTplusMemoryDlg::PokoExecution()
{
	CStaticMyFile::logfile("%s를 살려라!!",POKO);	
	if(CStaticMyFile::FindFileAndFolder(POKO))
	{
		PROCESS_INFORMATION ProcessInfo;
		BOOL b=::CreateProcess(POKO, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(!b)
		{
			char p[256];	sprintf(p,"%s",POKO);	AfxMessageBox(p);  	return FALSE;
		}
		else 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 2000);
			CWnd* pWnd=CStaticMyFile::WindowFromProcessID(ProcessInfo.dwProcessId,"PokoClass");
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess );
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread );
			if(pWnd)
			{
				return TRUE;
			}
		}	
	}
	else
	{
		CStaticMyFile::logfile("%s가 없다!!",POKO);
		AfxMessageBox("Poko.exe파일이 없다");
		return FALSE;
	}
	return FALSE;
}
