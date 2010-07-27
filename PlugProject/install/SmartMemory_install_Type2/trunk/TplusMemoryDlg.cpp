// TplusMemoryDlg.cpp : implementation file
//

#include "stdafx.h"
#include <setupapi.h>
#include <stdio.h>
#include "TplusMemory.h"
#include "TplusMemoryDlg.h"
#include ".\tplusmemorydlg.h"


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

CString ProgramRoot="C:\\Program Files\\AnyQuitous\\PokoUSB\\";

CTplusMemoryDlg::CTplusMemoryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTplusMemoryDlg::IDD, pParent),
	cooper("0000"),
	m_hMutex(NULL),
	driverfindcount(0),
	count(0),
	step(1),
	bDriver(FALSE),
	bPlug(FALSE),
	bMoveRect(TRUE)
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
	DDX_Control(pDX, IDC_DRIVER_INSTALL, buttondriver);
	DDX_Control(pDX, IDC_PLUG_INSTALL, buttonplug);
	DDX_Control(pDX, IDC_CHECK_NOPLUG, m_CheckNoPlug);
	DDX_Control(pDX, IDOK, End_OK);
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
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_DRIVER_INSTALL, OnBnClickedDriverInstall)
	ON_BN_CLICKED(IDC_PLUG_INSTALL, OnBnClickedPlugInstall)
	ON_WM_DEVICECHANGE() 
	ON_BN_CLICKED(IDC_CHECK_NOPLUG, OnBnClickedCheckNoplug)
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
	CString temp = COOPER;
	cooper=temp.Mid(1,4);

	if(SecurityRegFunc(cooper)&&CStaticMyFile::ExistProcess(cooper+"PokoUSB.e"))
	{
		CStaticMyFile::logfile("보안설정상태%s",cooper);
		OnClose(); return FALSE; 
	}

	Temp.Create_Thread(keep_an_eye_threadfunc,this);
	Temp2.Create_Thread(Multiple_threadfunc,this,TRUE,INFINITE,0);
	SetEvent(Temp2.MultipleEvent[1]);
	SetEvent(Temp2.MultipleEvent[5]);
	SetTimer(1,500,NULL);

	CStaticMyFile::Load(IDR_MAGE_1,"IMAGE",image);

	RECT Temppos;
	GetWindowRect(&Temppos);
	ClientToScreen(&Temppos);
	int x=Temppos.right-Temppos.left;
	int y=Temppos.bottom-Temppos.top;
	int SysX = GetSystemMetrics(SM_CXSCREEN)/2;
	int SysY = GetSystemMetrics(SM_CYSCREEN)/2;
	pos.left=SysX-(x/2);
	pos.right=pos.left+x;
	pos.top=SysY-(y/2);
	pos.bottom=pos.top+y;
	SetWindowPos(NULL,SysX-(x/2),SysY-(y/2),x,y,SWP_NOZORDER|SWP_NOREPOSITION);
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
		CPaintDC dc(this); 
		if(!image.IsNull())
			image.TransparentBlt(dc.m_hDC, 0,0,pos.right-pos.left, pos.bottom-pos.top,0,0,image.GetWidth(), image.GetHeight(),RGB(100, 100, 100));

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
			KillTimer(3);
		}break;
	}
	CDialog::OnTimer(nIDEvent);
}

void CTplusMemoryDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default

	CStaticMyFile::logfile("종료이벤트 발생해서 들어왔다");
	KillTimer(1);
	KillTimer(3);
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);
		CloseHandle(m_hMutex); 
		m_hMutex=NULL;
	}
	Temp.CloseThread();
	Temp2.CloseThread();
	CDialog::OnClose();
}

void CTplusMemoryDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	// TODO: Add your message handler code here
	KillTimer(1);
	KillTimer(3);
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);
		CloseHandle(m_hMutex); 
		m_hMutex=NULL;
	}
}
//--------------------------------------------------------------
//|
//|제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
bool CTplusMemoryDlg::SecurityRegFunc(CString cooper)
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

