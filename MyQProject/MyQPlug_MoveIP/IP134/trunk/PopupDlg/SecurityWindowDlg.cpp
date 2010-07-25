// SecurityWindowDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SecurityWindowDlg.h"
#include "../HelpClass/Picture.h"
#include "DlgControl.h"
#include ".\securitywindowdlg.h"

deque<RECT*> CSecurityWindowDlg::Monitor;

// CSecurityWindowDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSecurityWindowDlg, CDialog)
CSecurityWindowDlg::CSecurityWindowDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSecurityWindowDlg::IDD, pParent),
	m_hDll(NULL),
	Width(0),
	Height(0),
	bEnableDlg(FALSE)
{
}

CSecurityWindowDlg::~CSecurityWindowDlg()
{
	if(m_hDll)
	{
		FreeLibrary(m_hDll); m_hDll=NULL;
	}
	for(int i =0; i < (int)Monitor.size(); i++)
	{
		delete Monitor[i];
	}
	Monitor.clear();
}

void CSecurityWindowDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSecurityWindowDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSecurityWindowDlg 메시지 처리기입니다.

BOOL CSecurityWindowDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	if((m_hDll = LoadLibrary("WinLockDll.dll")) == NULL)
	{
		_SFILE::logfile("15003");
		MessageBox("WinLockDll.dll파일을 찾을 수 없습니다.","컴퓨터보안");
		return FALSE;
	}
	for(int i =0; i < (int)Monitor.size(); i++)
	{
		delete Monitor[i];
	}
	Monitor.clear();
	memset(&VitualScreen,0,sizeof(RECT));
	GetMonitorsDisplay();
	SetHookingMode_TaskSwitching = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskSwitching_Enable_Disable");
	SetHookingMode_TaskManager = (FuncSetHookingMode)GetProcAddress(m_hDll, "TaskManager_Enable_Disable");
	SetHookingMode_Taskbar = (FuncSetHookingMode)GetProcAddress(m_hDll, "Taskbar_Show_Hide");
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSecurityWindowDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.

	if(!SkinImage.IsNull())
	{
		for(int i =0; i < (int)coordinate.size(); i++)
		{
			//SkinImage.StretchBlt(dc.m_hDC, coordinate[i].x,coordinate[i].y,Width, Height,0,0,Width, Height,SRCCOPY);
			SkinImage.TransparentBlt(dc.m_hDC, coordinate[i].x,coordinate[i].y,Width, Height,0,0,Width, Height,RGB(100,100,100));
		}
	}
}
void CSecurityWindowDlg::GetMonitorsDisplay()
{
	HDC hdc;
	PAINTSTRUCT ps;
	hdc=::BeginPaint(NULL, &ps);
	int cMon=GetSystemMetrics(SM_CMONITORS);
	if (cMon == 0)
	{
		_SFILE::logfile("16007");
	} 
	else 
	{
		VitualScreen.left=GetSystemMetrics(SM_XVIRTUALSCREEN);
		VitualScreen.top=GetSystemMetrics(SM_YVIRTUALSCREEN);
		VitualScreen.right=VitualScreen.left+GetSystemMetrics(SM_CXVIRTUALSCREEN);
		VitualScreen.bottom=VitualScreen.top+GetSystemMetrics(SM_CYVIRTUALSCREEN);
		EnumDisplayMonitors(NULL,NULL,MonitorEnumProc,(LPARAM)hdc);
	}
	::EndPaint(NULL, &ps);
}
BOOL CALLBACK CSecurityWindowDlg::MonitorEnumProc(HMONITOR hMonitor,HDC hdcMonitor,LPRECT lprcMonitor,LPARAM dwData)
{
	MONITORINFOEX mi;
	mi.cbSize=sizeof(MONITORINFOEX);
	RECT* rc;
	rc=new RECT;
	GetMonitorInfo(hMonitor,&mi);
	memcpy(rc,lprcMonitor,sizeof(RECT));
	Monitor.push_back(rc);
	return TRUE;
}
void CSecurityWindowDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*))
{
	pfunc=f;
	CString str;
	vector<int> data;
	str.LoadString(CStaticGDI::hUse,IDS_SWINDOWDLGPOS_0);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			CBIniFile::ini->GetProfileString("Security","PictuePath",NULL);
			if(strlen(CBIniFile::getpath))
			{
				SkinImage.Load(CBIniFile::getpath);
			}
			else
			{
				CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_SWINDOWDLG_MONITOR,"IMAGE",SkinImage);
			}
			if(!SkinImage.IsNull())
			{
				Width=SkinImage.GetWidth();
				Height=SkinImage.GetHeight();
				coordinates();
			}
			bEnableDlg=FALSE;
		}
		data.clear();
	}
	if(bEnableDlg==FALSE)
	{
		_PROC::ProcessKill("taskmgr.exe"); 
		SetHookingMode_TaskSwitching(FALSE);
		SetHookingMode_TaskManager(FALSE);
		SetHookingMode_Taskbar(FALSE);
		SetWindowPos(NULL,VitualScreen.left,VitualScreen.top,VitualScreen.right,VitualScreen.bottom,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void CSecurityWindowDlg::coordinates()
{
	if(coordinate.size())
		coordinate.clear();
	RECT rc;
	POINT p;
	ZeroMemory(&p,sizeof(POINT));
	int X;
	int Y;
	for(int i =0; i < (int)Monitor.size(); i++)
	{
		rc=*Monitor[i];
		X=rc.right-rc.left;
		Y=rc.bottom-rc.top;
		if(X>Width)
		{
			p.x=rc.left+((X-Width)/2);
		}
		else
		{
			p.x=rc.left;
		}
		if(Y>Height)
		{
			p.y=rc.top+((Y-Height)/2);
		}
		else
		{
			p.y=rc.top;
		}
		coordinate.push_back(p);
	}
}
void CSecurityWindowDlg::absolution()
{
	if(bEnableDlg)
	{
		SetHookingMode_TaskSwitching(TRUE);
		SetHookingMode_TaskManager(TRUE);
		SetHookingMode_Taskbar(TRUE);
		SetWindowPos(NULL,VitualScreen.left,VitualScreen.bottom,VitualScreen.right,VitualScreen.bottom,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_HIDE);
		bEnableDlg=FALSE;
	}
}
BOOL CSecurityWindowDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			//case VK_CONTROL:
			//case VK_DELETE:
			case VK_ESCAPE:
			case VK_RETURN:
			case VK_F1:
			case VK_TAB:
			case VK_LWIN:
			case VK_RWIN:
				return TRUE;
			case VK_F12:
				{
					if(GetKeyState(VK_CONTROL)<0)
					{
						if(CDlgControl::pDlgCon)
						{
							CDlgControl::bLoginDlgHatkey=TRUE;
							SetHotkey();
							CDlgControl::pDlgCon->SCardLoginChack(POPWINNAME_SCARDLOGINS,NULL);
						}
					}
				}
			}
		}
	case WM_SYSKEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE:
			case VK_RETURN:
			case VK_TAB:
			case VK_LWIN:
			case VK_RWIN:
			case VK_F4:
			case VK_F1:
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
#define KEY_1 7
#define KEY_2 14
#define KEY_3 21
#define KEY_4 28
void CSecurityWindowDlg::SetHotkey()
{
	TCHAR day[MAX_DAT];
	memset(day,0,MAX_DAT);
	time_t  t;
	struct  tm* tm=NULL;
	time(&t);
	tm = localtime(&t);
	wsprintf(day,"%02d%02d%02d%02d",(tm->tm_mon+1)+KEY_1,(tm->tm_mon+1)+KEY_2,tm->tm_mday+KEY_3, tm->tm_mday+KEY_4);
	CDlgControl::Security_Hotkey=day;
}

void CSecurityWindowDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+5>point.y&&rc.left+5>point.x)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

HBRUSH CSecurityWindowDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	CString str="";
	str.LoadString(CStaticGDI::hUse,IDS_SWINDOWDLGEXCEPTION);
	if(nCtlColor==CTLCOLOR_EDIT||(str.Compare("TRUE")==0))
	{
		return hbr;
	}
	pDC->SetBkMode(TRANSPARENT); 
	return (HBRUSH)GetStockObject(NULL_BRUSH); 
}
