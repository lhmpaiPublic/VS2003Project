// SecurityDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "staticmyfile.h"
#include "PCSCControl.h"
#include <Dbt.h>
#include "SecurityPassDlg.h"
#include "SecurityDlg.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"

// CSecurityDlg 대화 상자입니다.
POS CSecurityDlg::Monitor[4];
int CSecurityDlg::idx=0;
IMPLEMENT_DYNAMIC(CSecurityDlg, CDialog)
CSecurityDlg::CSecurityDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSecurityDlg::IDD, pParent),
	m_hDll(NULL),
	flag(0),
	nDesktopWidth(0),
	nDesktopHeight(0),
	Secu(0),
	SecuritySet(FALSE),
	dlg(this)
{
	SVdlg=(CSVMassangerDlg *)pParent;
}

CSecurityDlg::~CSecurityDlg()
{
}

void CSecurityDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSecurityDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_DEVICECHANGE() 
END_MESSAGE_MAP()


// CSecurityDlg 메시지 처리기입니다.

void CSecurityDlg::OnPaint()
{
	if(flag)
	{
		CPaintDC dc(this); // device context for painting
		// TODO: 여기에 메시지 처리기 코드를 추가합니다.
		CString setting = "";
		CPicture m_Picture;
		setting=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\" + CSVMassangerDlg::mycooper + "PokoUSB\\Setting","PicturePath");
		if(setting != "")
		{
			m_Picture.Load(setting);
			/*int width = m_Picture.m_Width;
			int height = m_Picture.m_Height;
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
			int y = nDesktopHeight/2 - height/2;*/
			if(m_Picture.m_Width>Monitor[0].width||m_Picture.m_Height >Monitor[0].heigth)
			{
				m_Picture.Show(&dc, CRect(Monitor[0].x,Monitor[0].y,Monitor[0].width,Monitor[0].heigth)); // Change Original Dimentions
				if(cMon==2)
					m_Picture.Show(&dc, CRect(Monitor[1].x,Monitor[1].y,Monitor[1].width,Monitor[1].heigth));
			}
			else
			{
				CStaticMyFile::logfile("X:%d,Y:%d,W:%d, H:%d",Monitor[0].x,Monitor[0].y,Monitor[0].width, Monitor[0].heigth);
				int wx=Monitor[0].x+((Monitor[0].width-Monitor[0].x)/2);
				int wy=Monitor[0].y+((Monitor[0].heigth-Monitor[0].y)/2);
				m_Picture.Show(&dc, CRect(wx-(m_Picture.m_Width/2),wy-(m_Picture.m_Height/2),wx+(m_Picture.m_Width/2),wy+(m_Picture.m_Height/2))); // Change Original Dimentions
				if(cMon==2)
				{
					CStaticMyFile::logfile("X:%d,Y:%d,W:%d, H:%d",Monitor[1].x,Monitor[1].y,Monitor[1].width, Monitor[1].heigth);
					int wxx=Monitor[1].x+((Monitor[1].width-Monitor[1].x)/2);
					int wyy=Monitor[1].y+((Monitor[1].heigth-Monitor[1].y)/2);
					m_Picture.Show(&dc, CRect(wxx-(m_Picture.m_Width/2),wyy-(m_Picture.m_Height/2),wxx+(m_Picture.m_Width/2),wyy+(m_Picture.m_Height/2))); // Change Original Dimentions
				}
			}
		}
		else
		{
			m_Picture.Load(CSVMassangerDlg::hUse,IDR_JPG_MONITOR, "JPG");		
			m_Picture.Show(&dc, CRect(Monitor[0].x,Monitor[0].y,Monitor[0].width,Monitor[0].heigth)); // Change Original Dimentions
			if(cMon==2)
				m_Picture.Show(&dc, CRect(Monitor[1].x,Monitor[1].y,Monitor[1].width,Monitor[1].heigth));
			m_Picture.UpdateSizeOnDC(&dc); // Get Picture Dimentions In Pixels
		}
	}
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}
BOOL CALLBACK CSecurityDlg::MonitorEnumProc(HMONITOR hMonitor,HDC hdcMonitor,LPRECT lprcMonitor,LPARAM dwData)
{
	MONITORINFOEX mi;
	mi.cbSize=sizeof(MONITORINFOEX);
	GetMonitorInfo(hMonitor,&mi);
	CStaticMyFile::logfile("모니터 핸들 = %x, 좌표=(%d,%d)-(%d,%d) %s",hMonitor,
		lprcMonitor->left,lprcMonitor->top,lprcMonitor->right,lprcMonitor->bottom,
		(mi.dwFlags & MONITORINFOF_PRIMARY)==0 ? "":"주 모니터");
	Monitor[idx].x = lprcMonitor->left;
	Monitor[idx].y = lprcMonitor->top;
	Monitor[idx].width = lprcMonitor->right;
	Monitor[idx].heigth = lprcMonitor->bottom; idx++;
	return TRUE;
}
BOOL CSecurityDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	/////////////////////////////////// Load Dll //////////////////////////////////////
	if((m_hDll = LoadLibrary("WinLockDll.dll")) == NULL)
	{
		AfxMessageBox("WinLockDll.dll파일을 찾을 수 없습니다.");
		return FALSE;
	}
	///////////////////////////// 레지스트 값 읽기 ///////////////////////////////

	//////////////////////////////// Key Hooking /////////////////////////////////
	SetHookingMode = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskSwitching_Enable_Disable");
	SetHookingMode1 = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskManager_Enable_Disable");
	SetHookingMode2 = (FuncSetHookingMode)GetProcAddress(m_hDll, "Taskbar_Show_Hide");
	//////////////////////////////// Resister Check //////////////////////////////////
	CStaticMyFile::RegisterForDeviceNotifications(m_hWnd);
	flag=1;
	GetMonitorsDisplay();
	SetWindowPos(&CWnd::wndTop,VitualScreen.left,VitualScreen.bottom,VitualScreen.right,VitualScreen.bottom,SWP_NOZORDER|SWP_NOREPOSITION);
	ShowWindow(SW_HIDE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CSecurityDlg::SetSecurity()
{
	if(SecuritySet==FALSE)
	{
		SecuritySet=TRUE;
		CStaticMyFile::ProcessKill("taskmgr.exe"); 
		CStaticMyFile::logfile("Security설정:%s",CSVMassangerDlg::mycooper);
		SetHookingMode(FALSE);
		SetHookingMode1(FALSE);
		SetHookingMode2(FALSE);
		SetWindowPos(&CWnd::wndTop,VitualScreen.left,VitualScreen.top,VitualScreen.right,VitualScreen.bottom,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_SHOW);
		Secu=1;
	}
}
void CSecurityDlg::SetdisSecurity()
{
	if(SecuritySet=TRUE)
	{
		SecuritySet=FALSE;
		CStaticMyFile::logfile("Security해지:%s",CSVMassangerDlg::mycooper);
		SetHookingMode(TRUE);
		SetHookingMode1(TRUE);
		SetHookingMode2(TRUE);
		SetWindowPos(NULL,VitualScreen.left,VitualScreen.bottom,VitualScreen.right,VitualScreen.bottom,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_HIDE);
		Secu=0;
	}
}
void CSecurityDlg::GetMonitorsDisplay()
{
	HDC hdc;
	PAINTSTRUCT ps;
	hdc=::BeginPaint(NULL, &ps);
	cMon=GetSystemMetrics(SM_CMONITORS);
	if (cMon == 0)
	{
		CStaticMyFile::logfile("다중 모니터를 지원하지 않는 시스템입니다");
	} 
	else 
	{
		CStaticMyFile::logfile("모니터 개수 = %d, 색상 포맷=%s",cMon,GetSystemMetrics(SM_SAMEDISPLAYFORMAT) ? "모두 동일":"다름");

		VitualScreen.left=GetSystemMetrics(SM_XVIRTUALSCREEN);
		VitualScreen.top=GetSystemMetrics(SM_YVIRTUALSCREEN);
		VitualScreen.right=VitualScreen.left+GetSystemMetrics(SM_CXVIRTUALSCREEN);
		VitualScreen.bottom=VitualScreen.top+GetSystemMetrics(SM_CYVIRTUALSCREEN);
		CStaticMyFile::logfile("가상 화면=(%d,%d)-(%d,%d)",VitualScreen.left,VitualScreen.top,
			VitualScreen.right,VitualScreen.bottom);
		EnumDisplayMonitors(NULL,NULL,MonitorEnumProc,(LPARAM)hdc);
	}
	::EndPaint(NULL, &ps);
}
void CSecurityDlg::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	flag=0;
	SetHookingMode(TRUE);
	SetHookingMode1(TRUE);
	SetHookingMode2(TRUE);
	CDialog::OnCancel();
}
BOOL CSecurityDlg::CallPass()
{
	BOOL b;
	CString  cardserial;
	CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
	cardserial = CSVMassangerDlg::Card->Command("00CA001108");
	/*CString regeditserial;
	regeditserial=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\"+CSVMassangerDlg::mycooper+"PokoUSB\\Setting","CardSerial");
	if(cardserial!=regeditserial)
	{
		MessageBox("보안을 설정한 카드가 아닙니다","Security", MB_OK);
		CStaticMyFile::logfile("보안을 설정한 카드가 아닙니다");
		SetForegroundWindow();		ShowWindow(SW_SHOW);	
		return FALSE;
	}*/
	if(Secu!=1) return FALSE;
	Secu++;
	CStaticMyFile::logfile("패스워드창을 뛰운다");
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		SetdisSecurity();
		CStaticMyFile::logfile("메인창 활성화");
		b=TRUE;
		Secu=0;
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		ShowWindow(SW_SHOW); SetActiveWindow();	
		b=FALSE;
		Secu=1;
		//  dismissed with Cancel
	}
	return b;
}
void CSecurityDlg::CallLostPass()
{
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		AfxGetApp()->WriteProfileString("Setting", "Security", "FALSE");
		AfxGetApp()->WriteProfileString("Setting", "PicturePath", "");
		AfxGetApp()->WriteProfileString("Setting", "CardSerial", "");
		SetdisSecurity();
		SVdlg->SendMessage(WM_CLOSE);
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		ShowWindow(SW_SHOW); SetActiveWindow();			
		//  dismissed with Cancel
	}
}
BOOL CSecurityDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	switch(pMsg->message)
	{
	case WM_KEYDOWN :
		{
			if(pMsg->wParam == VK_F12 && GetKeyState(VK_CONTROL) < 0)
			{
				CallLostPass();
			}
			if(pMsg->wParam == VK_F3 && GetKeyState(VK_CONTROL) < 0)
			{
				AfxGetApp()->WriteProfileString("Setting", "Security", "FALSE");
				AfxGetApp()->WriteProfileString("Setting", "PicturePath", "");
				AfxGetApp()->WriteProfileString("Setting", "CardSerial", "");				
			}
			if (pMsg->wParam == VK_F1 || pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE
				|| pMsg->wParam == VK_TAB || pMsg->wParam == VK_LWIN || pMsg->wParam == VK_RWIN)
				return TRUE;
		}
	case WM_SYSKEYDOWN:
		{
			if(pMsg->wParam==VK_F4||pMsg->wParam==VK_F1)
				return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
BOOL CSecurityDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			SetThread();
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			dlg.EndDialog(IDCANCEL);
		}break; 
	}
	return TRUE;
}
BOOL CSecurityDlg::SetThread()
{
	DWORD ThreadId=NULL;HANDLE  hThread=NULL;
	hThread = CreateThread(NULL, 0,ThreadProc, (PVOID)this, 0, &ThreadId);
	if(hThread)
		CloseHandle(hThread);
	return TRUE;
}
DWORD WINAPI CSecurityDlg::ThreadProc(LPVOID param)
{
	CStaticMyFile::logfile("쓰래드-------------------------------------------------시작");
	CSecurityDlg* d=(CSecurityDlg*)param;
	d->ThreadLoop();
	CStaticMyFile::logfile("쓰래드-------------------------------------------------종료");
	return 0;
}
BOOL CSecurityDlg::ThreadLoop()
{
	if(((CSVMassangerDlg*)GetParent())->CardConnect()&&SecuritySet)
	{
		if(flag)
			if(CallPass())
				SVdlg->SetTimer(4, 100, NULL);;
	}
	return TRUE;
}