BOOL CTplusMemoryDlg::DriverExecution()
{
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,AQ_DRIVER_EXE);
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
			if(WaitForInputIdle(ProcessInfo.hProcess, 2000)==0)
			{
				CStaticMyFile::ExitExe(ProcessInfo.hProcess);
				if(ProcessInfo.hProcess)
				{
					CloseHandle( ProcessInfo.hProcess ); ProcessInfo.hProcess = NULL;
				}
				if(ProcessInfo.hThread)
				{
					CloseHandle( ProcessInfo.hThread ); ProcessInfo.hThread=NULL;
				}
			}
		}	
	}
	else
	{
		CStaticMyFile::logfile("%s가 없다!!",Path);	 return FALSE;
	}
	SetEvent(Temp2.MultipleEvent[1]);
	return FALSE;
}
BOOL CTplusMemoryDlg::PlugExecution()
{
	BOOL b=FALSE;
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,AQ_PLUG_EXE);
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
			if(WaitForInputIdle(ProcessInfo.hProcess, 2000)==0)
			{
				CStaticMyFile::ExitExe(ProcessInfo.hProcess);
				if(ProcessInfo.hProcess)
				{
					CloseHandle( ProcessInfo.hProcess ); ProcessInfo.hProcess = NULL;
				}
				if(ProcessInfo.hThread)
				{
					CloseHandle( ProcessInfo.hThread ); ProcessInfo.hThread=NULL;
				}
				if(CStaticMyFile::FindFileAndFolder(ProgramRoot+cooper+"PokoUSB.e"))
				{
					if(WriteVersion()==TRUE)
						b=TRUE;
				}
				else
				{
					AfxMessageBox("플러그 설치가 취소되었습니다");
				}
			}
		}	
	}
	else
	{
		CStaticMyFile::logfile("%s가 없다!!",Path);
	}
	SetEvent(Temp2.MultipleEvent[1]);
	return b;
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
DWORD WINAPI CTplusMemoryDlg::keep_an_eye_threadfunc(PVOID param)
{
	CTplusMemoryDlg* pMain=(CTplusMemoryDlg*)param;
	CThreadClass *thread=&pMain->Temp;
	while(1)
	{
		DWORD result=WaitForSingleObject(thread->MultipleEvent[0],thread->dwWaitTime);
		if(result==WAIT_OBJECT_0)	break;
		else if(result==WAIT_TIMEOUT) 		pMain->keep_an_eye_func();
	}
	SetEvent(thread->hEndEvent);
	return 0;
}
DWORD WINAPI CTplusMemoryDlg::Multiple_threadfunc(PVOID param)
{
	CTplusMemoryDlg* pMain=(CTplusMemoryDlg*)param;
	CThreadClass *thread=&pMain->Temp2;
	BOOL bloop=FALSE;
	while(1)
	{
		DWORD result=WaitForMultipleObjects(MULTIEVENTSIZE, thread->MultipleEvent, FALSE, INFINITE);
		if(pMain->multiple_func(result))
			break;
	}
	SetEvent(thread->hEndEvent);	
	return 0;
}
BOOL CTplusMemoryDlg::multiple_func(DWORD result)
{
	switch(result)
	{
	case MULTI_WAIT0:		return TRUE;
	case MULTI_WAIT1: 
		Plug_Driver_installation();
		break;
	case MULTI_WAIT2:	DriverExecution();
		break;
	case MULTI_WAIT3:	PlugExecution();	
		break;
	case MULTI_WAIT4:
		Temp.Resume();//스래드 활성화
		break;
	case MULTI_WAIT5:	
		break;
	case MULTI_WAIT6:	PostMessage(WM_CLOSE);
		break;
	}
	return FALSE;
}
void CTplusMemoryDlg::keep_an_eye_func(void)
{
	CStaticMyFile::logfile("Poko.exe 살린다");
	if(PokoExecution()||(Temp.resumecount++>5)) 	SetEvent(Temp2.MultipleEvent[6]);
}
void CTplusMemoryDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if(MessageBox("정말로 종료 하시겠습니까?","확인",MB_OKCANCEL)==IDOK)
	{
		OnClose();
		CDialog::OnOK();
	}
}
void CTplusMemoryDlg::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	OnClose();
	CDialog::OnCancel();
}
void CTplusMemoryDlg::OnBnClickedDriverInstall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	MoveRect(0);
	buttondriver.EnableWindow(FALSE);
	SetEvent(Temp2.MultipleEvent[2]);
}

void CTplusMemoryDlg::OnBnClickedPlugInstall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(!bDriver)
	{
		MessageBox("먼저 드라이버를 설치해주세요","확인");
	}
	else
	{
		MoveRect(0);		ReadVersion();
		buttonplug.EnableWindow(FALSE);
		CStaticMyFile::ProcessKill("Poko.exe");
		SetEvent(Temp2.MultipleEvent[3]);
	}
}
BOOL CTplusMemoryDlg::Plug_Driver_installation()
{
	BOOL b=FALSE;
	MoveRect(0);
	if(CStaticMyFile::FindFileAndFolder(ProgramRoot+cooper+"PokoUSB.e"))
	{
		buttonplug.EnableWindow(FALSE); bPlug=TRUE;
	}
	else
	{
		buttonplug.EnableWindow(TRUE); bPlug=FALSE;
	}

	if(FindAQDriver())
	{
		buttondriver.EnableWindow(FALSE); bDriver=TRUE;
	}
	else
	{
		buttondriver.EnableWindow(TRUE); bDriver=FALSE;
	}
	if(bPlug&&bDriver)
	{
		if(CStaticMyFile::ExistProcess("Poko.exe"))
		{
			SetEvent(Temp2.MultipleEvent[6]); return b;
		}
		SetEvent(Temp2.MultipleEvent[4]);
		b=2; return b;
	}
	MoveRect();
	return b;
}
BOOL CTplusMemoryDlg::FindAQDriver()
{
	if(RegSetting=="TRUE")
		return 1;
	if(CStaticMyFile::_tmain(DEVICE_NAME,0)||CStaticMyFile::_tmain( VISTA_DEVICE_NAME,0))
	{
		return FALSE;
	}
	else if(CStaticMyFile::_tmain(AFTER_DEVICE_NAME))
	{
		return 1;
	}
	else if(CStaticMyFile::_tmain(""))
	{
		return FALSE;
	}
	else
	{
		MessageBox("스마트카드장치를 인식하지 못했습니다");
		SetEvent(Temp2.MultipleEvent[6]);
	}
	return 3;
}
BOOL CTplusMemoryDlg::Driver_installation()
{
	if(CStaticMyFile::ExistProcess(AQ_DRIVER_EXE))
	{
		return TRUE;
	}
	return FALSE;
}
BOOL CTplusMemoryDlg::Plug_installation()
{
	if(CStaticMyFile::ExistProcess(AQ_PLUG_EXE))
	{
		return TRUE;
	}
	return FALSE;
}
void CTplusMemoryDlg::MoveRect(BOOL b)
{
	if(b==bMoveRect) return;
	if(b) MoveWindow(&pos);
	else MoveWindow(0,0,0,0);
	bMoveRect=b;
}

