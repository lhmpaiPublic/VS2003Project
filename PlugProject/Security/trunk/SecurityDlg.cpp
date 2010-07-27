// SecurityDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Security.h"
#include "SecurityDlg.h"
#include "SeconDialog.h"
#include "define.h"
#include <dbt.h>
#include <shlwapi.h>
#include <windows.h>
#pragma comment(lib, "shlwapi.lib")
#include "staticmyfile.h"
#include <tlhelp32.h>
#include ".\securitydlg.h"
//#include <afx.h>

//#define WINVER 0x0500
//#include <multimon.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

HMODULE  CSecurityDlg::hUse=NULL;
CString CSecurityDlg::cooper="0000";
PCSCControl* CSecurityDlg::Card=NULL;
/////////////////////////////////////////////////////////////////////////////
//				monitor info
monitor monitorinfo[4];
int idx = 0;
int y;
BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor,HDC hdcMonitor,LPRECT lprcMonitor,LPARAM dwData)
{
   TCHAR sInfo[256];
   MONITORINFOEX mi;

   mi.cbSize=sizeof(MONITORINFOEX);
   GetMonitorInfo(hMonitor,&mi);
   wsprintf(sInfo,"모니터 핸들 = %x, 좌표=(%d,%d)-(%d,%d) %s",hMonitor,
      lprcMonitor->left,lprcMonitor->top,lprcMonitor->right,lprcMonitor->bottom,
      (mi.dwFlags & MONITORINFOF_PRIMARY)==0 ? "":"주 모니터");
   monitorinfo[idx].x = lprcMonitor->right;
   monitorinfo[idx].y = lprcMonitor->bottom; idx++;
   TextOut((HDC)dwData,10,y,sInfo,lstrlen(sInfo));
   y+=20;
   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd,UINT iMessage,WPARAM wParam,LPARAM lParam)
{
   HDC hdc;
   PAINTSTRUCT ps;
   TCHAR Mes[256];
   int cMon;
   RECT rcVirt;

   switch(iMessage) {
   case WM_LBUTTONDOWN:
   case WM_DISPLAYCHANGE:
      InvalidateRect(hWnd,NULL,TRUE);
      UpdateWindow(hWnd);
      return 0;
   case WM_PAINT:
      hdc=BeginPaint(hWnd, &ps);
      cMon=GetSystemMetrics(SM_CMONITORS);
      if (cMon == 0) {
          lstrcpy(Mes,"다중 모니터를 지원하지 않는 시스템입니다");
          TextOut(hdc,10,10,Mes,lstrlen(Mes));
      } else {
          wsprintf(Mes,"모니터 개수 = %d, 색상 포맷=%s",cMon, 
             GetSystemMetrics(SM_SAMEDISPLAYFORMAT) ? "모두 동일":"다름");
          TextOut(hdc,10,10,Mes,lstrlen(Mes));
 
          rcVirt.left=GetSystemMetrics(SM_XVIRTUALSCREEN);
          rcVirt.top=GetSystemMetrics(SM_YVIRTUALSCREEN);
          rcVirt.right=rcVirt.left+GetSystemMetrics(SM_CXVIRTUALSCREEN);
          rcVirt.bottom=rcVirt.top+GetSystemMetrics(SM_CYVIRTUALSCREEN);
          wsprintf(Mes,"가상 화면=(%d,%d)-(%d,%d)",rcVirt.left,rcVirt.top,
             rcVirt.right,rcVirt.bottom);

          TextOut(hdc,10,30,Mes,lstrlen(Mes));
 
          y=50;
          EnumDisplayMonitors(NULL,NULL,MonitorEnumProc,(LPARAM)hdc);
      }
      EndPaint(hWnd, &ps);
      return 0;
   case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
   }
   return(DefWindowProc(hWnd,iMessage,wParam,lParam));
}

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
// CSecurityDlg dialog

CSecurityDlg::CSecurityDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSecurityDlg::IDD, pParent),
	nDesktopWidth(0),
	nDesktopHeight(0),
	m_hMutex(NULL)
{
	//{{AFX_DATA_INIT(CSecurityDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = LoadIcon(hUse, MAKEINTRESOURCE(IDR_MAINFRAME));
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
	
}

void CSecurityDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSecurityDlg)
	DDX_Control(pDX, IDC_STATIC_BACKGROUND, m_staticBack);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSecurityDlg, CDialog)
	//{{AFX_MSG_MAP(CSecurityDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_DEVICECHANGE() 
	ON_WM_TIMER()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSecurityDlg message handlers

typedef BOOL (WINAPI *SetLayer)(HWND hWnd, COLORREF crKey, BYTE bAlpha, DWORD dwFlags);
//#define LWA_COLORKEY            0x01
//#define LWA_ALPHA               0x02

