// TrayDlg.cpp : implementation file
//
#include "stdafx.h"
#include "Tray.h"
#include "SmartCardFindDlg.h"
#include "TrayDlg.h"
#include "staticmyfile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <WinSCard.h>

// 2007.01.24
#include <dbt.h>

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
// CTrayDlg dialog
//--------------------------------------------------------------
//|
//|생성자함수, 멤버변수 초기화를 한다
//|
//---------------------------------------------------------------
CTrayDlg::CTrayDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTrayDlg::IDD, pParent),
	MemoryBoostFlag(FALSE),
	retrycount(0),
	case3cnt(0),
	ghEvent(NULL),
	EVent(NULL),
	pGress(this),
	hTrayThread(NULL),
	hSetupThread(NULL),
	SetupEVent(NULL),
	Value(0),
	BeforeValue(4)
{
	//{{AFX_DATA_INIT(CTrayDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
}

void CTrayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTrayDlg)
	DDX_Control(pDX, IDC_PROGRESS, m_cProgress1);
	//}}AFX_DATA_MAP
}
//--------------------------------------------------------------
//|
//|User Message flage
//|
//---------------------------------------------------------------


BEGIN_MESSAGE_MAP(CTrayDlg, CDialog)
	//{{AFX_MSG_MAP(CTrayDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_CLOSE()
	//}}AFX_MSG_MAP
	// 2007.01.24
	ON_WM_DEVICECHANGE() 
	ON_MESSAGE(UM_USER_MSG, GetUserMessage)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------------