//--------------------------------------------------------------
//|
//|inf 버전정보를 읽는다 inf가 없으면 만들고 
//|
//---------------------------------------------------------------
bool CTplusMemoryDlg::ReadVersion()
{
	CString str1;
	int cardcooper = 0;
	char fname[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf";
	HANDLE hFile; 
	hFile = CreateFile(fname,		   // open .geb 					
		GENERIC_READ,              // open for reading 
		FILE_SHARE_READ,           // share for reading 
		NULL,                      // no security 
		OPEN_ALWAYS,             // existing file only 
		FILE_ATTRIBUTE_NORMAL,     // normal file 
		NULL);                     // no attr. template 

	if (hFile == INVALID_HANDLE_VALUE) 
	{ 
		AfxMessageBox("inf파일을 찾거나 만들지 못했다 재부팅해주세요");
		return false;
	} 

	// Read to Cooper code
	DWORD dwSize=GetFileSize(hFile,NULL);
	CloseHandle(hFile);

	// read file
	FILE *stream;
	if((stream=fopen(fname,"rb")) == NULL) 
	{
		AfxMessageBox("파일이 없습니다 재부팅해주세요");
		return false;
	}

	char  strbuffer[32];
	char  alliance[6];
	char  version[8];
	while(!feof(stream))
	{
		fscanf(stream, "%s", strbuffer);
		if(strcmp(strbuffer,"")==0) continue;
		ZeroMemory(alliance,sizeof(alliance));
		ZeroMemory(version,sizeof(version));
		memcpy(alliance,strbuffer,5);
		memcpy(version,strbuffer+6,6);
		verinf[alliance]=version;
	}
	fclose(stream);	
	CString dat;
	for(mapit t=verinf.begin(); t!=verinf.end();t++)
	{
		dat=t->first; dat+='_'; dat+=t->second;
		CStaticMyFile::logfile("%s",dat);
	}
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// version 기록한다
//
//////////////////////////////////////////////////////////////////////////
bool CTplusMemoryDlg::WriteVersion()
{
	char  alliance[6]={0};
	char  version[8]={0};
	memcpy(alliance,COOPER,5);
	memcpy(version,COOPER+6,6);
	verinf[alliance]=version;

	std::deque<CString> scanstring;
	CString dat;
	for(mapit t=verinf.begin(); t!=verinf.end();t++)
	{
		dat=t->first; dat+='_'; dat+=t->second;
		scanstring.push_back(dat);
	}
	FILE *stream;
	char fname[] = "C:\\Program Files\\AnyQuitous\\PokoUSB\\version.inf";
	stream = fopen(fname, "w");
	if(stream)
	{
		for(int i=0; i< (int)scanstring.size()-1; i++)
		{
			fprintf(stream,"%s\n",(LPSTR)(LPCTSTR)scanstring[i]);
		}
		fprintf(stream,"%s",(LPSTR)(LPCTSTR)scanstring[i]);
	}
	fclose(stream);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Smart 카드 메시지를 받을 수 있게 하는 부분이다
//|
//---------------------------------------------------------------
BOOL CTplusMemoryDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{

		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			if(FindAQDriver()==3)
				SetEvent(Temp2.MultipleEvent[6]);
		}break; 
	}
	return TRUE;
}

void CTplusMemoryDlg::OnBnClickedCheckNoplug()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	switch (m_CheckNoPlug.GetCheck())  // 버튼의 상태를 체크
	{
	case 0 :   // unchecked
		if(AfxMessageBox("체크해제", MB_OKCANCEL)==IDOK)
		{
			AfxGetApp()->WriteProfileString("Setting","PlugInstall","FALSE");
		}
		break;
	case 1 :  // checked
		if(AfxMessageBox("플러그서비스를 받지 않겠습니까?", MB_OKCANCEL)==IDOK)
		{
			AfxGetApp()->WriteProfileString("Setting","PlugInstall","TRUE");
		}
		break;
	default :  // indeterminated
	//	AfxMessageBox("Indeterminated");
		break;
	}
}