typedef int (WINAPI *FuncSetHookingMode)(BOOL command);
FuncSetHookingMode SetHookingMode;
//typedef int (WINAPI *FuncSetHookingMode1)(BOOL command);
FuncSetHookingMode SetHookingMode1;
//typedef int (WINAPI *FuncSetHookingMode2)(BOOL command);
FuncSetHookingMode SetHookingMode2;

BOOL CSecurityDlg::OnInitDialog()
{	CDialog::OnInitDialog();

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

	Card=new PCSCControl;
	/*if(!Card)
	{
		OnCancel();		return FALSE; 
	}
	if(CardConnect()) 
	{
		if(foInfoset())
		{
			CStaticMyFile::logfile("장치접속");
			UserPinActivity();
		}
	}*/
	SetWindowText("Security");
	nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
	nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
	m_PassDlg.Create(CPasswordDlg::IDD,this);
	m_LostPassDlg.Create(CLostPass::IDD,this);

	m_hMutex = CreateMutex(NULL, FALSE, "Security"); //do early

	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		//MessageBox("이미 실행중입니다", "Poko USB", MB_ICONSTOP);
		OnCancel();		return FALSE; 
	}
	//CStaticMyFile::ProcessKill("taskmgr.exe"); // ProcessKill("taskmgr.exe");
	CStaticMyFile::logfile("Security:%s",cooper);

	/////////////////////////////////// Load Dll //////////////////////////////////////
	if((m_hDll = LoadLibrary("WinLockDll.dll")) == NULL)
	{
		AfxMessageBox("WinLockDll.dll파일을 찾을 수 없습니다.");
		return FALSE;
	}

	WndProc(NULL, WM_PAINT, NULL,NULL);


	///////////////////////////// 레지스트 값 읽기 ///////////////////////////////
	
	//////////////////////////////// Key Hooking /////////////////////////////////
	SetHookingMode = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskSwitching_Enable_Disable");
	//SetHookingMode(FALSE);
	SetHookingMode(TRUE);

	SetHookingMode1 = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskManager_Enable_Disable");
	//SetHookingMode1(FALSE);
	SetHookingMode1(TRUE);

	SetHookingMode2 = (FuncSetHookingMode)GetProcAddress(m_hDll, "Taskbar_Show_Hide");
	//SetHookingMode2(FALSE);	
	SetHookingMode2(TRUE);
	//////////////////////////////// Resister Check //////////////////////////////////

	return TRUE;
	//////////////////////////////// Screen Position //////////////////////////////////
	SetWindowPos(&CWnd::wndTop,0,0,nDesktopWidth,nDesktopHeight,SWP_NOZORDER|SWP_NOREPOSITION);

	if(idx > 0)
	{
		SeconDialog *dlg = new SeconDialog;
		dlg->Create(IDD_DIALOG_DUALMONITOR, NULL);
		dlg->ShowWindow(TRUE);
	}
	RegisterForDeviceNotifications();
 	/*m_hBrushBackground = CreateSolidBrush(RGB(0, 0, 0));
 	HMODULE hUser32 = GetModuleHandle(_T("USER32.DLL"));
 	SetLayer pSetLayer = (SetLayer)GetProcAddress(hUser32, "SetLayeredWindowAttributes");

 	if(pSetLayer == NULL)
 	{
 		MessageBox("win2000 이상");
 		return FALSE;
 	}
 	int	chAlpha = 255; //투명도 설정 0 ~ 255
 	SetWindowLong(this->m_hWnd, GWL_EXSTYLE, GetWindowLong(this->m_hWnd, GWL_EXSTYLE) | 0x80000);
 	pSetLayer(this->m_hWnd, 0,chAlpha, LWA_ALPHA);*/
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}
void CSecurityDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

static int width, height;
void CSecurityDlg::OnPaint() 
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
		CString setting = "1.jpg";

		//setting=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\" + cooper + "PokoUSB\\Setting","PicturePath");
		if(setting != "")
		{
			m_Picture.Load(setting);
			width = m_Picture.m_Width;
			height = m_Picture.m_Height;
			if(width > nDesktopWidth || height > nDesktopHeight)
			{
				if( width <= height )
				{
					while(height > nDesktopHeight)
					{
						height = (int)(height * 0.9);
						width = (int)(width * 0.9);
					}
				}
				else if( width >= height )
				{
					while(width > nDesktopWidth)
					{
						height = (int)(height * 0.9);
						width = (int)(width * 0.9);
					}
				}
			}
			int x = nDesktopWidth/2 - width/2;
			int y = nDesktopHeight/2 - height/2;
			m_Picture.Show(&dc, CRect(x,y,width+x,height+y));
		}
		else
		{
			m_Picture.Load(hUse,IDR_JPG_MONITOR, "JPG");		
			m_Picture.Show(&dc, CRect(0,0,nDesktopWidth,nDesktopHeight)); // Change Original Dimentions
			m_Picture.UpdateSizeOnDC(&dc); // Get Picture Dimentions In Pixels
		}
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSecurityDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