//|
//|전역
//|
//---------------------------------------------------------------
CString ProgramRoot="C:\\Program Files\\AnyQuitous\\PokoUSB\\";
//--------------------------------------------------------------
//|
//|초기화, 데이타 로드 등등 초기화 함수
//|
//---------------------------------------------------------------
BOOL CTrayDlg::OnInitDialog()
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
	//////////////////////////////////////////////////////////////////////////
	//
	// Execute tray by automatic after booting
	//
	//////////////////////////////////////////////////////////////////////////
	CreateRun();
	m_hMutex = CreateMutex(NULL, FALSE, "PokoTray"); //do early
	
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnCancel();
		return FALSE; 
	}
	pGress.Create(CSmartCardFindDlg::IDD,this);
	//////////////////////////////////////////////////////////////////////////
	//
	// Hide dialog
	//
	//////////////////////////////////////////////////////////////////////////
	SetWindowText("PokoPlug");
	ShowWindow(SW_HIDE);
	//TRAY에서 먼저 버전 정보를 읽어들여서 메모리에 로드하고 있는다
	//신버전의 버전정보는 접속한 제휴사에 한에서 가지고 있다
	//구버전은 60개의 정보를 가지고 있다
	//인스톨 실드에는 이제 inf파일을 가지고 있지 않다
	if(!ReadVersion())
		return FALSE;
	fo.reset();
	SetWindowPos(NULL,fo.nDesktopWidth,fo.nDesktopHeight,fo.nDesktopWidth,fo.nDesktopWidth,SWP_NOZORDER|SWP_NOREPOSITION);
	//AfxGetApp()->HideApplication();
	SetTimer(0,500,NULL);

	//OnDeviceChange 함수로 스마트 카드 connect, disconnect 감할 수 있도록 등록하는 함수이다
	RegisterForDeviceNotifications();
	ReadCooperCode();
	ghEvent = CreateEvent( NULL, TRUE, FALSE, NULL );
	if(SecurityRegFunc() == TRUE)
	{
		CString CallMain=ProgramRoot+fo.cooper+"PokoUSB.e";
		CStaticMyFile::logfile("보안설정:%s호출",CallMain);
		if(CStaticMyFile::FindFileAndFolder(CallMain))
		{
			PROCESS_INFORMATION ProcessInfo; 
			BOOL b=::CreateProcess(CallMain, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
			if(!b)
			{
				AfxMessageBox("Can't execute Setup.exe program."); 
			}
			else 
			{
				WaitForInputIdle(ProcessInfo.hProcess, 1000);
				CWnd* pWnd=CStaticMyFile::WindowFromProcessID(ProcessInfo.dwProcessId,"MainClass");
				if(ProcessInfo.hProcess)
					CloseHandle( ProcessInfo.hProcess );
				if(ProcessInfo.hThread)
					CloseHandle( ProcessInfo.hThread );
				if(pWnd)
				{
					SendMessage(WM_CLOSE); return TRUE;
					CStaticMyFile::logfile("Security호출 성공");
				}
			}			
		}
	}
	SetDevWatch();
	SetSetupWatch();
	return TRUE;  
}
//--------------------------------------------------------------
//|
//|프레임영역 메시지 처리 함수
//|
//---------------------------------------------------------------
void CTrayDlg::OnSysCommand(UINT nID, LPARAM lParam)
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
//--------------------------------------------------------------
//|
//|그려주는 함수
//|
//---------------------------------------------------------------
void CTrayDlg::OnPaint() 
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
HCURSOR CTrayDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}
//--------------------------------------------------------------
//|
//|trayicon 등록 함수
//|
//---------------------------------------------------------------
void CTrayDlg::CreateTray()
{
	NOTIFYICONDATA data;

	data.cbSize = sizeof(NOTIFYICONDATA);
	data.hWnd = m_hWnd;
	data.uID = IDR_MAINFRAME;
	data.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
	//data.uCallbackMessage = ID_TRAYICON_NOTIFY;
	data.hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	strcpy(data.szTip,"Tray");
	Shell_NotifyIcon(NIM_ADD, &data);
}
//--------------------------------------------------------------
//|
//|Poko.exe Run등록하는 함수 (프로그램 시작시 자동 시작)
//|
//---------------------------------------------------------------
void CTrayDlg::CreateRun()
{
	char pBuffer[128] = "c:\\Program Files\\AnyQuitous\\PokoUSB\\Poko.exe";
	CStaticMyFile::CreateRegRun("PokoUSB", pBuffer);
	CStaticMyFile::logfile("Run등록:%s",pBuffer);
}
//--------------------------------------------------------------
//|
//|타이머 쓰레드 함수
//|
//---------------------------------------------------------------
void CTrayDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
//	int iCheck;
	switch(nIDEvent) {
	case 0:
		{
			MoveWindow(CRect(0,0,0,0));			ShowWindow(SW_HIDE);			KillTimer(0);
		}
		break;
	case 3:
		{
			if(case3cnt < 20)
			{
				rebootWinKill(); case3cnt++;
			}
			else
			{
				case3cnt = 0;			KillTimer(3);
			}
				
		}break;
	default:
		break;

	}	
	CDialog::OnTimer(nIDEvent);
}
//--------------------------------------------------------------
//|
//|프로세서 죽이는 함수
//|
//---------------------------------------------------------------
void CTrayDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	pGress.DestroyWindow();
	ReleaseMutex(m_hMutex);
	CloseHandle(m_hMutex);
}
//--------------------------------------------------------------
//|
//|Update 정보를 확인하기 위해서 서버와 연결, 버전등등을 확인하고 업데이트가 있으면 업데이트 하는 함수
//|
//---------------------------------------------------------------
bool CTrayDlg::UpdateTplug()
{
	//////////////////////////////////////////////////////////////////////////
	//
	// Socket establishment
	//
	//////////////////////////////////////////////////////////////////////////
	// Initialize Winsock.
	CStaticMyFile::logfile("Plug Server접속");
	Date=new _Threadsend;
	WSADATA wsaData;
	int iResult = WSAStartup( MAKEWORD(2,2), &wsaData );
	if ( iResult != NO_ERROR ){
		return FALSE;
	}
	memset(Date,0,sizeof(_Threadsend));
	Date->socket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );
	if ( Date->socket == INVALID_SOCKET ) {
		WSACleanup();
		return FALSE;
	}
	if(Getversion()==FALSE)
	{
		closesocket(Date->socket);		WSACleanup();		return FALSE;
	}
	DWORD ThreadId=NULL;	HANDLE hThread=NULL;
	for(int e=0; e<2;e++)
		Date->Event[e] = CreateEvent(NULL, FALSE, FALSE, NULL);

	hThread = CreateThread(NULL, 0,CTrayDlg::ThreadProc, (PVOID)Date, 0, &ThreadId);
	Sleep(1);
	DWORD result=WaitForMultipleObjects(2, Date->Event, FALSE, 7000);
	for(int e=0; e<2;e++)
	{
		if(Date->Event[e])
		{
			CloseHandle(Date->Event[e]); Date->Event[e]=NULL;
		}
	}
	switch(result)
	{
	case WAIT_OBJECT_0:		break;
	case WAIT_OBJECT_0+1:
	case WAIT_TIMEOUT:
	 	closesocket(Date->socket);		WSACleanup();	delete Date;	return FALSE;
	}
	__int64 iTotalSize;
	__int64 iRecvSize = 0;
	int iTempSize = 0;

	iTotalSize = atoi(Date->szTotalSize);
	iResult = send(Date->socket, "H", 1, 0 );
	KillTimer(0);
	SetWindowText("Plug 업데이트중....");
	CStaticMyFile::logfile("Plug Download");
	int xx=fo.nDesktopWidth/2 - 215;
	int yy=fo.nDesktopHeight/2 - 22;
	int cx=430;
	int cy=70;
	SetWindowPos(NULL,xx,yy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	ShowWindow(SW_SHOW);
	
	CWnd*    poProgress = NULL;
	CBitmap* poBitmap   = NULL;
	CWnd*    poMessage  = NULL;
	//int      nTempo;
	char recvbuf[1024];
	UpdateData(true);

	poProgress = &m_cProgress1;
	poBitmap = new CBitmap();
	poBitmap->LoadBitmap(IDB_BMP_AQUA);
	poMessage = NULL;

#ifdef dCSP_DIALOG_PROGRESS
  { // Pointer living CSkinProgress demonstration]

    if(poMessage != NULL)
    { // WITH TEXT
		m_poSkinProgress = new CSkinProgress
		(
		poProgress,
		(int)iTotalSize,
		poBitmap,
        FALSE,
		poMessage,
		"",
		0
		);
    }
    else
    { // WITHOUT TEXT
      m_poSkinProgress = new CSkinProgress
      (
        poProgress,
        (int)iTotalSize,
        poBitmap
       ,FALSE
      );
    }
	// end
  }
	while(iRecvSize < iTotalSize){
		memset(recvbuf,0x00,sizeof(recvbuf));
		iResult = recv( Date->socket, recvbuf, sizeof(recvbuf), 0 );	
		if(iResult == SOCKET_ERROR) {
			if(poBitmap != NULL)
			{
				delete poBitmap;
			}else{}
			// end

			delete m_poSkinProgress;
			m_poSkinProgress = NULL;	
			 Date->destFile->Close();
			 delete Date->destFile;
			closesocket(Date->socket);
			WSACleanup();
			SetWindowPos(NULL,fo.nDesktopWidth,fo.nDesktopHeight,fo.nDesktopWidth,fo.nDesktopWidth,SWP_NOZORDER|SWP_NOREPOSITION);
			ShowWindow(SW_HIDE);
			delete Date;
			SetWindowText("PokoPlug");
			return FALSE;
		}else{
			iTempSize = 0;
			iTempSize = iResult;
			if(iResult + iRecvSize == iTotalSize){
				iResult = send( Date->socket, "T", 1, 0 );
			}else{
				iResult = send( Date->socket, "H", 1, 0 );
			}
		}
		iRecvSize += iTempSize;

		// begin 2007.02.10 
		Sleep(5);
		m_poSkinProgress->SetPos((int)iRecvSize);
		m_poSkinProgress->StepIt();
		PeekAndPump();
		Date->destFile->Write(recvbuf, iTempSize); 
	}
#endif // dCSP_DIALOG_PROGRESS

  if(poBitmap != NULL)
  {
    delete poBitmap;
  }else{}
	// end
  
	delete m_poSkinProgress;
	m_poSkinProgress = NULL;	
	Date->destFile->Close();
	delete Date->destFile;
	closesocket(Date->socket);
	WSACleanup();
	SetWindowPos(NULL,fo.nDesktopWidth,fo.nDesktopHeight,fo.nDesktopWidth,fo.nDesktopWidth,SWP_NOZORDER|SWP_NOREPOSITION);
	SetWindowText("PokoPlug");
	CStaticMyFile::logfile("Plug Download 완료");
	//////////////////////////////////////////////////////////////////////////
	//
	// Write version
	//
	//////////////////////////////////////////////////////////////////////////
	if(WriteVersion()==FALSE){
		AfxMessageBox( "Failed to write version.\n" );
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////
	//
	// setup.exe 실행
	//
	//////////////////////////////////////////////////////////////////////////

	HANDLE E = CreateEvent(NULL, FALSE, FALSE, NULL);
	CStaticMyFile::logfile("PlugUpdate끝");
	WaitForSingleObject(E, 500);
	CloseHandle(E);
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,Date->szFileName);
	//CStdioFile::Rename(Date->szFileName, Path);
	CStaticMyFile::logfile("다운로드파일 위치 이름: %s",Path);
	delete Date; Date=NULL;
	return TRUE;
}
//--------------------------------------------------------------
//|
//|스마트카드의 정보를 읽어서 버전정복를 확인 함수
//|
//---------------------------------------------------------------
bool CTrayDlg::Getversion()
{
	CString version, tmp;
	tmp = Date->szOldVersion;
	version = 'S';
	version += fo.cooper;
	memcpy(Date->szVersion,version,5);
	mapit it=verinf.find(version);
	if(it==verinf.end())
	{
		verinf[Date->szVersion]="000001";
	}
	version+='_'+verinf[Date->szVersion];
	memcpy(Date->szOldVersion,version,12);
	return TRUE;	
}
//--------------------------------------------------------------
//|
//|장치가 들어오면 작동되는 함수
//|
//---------------------------------------------------------------
BOOL CTrayDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			CStaticMyFile::logfile("스마트카드 장치가 들어왔다");
			if(CStaticMyFile::_tmain(ANYQ_DEVICE_NAME)||CStaticMyFile::_tmain(EMV_DEVICE_NAME))
			{
				CStaticMyFile::logfile("--OnDeviceChange----애니큐장치감지------------");
				Resume();
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			pGress.Resume();
			if(bFindSmartCard)
				bFindSmartCard=FALSE;
		}
		break; 
	}	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|"시스템 설정 변경" 창을 죽이기 위한 함수