BOOL CSecurityDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(m_PassCheck == TRUE)
		OnOK();
	static int count=0;
	switch(pMsg->message)
	{
	case WM_KEYDOWN :
		{
			if(pMsg->wParam == 123 && GetKeyState(VK_CONTROL) < 0)
			{
				m_LostPassDlg.ShowWindow(SW_SHOW);
			}
			
			if (pMsg->wParam == VK_F1 || pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE
				|| pMsg->wParam == VK_TAB || pMsg->wParam == VK_LWIN || pMsg->wParam == VK_RWIN)
				return TRUE;
		}
	case WM_SYSKEYDOWN :
		{
			if(GetKeyState(VK_CONTROL) < 0)
			{
				count++;
			}			 
		}
	case WM_CHAR:
		{
			char c =pMsg->wParam;
			if(c=='k')
			{
				count=0;
			}
			if(count==10)	
			{
				if(c=='v')
					SendMessage(WM_CLOSE);
			}
		}
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}
void CSecurityDlg::OnOK() 
{
	// TODO: Add extra validation here
	m_Picture.FreePictureData();

	SetHookingMode(TRUE);
	SetHookingMode1(TRUE);
	SetHookingMode2(TRUE);

	Card->PCSCClose();	
	KillTimer(3);
	if(m_hMutex)
	{
		ReleaseMutex(m_hMutex);		CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	CDialog::OnOK();
}
BOOL CSecurityDlg::UserPinActivity()
{
	if(m_PassCheck != TRUE)
	{
		m_PassDlg.ShowWindow(SW_SHOW); 
		if(SmartType=="0003")
			SetTimer(3,500,NULL);
	}
	else if(m_PassCheck == TRUE)
		OnOK();
	return TRUE;
}

BOOL CSecurityDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			Sleep(200);
			if(CardConnect()) 
			{
				if(foInfoset())
				{
					CStaticMyFile::logfile("장치접속");
					UserPinActivity();
				}
			}
		}break;  
	case DBT_DEVICEREMOVECOMPLETE: 
		{
			if(foInfoset() == FALSE)
			{
				m_PassDlg.ShowWindow(SW_HIDE);
				KillTimer(3);
			}
		}
	} 
	return TRUE;
}
//--------------------------------------------------------------
//|
//|스마트카드 이벤트 발생 등록
//|
//---------------------------------------------------------------
void CSecurityDlg::RegisterForDeviceNotifications()
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(GetSafeHwnd(), &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
}
BOOL CSecurityDlg::CardConnect()
{
	BOOL b=FALSE;
	if(!Card->bOpen(1))
		if(Card->PCSCOpen())	
			if(!Card->Connect(0))
			{
				Sleep(1000);
				if(Card->PCSCOpen())	
					Card->Connect(0);
			}
	if(Card->bOpen(1))
		b= TRUE;
	else
		Card->PCSCClose();
	return b;
}
BOOL CSecurityDlg::foInfoset()
{
	BOOL b=TRUE;
	CString SCardInfo; 	SmartType="0000";
	CString temp="";
	if(Card->Command("00A4040007D4106511935450") == "9000")
	{
		temp = Card->Command("00CA001108");	temp = temp.Mid(2,4);
		CStaticMyFile::logfile("SmartCard 제휴사코드:%s",temp);
		SCardInfo = Card->Command("00B0810011"); 
		if(SCardInfo.Right(4) == "9000")
		{
			SmartType = SCardInfo.Mid(18,4);
			CStaticMyFile::logfile("CardType:%s",SmartType=="0003"? "SmartMemory":(SmartType=="0004"?"PokoUSB+":"PokoUSB"));
		}
		if(!cooper==temp)
		{
			Card->PCSCClose(); b= FALSE;
		}
	}
	else
	{
		Card->PCSCClose(); b= FALSE;
	}
	return b;
}
//--------------------------------------------------------------
//|
//|메모리팝업창을 죽이기 위한 함수
//|
//---------------------------------------------------------------
void CSecurityDlg::KillDriveWindow(void)
{
	static CWnd* pWnd=NULL;
	char WinName[64];
	for(int i =0; i< 12; i++)
	{
		sprintf(WinName,"SmartMemory (%c:)", 'F'+i);
		pWnd=NULL;
		pWnd = FindWindow(NULL, WinName);
		if(pWnd)
		{
			pWnd->SendNotifyMessage( WM_SYSCOMMAND, SC_CLOSE, 0);
		}
	}
	if(osi.dwMajorVersion == 6)
	{
		pWnd=NULL;
		pWnd=FindWindow(NULL, "자동 실행");
		if(pWnd) 
		{
			pWnd->SendMessage(WM_CLOSE);
		}
	}
}
void CSecurityDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent) {
	case 3:
		{
			KillDriveWindow();		
		}break;
	default:
		break;

	}	
	CDialog::OnTimer(nIDEvent);
}