//|
//---------------------------------------------------------------
void CTrayDlg::rebootWinKill(void)
{
	HWND hwnd=NULL;
	hwnd = ::FindWindow(NULL, "시스템 설정 변경");
	if(hwnd)
	{
		CStaticMyFile::ProcessKill("rundll32.exe");
	}
}
//--------------------------------------------------------------
//|
//|Tray에 등록된 제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
bool CTrayDlg::SecurityRegFunc()
{
	CString setting;
	CString subk="Software\\AnyQuitous\\";
	setting=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,subk+fo.cooper+"PokoUSB\\Setting","Security");
	CStaticMyFile::logfile("보안설정상태:%s",setting == "TRUE" ? "보안설정상태":"보안상태 아님");
	if(setting == "TRUE")
		return TRUE;
	else if(setting == "FALSE")
		return FALSE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|프로그램이 종료 될때 들어오는 함수
//|
//---------------------------------------------------------------
void CTrayDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	StopDevWatch();
	CloseSetupThread();
	SwitchToThread();
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);		CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	if(ghEvent)
	{
		CloseHandle(ghEvent); ghEvent=NULL;
	}
	CDialog::OnClose();
}
//--------------------------------------------------------------
//|
//|Pump메시지 처리 함수
//|
//---------------------------------------------------------------
BOOL CTrayDlg::PeekAndPump()
{
	static MSG msg;
	while(::PeekMessage(&msg,NULL,0,0,PM_NOREMOVE))
	{
		if(!AfxGetApp()->PumpMessage())
		{
			::PostQuitMessage(0);
			return FALSE;
		}
	}
	/*LONG idle=0;
	while(AfxGetApp()->OnIdle(idle));*/
	return TRUE;
}
//--------------------------------------------------------------
//|
//|레지스트리 제휴사 코드 쓰는 함수
//|
//---------------------------------------------------------------
void CTrayDlg::RegCooperCode()
{
	AfxGetApp()->WriteProfileString("Setting","Cooper", fo.cooper);
}
//--------------------------------------------------------------
//|
//|레지스트리 제휴사 코드 읽는 함수
//|
//---------------------------------------------------------------
CString CTrayDlg::ReadCooperCode()
{
	fo.cooper = AfxGetApp()->GetProfileString("Setting", "Cooper");
	return fo.cooper;
}
//--------------------------------------------------------------
//|
//|스마트메모리 User Message를 받는 함수
//|
//---------------------------------------------------------------
static int lo=0;
LRESULT CTrayDlg::GetUserMessage(WPARAM wParam, LPARAM lParam)
{
	switch(wParam)
	{
	case TRAY_UDATE:
		{
			DWORD result = WaitForSingleObject(ghEvent,500);
			switch(result)
			{
			case WAIT_TIMEOUT:
				CStaticMyFile::logfile("타임아웃==");
				break;
			}
			ResetEvent(ghEvent);
			CStaticMyFile::logfile("GetUserMessage스마트카드장치제휴사:%s",fo.cooper);
			if(!UpdateTplug())
			{
				Value=4; SetupResume();
				SetTimer(3, 1000, NULL);
			}
			else
			{
				Value=0; SetupResume();
			}
		}
		break;

	case TRAY_UDATE2:
		{
			CStaticMyFile::logfile("스마트메모리로부터 메시지 받았다");
			if(InSendMessage())
			{
				ReplyMessage(S_OK); 
			}
		}
		break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|Server Update Thread 함수
//|
//---------------------------------------------------------------
DWORD WINAPI CTrayDlg::ThreadProc(LPVOID param)
{
	CTrayDlg::_Threadsend* dt=(CTrayDlg::_Threadsend*)param;
	int iResult;
	sockaddr_in clientService;
	clientService.sin_family = AF_INET;
	clientService.sin_addr.s_addr = inet_addr( SERVER_ADD );
	clientService.sin_port = htons( 6001 );
	if ( connect( dt->socket, (SOCKADDR*) &clientService, sizeof(clientService) ) != SOCKET_ERROR)
	{
		CStaticMyFile::logfile("서버 컨넥션 성공");
		if(send( dt->socket, dt->szOldVersion, strlen(dt->szOldVersion), 0 )!=SOCKET_ERROR)
		{
			CStaticMyFile::logfile("버전받기 성공");
			char recvbuf[1024];
			memset(recvbuf,0x00,sizeof(recvbuf));
			iResult=recv( dt->socket, recvbuf, sizeof(recvbuf), 0 );
			if(iResult!=SOCKET_ERROR)
			{
				memcpy(dt->szNewVersion,recvbuf,12);
				if(memcmp(dt->szOldVersion,dt->szNewVersion,12)<0)
				{
					memcpy(dt->szTotalSize,recvbuf+12,10);
					memcpy(dt->szFileName,recvbuf+22,iResult - 22);
					memcpy(dt->szTempName,recvbuf+22,iResult - 22);
					CStaticMyFile::logfile("TempName:%s",dt->szTempName);
					char Path[128];
					GetModuleFileName(0,Path,sizeof(Path));
					char * ActiveName =strrchr(Path,'\\');
					ActiveName++;
					strcpy(ActiveName,dt->szTempName);
					CStaticMyFile::logfile("다운로드파일이름%s",Path);
					dt->destFile=new CFile(Path, CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite | CFile::typeBinary);
					SetEvent(dt->Event[0]);	
				}
				CStaticMyFile::logfile("Plug Server 접속성공");
			}			
		}
	}
	else
	{
		CStaticMyFile::logfile("Plug Server 접속실패");
	}
	SetEvent(dt->Event[1]);
	return 0;
}
//--------------------------------------------------------------
//|
//|inf 버전정보를 읽는다 inf가 없으면 만들고 
//|
//---------------------------------------------------------------
bool CTrayDlg::ReadVersion()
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
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
// version 기록한다
//
//////////////////////////////////////////////////////////////////////////
bool CTrayDlg::WriteVersion()
{
	char  alliance[6]={0};
	char  version[8]={0};
	memcpy(alliance,Date->szNewVersion,5);
	memcpy(version,Date->szNewVersion+6,6);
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
//|스마트카드 이벤트 발생 등록
//|
//---------------------------------------------------------------
void CTrayDlg::RegisterForDeviceNotifications()
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(GetSafeHwnd(), &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
}
//--------------------------------------------------------------
//|
//|스마트카드의 데이타를 가지고 온다(제휴사코드, 카드타입)
//|
//---------------------------------------------------------------
BOOL CTrayDlg::foInfoset()
{
	CString SCardInfo;
	CString cooper;
	if(m_SCControl.Command("00A4040007D4106511935450") == "9000")
	{
		cooper = m_SCControl.Command("00CA001108");	fo.cooper = cooper.Mid(2,4);	RegCooperCode();
		int Memory=atoi(fo.cooper);
		if(Memory>0)
		{
			if((Memory>=1000&&Memory<2000)||(Memory>=3000&&Memory<4000))
			{
				fo.bMemory=TRUE;
			}
			else if(Memory>=5000)
			{
				bFindSmartCard=TRUE;
			}
			CStaticMyFile::logfile("제휴사코드:%s",fo.cooper);
			SCardInfo = m_SCControl.Command("00B0810011");
			if(SCardInfo.Right(4) == "9000")
			{
				fo.SmartType = SCardInfo.Mid(18,4);
				CStaticMyFile::logfile("CardType:%s",fo.SmartType=="0003"? "SmartMemory":(fo.SmartType=="0004"?"PokoUSB+":"PokoUSB"));
			}
		}		
		else
		{
			m_SCControl.PCSCClose(); return FALSE;
		}
	}
	else
	{
		m_SCControl.PCSCClose(); return FALSE;
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|장치가 들어왔을때 컨넥션 시도를 하는 함수
//|
//---------------------------------------------------------------
BOOL CTrayDlg::CardConnect()
{
	BOOL b=FALSE;
	if(m_SCControl.bOpen(1))
	{
		CStaticMyFile::logfile("기존에 스마트장지를 지운다");
		fo.reset();
		m_SCControl.PCSCClose();
	}
	if(m_SCControl.PCSCOpen())	
	{
		if(!m_SCControl.Connect(0))
		{
			CStaticMyFile::logfile("스마트장치CardConnect 실패");
		}
	}

	if(m_SCControl.bOpen(1))
	{
		CStaticMyFile::logfile("스마트장치 정상로드"); b= TRUE;
	}
	else
	{
		m_SCControl.PCSCClose();
	}
	return b;
}
//--------------------------------------------------------------
//|
//|디바이스체크 Thread 함수
//|
//---------------------------------------------------------------
DWORD WINAPI CTrayDlg::DevThreadProc(LPVOID param)
{
	CStaticMyFile::logfile("쓰래드-------------------------------------------------시작");
	CTrayDlg* d=(CTrayDlg*)param;
	bool loop=1;
	while(loop)
	{
		DWORD result=WaitForSingleObject(d->EVent,1000);
		switch(result)
		{
		case WAIT_OBJECT_0:	loop=0;CStaticMyFile::logfile("----------쓰래드종료이벤트받았다------------------");	break;
		case WAIT_TIMEOUT: d->DevWatch();
		}
	}
	CloseHandle(d->EVent); d->EVent=NULL;
	CStaticMyFile::logfile("쓰래드-------------------------------------------------종료");
	return 0;
}
BOOL CTrayDlg::SetDevWatch()
{
	DWORD ThreadId=NULL; 	 hTrayThread=NULL; Sus=1;
	EVent=CreateEvent(NULL, FALSE, FALSE, NULL);
	hTrayThread = CreateThread(NULL, 0,DevThreadProc, (PVOID)this, CREATE_SUSPENDED, &ThreadId);
	if(hTrayThread) return TRUE;
	AfxMessageBox("스마트카드 로드 스래드 실패");
	return FALSE;
}
BOOL CTrayDlg::DevWatch()
{
	CStaticMyFile::logfile("-TrayDlg--------------------------------------------------------------시작");
	if(CStaticMyFile::_tmain(ANYQ_DEVICE_NAME))
	{
		CStaticMyFile::logfile("----%s찾았다",ANYQ_DEVICE_NAME);
		if(CardConnect()) 
		{
			if(foInfoset())
			{
				CStaticMyFile::logfile("스마트장치와 통신가능");
				CStaticMyFile::logfile(" 들어온 스마트카드장치를 읽었다:%s",fo.cooper);
				if(fo.bMemory==FALSE)
				{
					SetEvent(ghEvent);
					CStaticMyFile::logfile("업데이트 함수 메시지 호출");
					pGress.StopDevFind();
					SendMessage(UM_USER_MSG,TRAY_UDATE); 
					Suspend();
				}
				else if(fo.bMemory)
				{
					BOOL ex=CStaticMyFile::FindFileAndFolder(ProgramRoot+fo.cooper+"PokoUSB.e");
					if(!ex)
						CStaticMyFile::logfile("실행할파일:%s가 없다",ProgramRoot+fo.cooper+"PokoUSB.e");
					if(ex)
					{
						SetEvent(ghEvent);
						CStaticMyFile::logfile("업데이트 함수 메시지 호출");
						pGress.StopDevFind();
						SendMessage(UM_USER_MSG,TRAY_UDATE); 
						Suspend();
					}
				}
			}
		}
	}
	else if(CStaticMyFile::_tmain(EMV_DEVICE_NAME))
	{
		CStaticMyFile::logfile("----%s찾았다",EMV_DEVICE_NAME);
		if(CardConnect()) 
		{
			if(foInfoset())
			{
				CStaticMyFile::logfile("스마트장치와 통신가능");
				if(atoi(fo.cooper)>0)
				{
					CStaticMyFile::logfile(" 들어온 스마트카드장치를 읽었다:%s",fo.cooper);
					CStaticMyFile::logfile("업데이트 함수 메시지 호출");
					pGress.StopDevFind();
					SetEvent(ghEvent);
					SendMessage(UM_USER_MSG,TRAY_UDATE); 	
					Suspend();
				}
			}
		}
	}
	CStaticMyFile::logfile("-TrayDlg------------------------------------------------------------------종료");
	return 0;
}
BOOL CTrayDlg::StopDevWatch()
{
	if(EVent)
	{
		ResumeThread(hTrayThread); 
		CStaticMyFile::logfile("----------쓰래드종료이벤트발생------------------");
		SetEvent(EVent); CloseHandle(hTrayThread);
	}
	return 0;
}
void CTrayDlg::Suspend()
{
	CStaticMyFile::logfile("Sus:%s,%p",Sus?"TRUE":"FALSE",hTrayThread);
	if(!Sus)
	{
		SuspendThread(hTrayThread);		Sus=1;
	}
}
void CTrayDlg::Resume()
{
	CStaticMyFile::logfile("Sus:%s,%p",Sus?"TRUE":"FALSE",hTrayThread);
	if(Sus)
	{
		ResumeThread(hTrayThread);		Sus=0;
	}
}


//--------------------------------------------------------------
//|
//|디바이스체크 업데이트 Setup.exe와 Update.exe함수
//|
//---------------------------------------------------------------
DWORD WINAPI CTrayDlg::SetupThreadProc(LPVOID param)
{
	CStaticMyFile::logfile("쓰래드-------------------------------------------------시작");
	CTrayDlg* d=(CTrayDlg*)param;
	bool loop=1;
	while(loop)
	{
		DWORD result=WaitForSingleObject(d->SetupEVent,200);
		switch(result)
		{
		case WAIT_OBJECT_0:	loop=0;CStaticMyFile::logfile("----------쓰래드종료이벤트받았다------------------");	break;
		case WAIT_TIMEOUT: d->SetupWatch();
		}
	}
	CloseHandle(d->SetupEVent); d->SetupEVent=NULL;
	CStaticMyFile::logfile("쓰래드-------------------------------------------------종료");
	return 0;
}
BOOL CTrayDlg::SetSetupWatch()
{
	DWORD ThreadId=NULL; hSetupThread=NULL; SetupSus=1;
	SetupEVent=CreateEvent(NULL, FALSE, FALSE, NULL);
	hSetupThread = CreateThread(NULL, 0,SetupThreadProc, (PVOID)this, CREATE_SUSPENDED, &ThreadId);
	if(hSetupThread) return TRUE;
	AfxMessageBox("스마트카드 로드 스래드 실패");
	return FALSE;
}
BOOL CTrayDlg::SetupWatch()
{
	CStaticMyFile::logfile("-SetupWatch--------------------------------------------------------------시작");
	switch(Value)
	{
	case 0:	
		{
			SetupExe();		Value=3;
		}	break;
	case 1:	
		{
			BeforeValue=1;
			if(UpdateExe())
			{
				if(CStaticMyFile::ExistProcess("Update.exe"))
				{
					Value=2; break;
				}
			}
		}break;	
	case 2:
		{
			HANDLE E = CreateEvent(NULL, FALSE, FALSE, NULL);
			WaitForSingleObject(E, 1000);
			CloseHandle(E);
			if(CStaticMyFile::ExistProcess("Setup.exe")||CStaticMyFile::ExistProcess(fo.cooper+"PokoUSB.e"))
			{
				CloseSetupThread(); SendMessage(WM_CLOSE);  Value=0;
			}
			else
			{
				Value=BeforeValue;
			}
		}break;
	case 3:
		{
			if(!CStaticMyFile::ExistProcess("Setup.exe"))
			{
				CString ph = ProgramRoot+"Setup.exe";	CStaticMyFile::RemveFile(ph);	Value=1;
			}
		}
	case 4:
		{
			BeforeValue=4;
			if(MainExe())
			{
				if(CStaticMyFile::ExistProcess(fo.cooper+"PokoUSB.e"))
				{
					Value=2; break;
				}
			}
			else
			{
				CString ph = ProgramRoot+"Update.exe";
				CStaticMyFile::logfile("%s",ph);
				if(CStaticMyFile::FindFileAndFolder(ph)&&!CStaticMyFile::ExistProcess("Update.exe"))
				{
					Value=1; break;
				}
			}
		}
	}
	CStaticMyFile::logfile("-SetupWatch------------------------------------------------------------------종료");
	return 0;
}
void CTrayDlg::SetupSuspend()
{
	if(!SetupSus)
	{
		SuspendThread(hSetupThread);		SetupSus=1;
	}
}
void CTrayDlg::SetupResume()
{
	CStaticMyFile::logfile("Sus:%s,%p",Sus?"TRUE":"FALSE",hTrayThread);
	if(SetupSus)
	{
		ResumeThread(hSetupThread);		SetupSus=0;
	}
}
void CTrayDlg::CloseSetupThread()
{
	if(SetupEVent)
	{
		CStaticMyFile::logfile("----------Setup쓰래드종료이벤트발생------------------");
		SetEvent(SetupEVent); CloseHandle(hSetupThread); hSetupThread=NULL;
	}
}
BOOL CTrayDlg::SetupExe()
{
	BOOL b=FALSE;
	CString ph = ProgramRoot+"Setup.exe";
	CStaticMyFile::logfile("%s",ph);
	if(CStaticMyFile::FindFileAndFolder(ph))
	{
		PROCESS_INFORMATION ProcessInfo; 
		BOOL b=::CreateProcess(ph, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(b) 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 1000);
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess );
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread );
			CStaticMyFile::logfile("%s실행",ph);
			b=TRUE;
		}			
	}
	return b;
}
BOOL CTrayDlg::UpdateExe()
{
	BOOL b=FALSE;
	CString ph = ProgramRoot+"Update.exe";
	CStaticMyFile::logfile("%s",ph);
	if(CStaticMyFile::FindFileAndFolder(ph))
	{
		PROCESS_INFORMATION ProcessInfo; 
		BOOL b=::CreateProcess(ph, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(b) 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 1000);
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess );
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread );
			CStaticMyFile::logfile("%s실행",ph);
			b=TRUE;
		}			
	}
	return b;
}
BOOL CTrayDlg::MainExe()
{
	BOOL bb=FALSE;
	PROCESS_INFORMATION ProcessInfo; 
	CWnd* pWnd=NULL;
	CString RootMainPlug=ProgramRoot+fo.cooper+"PokoUSB.e";
	CStaticMyFile::logfile("업데이트가없다 MainPlug 실행");
	if(CStaticMyFile::FindFileAndFolder(RootMainPlug))
	{
		BOOL b=::CreateProcess(RootMainPlug, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		CStaticMyFile::logfile("CreateProcess:%s",b? "성공":"실패");
		if(!b)
		{
			AfxMessageBox("메인플러그 실행에 실패 했습니다 제부팅해주세요"); 
		}
		else 
		{
			WaitForInputIdle(ProcessInfo.hProcess, 1000);
			if(ProcessInfo.hProcess)
				CloseHandle( ProcessInfo.hProcess);
			if(ProcessInfo.hThread)
				CloseHandle( ProcessInfo.hThread);
			 bb=TRUE;
		}
	}
	return bb;
}