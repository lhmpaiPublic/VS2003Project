// MyQWidgetDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include <Dbt.h>
#include "Tray.h"
#include "SmartCard/SmartCardInfo.h"
#include "PopupDlg/DlgControl.h"
#include "Download/Download.h"
#include "Memory/UDLLControl.h"
#include "TrayDlg.h"
#include <CommCtrl.h>
#include "Encryption/Crypt.h"
#include "resistandinf.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define  TRAYICON_TIP "Tray"
#define  DEVICECALL_TIME      1000
#define  DEVICEC_MAXCOUNT      3

// CTrayDlg 대화 상자
CTrayDlg::CTrayDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTrayDlg::IDD, pParent),
	m_hMutex(NULL),
	m_bIsTrayIcon(0),
	SCardinfo(NULL),
	mPopDlgInfo(NULL),
	mDownload(NULL),
	mMemory(NULL),
	m_bSilentMode(1),
	ThreadFlag(MYQ_NON),
	pThread(NULL),
	bCallDeviceCount(FALSE),
	bFindMyQ(TRUE),
	bDeviceMessage(FALSE),
	DeviceFindCount(DEVICEC_MAXCOUNT),
	threadEvent(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osv); 
	CStaticGDI::OSversion=osv.dwMajorVersion == 6 ? "VISTA":osv.dwMajorVersion == 5?"XP":"";
	_SFILE::logfile("OS는=>%s",CStaticGDI::OSversion);
}

void CTrayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTrayDlg, CDialog)
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_DEVICECHANGE() 
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_TRAYICON_MSG, TrayIconMsg)
	ON_COMMAND(ID_MENU_END, OnMenuEnd)
	ON_WM_WINDOWPOSCHANGING()
//	ON_MESSAGE(WM_USER_MEDIACHANGED, OnMediaChanged)
END_MESSAGE_MAP()


// CTrayDlg 메시지 처리기
BOOL CTrayDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	m_hMutex = CreateMutex(NULL, FALSE, "PokoTray"); //do early
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnCancel();
		return FALSE; 
	}
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.
	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	CreateRun();
	
	_MFILE::RegisterForDeviceNotifications(m_hWnd);
	mInf=new CInfFileReg();
	if(mInf)
	{
		mInf->init();
		initClassItem();
		if(Security_LoadExePlug())
		{
			SendMessage(WM_CLOSE);		return TRUE;
		}
		SetThread();
		threadEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		SetTrayIcon(NIM_ADD,IDR_MAINFRAME,TRAYICON_TIP);
		CStaticGDI::pMainWnd=this;
	}
	mIni=new CBIniFile(MYQ_INIFILE);
	bCallDeviceCount=TRUE;
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}
//--------------------------------------------------------------
//|
//|Poko.exe Run등록하는 함수 (프로그램 시작시 자동 시작)
//|
//---------------------------------------------------------------
void CTrayDlg::CreateRun()
{
	char pBuffer[128] = "c:\\Program Files\\AnyQuitous\\PokoUSB\\Poko.exe";
	_MFILE::CreateRegRun("PokoUSB", pBuffer);
}
void CTrayDlg::initClassItem()
{
	SCardinfo=new CSmartCardInfo;
	if(SCardinfo)
		SCardinfo->init();
	mPopDlgInfo=new CDlgControl;
	if(mPopDlgInfo)
		mPopDlgInfo->init();
	mDownload = new CDownload;
	if(mDownload)
		mDownload->init();
	mMemory = new CUDLLControl;
	if(mMemory)
		mMemory->CreateUSB_UDLL();
}
void CTrayDlg::DeleteClassItem()
{
	if(SCardinfo)
	{
		delete SCardinfo; SCardinfo=NULL;
	}
	if(mPopDlgInfo)
	{
		delete mPopDlgInfo; mPopDlgInfo=NULL;
	}
	if(mDownload)
	{
		delete mDownload; mDownload=NULL;
	}
	if(mMemory)
	{
		delete mMemory; mMemory=NULL;
	}
	if(mIni)
	{
		delete mIni; mIni=NULL;
	}
	if(mInf)
	{
		delete mInf; mInf=NULL;
	}
}
// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CTrayDlg::initMainItem()
{
	CenterWindow();
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CTrayDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}
//--------------------------------------------------------------
//|
//|트라이 아이콘 등록
//|
//---------------------------------------------------------------
void CTrayDlg::SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip)
{
	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);
	if(strTooltip.GetLength())
	{
		_tcscpy(nid.szTip,strTooltip.GetBuffer(0));
		strTooltip.ReleaseBuffer();
	}
	switch(nTrayFlag)
	{
	case NIM_ADD: nid.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;
		break;
	case NIM_DELETE: nid.uFlags = 0;
		break;
	case NIM_MODIFY: nid.uFlags = NIF_TIP|NIF_ICON;
		break;
	}
	nid.hWnd = this->m_hWnd; // 메인 윈도우 핸들
	nid.uID = uTrayIconResource;  // 아이콘 리소스 ID
	nid.uCallbackMessage = WM_TRAYICON_MSG; // 콜백메시지 설정
	if(nTrayFlag!=NIM_DELETE)
	{
		nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP; // 플래그 설정
		nid.hIcon = LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(uTrayIconResource)); // 아이콘 로드	
	}
	else
		nid.uFlags = 0;
	Shell_NotifyIcon(nTrayFlag, &nid);
	m_bIsTrayIcon = TRUE;
	
}
//--------------------------------------------------------------
//|
//|WM_TRAYICON_MS 메세지를 받으면 구동 부분
//|
//---------------------------------------------------------------
LRESULT CTrayDlg::TrayIconMsg(WPARAM wParam, LPARAM lParam)
{
	// 등록된 TrayIcon 클릭하면 Show....
	if(lParam == WM_LBUTTONDBLCLK)
	{
		if(SCardinfo)
		{
			if(SCardinfo->bSCardConnect)
			{
				ShowHideWndSet(MAINWIN_SHOW);
			}
		}
	}
	else if(lParam == WM_RBUTTONUP)
	{
		CMenu popup;
		CMenu *MyMenu;
		CPoint pos;
		GetCursorPos(&pos);
		popup.LoadMenu(IDR_MENU_TRYICON);
		MyMenu=popup.GetSubMenu(0);    //'1'로 하면 두번째 메뉴가 나타난다.
		SetForegroundWindow();
		MyMenu->TrackPopupMenu( TPM_LEFTALIGN | TPM_RIGHTBUTTON, pos.x, pos.y, this );
		PostMessage(WM_NULL,0,0);
		SetForegroundWindow();
	}
	return S_OK;
}


void CTrayDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	StopDevFind();
	if(m_bIsTrayIcon) // 현재 트레이 아이콘으로 설정되었는지 확인	
	{
		SetTrayIcon(NIM_DELETE,IDR_MAINFRAME,TRAYICON_TIP);
		m_bIsTrayIcon = FALSE;
	}
	DeleteClassItem();
	if(m_hMutex)
	{ 
		ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	DlgClose();
	CDialog::OnClose();
}
BOOL CTrayDlg::SetThread()
{
	pThread=NULL;
	pThread = AfxBeginThread(ThreadProc,(PVOID)this);
	if(pThread)
	{
		pThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	return FALSE;
}
UINT CTrayDlg::ThreadProc(LPVOID param)
{
	CTrayDlg* d=(CTrayDlg*)param;
	BOOL loop=TRUE;
	HANDLE Event=CreateEvent(NULL, FALSE, FALSE, NULL);
	_SFILE::logfile("스래드 생성");
	while(TRUE)
	{
		MSG msg;
		BOOL res=PeekMessage(&msg,NULL, 0,0,PM_REMOVE);
		if(res)
		{
			if(msg.message==WM_MYTHREADCLOSE)
			{
				break;
			}
		}
		else
		{
			DWORD delay = (d->ThreadFlag==MYQ_NON)?DEVICECALL_TIME:0;
			WaitForSingleObject(d->threadEvent,MAINTHREAD_DELAYTIME+delay);
			d->ThreadLoop();
		}
	}
	CloseHandle(d->threadEvent); d->threadEvent=NULL;
	return 0;
}
void CTrayDlg::ThreadFindding()
{
	if(bFindMyQ==FALSE)
		bFindMyQ=TRUE;
	if(bCallDeviceCount)
	{
		if(DeviceFindCount)
		{
			if(_MFILE::_tmain(MYQ_AQ20ADEVICE_NAME)||FindEMVDriver())
			{
				_SFILE::logfile("MyQ.exe없을때=>");
				SendMessage(WM_DEVICECHANGE,DBT_DEVICEARRIVAL);
				DeviceFindCount--;
			}
		}
	}
}
void CTrayDlg::ThreadFindding_ini()
{
	if(bFindMyQ)
		bFindMyQ=FALSE;
	if(bCallDeviceCount)
	{
		if(DeviceFindCount)
		{
			if(mIni->ini_WidgetActiveWindow())
			{
				if(atoi(CBIniFile::getpath)<WIDGETPLUGPATITION)
				{
					_SFILE::logfile("MyQ.exe있을 때=>");
					bDeviceMessage = TRUE;
					SendMessage(WM_DEVICECHANGE,DBT_DEVICEARRIVAL);
					DeviceFindCount--;
				}
			}
		}
	}
}
BOOL CTrayDlg::FindEMVDriver()
{
	if(CStaticGDI::OSversion=="VISTA")
	{
		if(_MFILE::_tmain(MYQ_EMVDEVICE_VISTANAME))
			return TRUE;
	}
	else if(CStaticGDI::OSversion=="XP")
	{
		if(_MFILE::_tmain(MYQ_EMVDEVICE_XPNAME))
			return TRUE;
	}
	return FALSE;
}
int maini=0;
BOOL CTrayDlg::ThreadLoop()
{
	switch(ThreadFlag)
	{
	case MYQ_NON:
		{
			ThreadFindding();	
		}
		break;
	case MYQ_MAIN:	
		{
			if(maini)
			{
				_SFILE::logfile("메인루프"); maini=0;
			}
			//AllstepLoop();
		}break;
	case MYQ_DOWNLOAD: 
		{
			if(_MFILE::ActiveExe("Setup.exe",TRUE))
				ThreadFlag=MYQ_CLOSE; 
		}
		break;
	case MYQ_CLOSE:
		{
			if(_MFILE::ActiveExe("Update.exe"))
			{
				PostMessage(WM_CLOSE);		Sleep(5);
			}
		}
		break;
	}
	return TRUE;
}

BOOL CTrayDlg::StopDevFind()
{
	if(pThread)
	{
		pThread->PostThreadMessage(WM_MYTHREADCLOSE,0,0);
		WaitForSingleObject(pThread->m_hThread, INFINITE); 
		delete pThread; pThread = NULL;
	}
	return 0;
}
void CTrayDlg::AllstepLoop(void)
{
	if(mDownload)
		mDownload->stepLoop(MAINTHREAD_DELAYTIME);
	if(mMemory)
		mMemory->stepLoop(MAINTHREAD_DELAYTIME);
	if(mPopDlgInfo)
		mPopDlgInfo->stepLoop(MAINTHREAD_DELAYTIME);
}

void CTrayDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	StopDevFind();
	if(m_bIsTrayIcon) // 현재 트레이 아이콘으로 설정되었는지 확인	
	{
		SetTrayIcon(NIM_DELETE,IDR_MAINFRAME,TRAYICON_TIP);
		m_bIsTrayIcon = FALSE;
	}
	if(m_hMutex)
	{ 
		ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	DeleteClassItem();
}

void CTrayDlg::OnMenuEnd()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	SendMessage(WM_CLOSE);
}

//--------------------------------------------------------------
//|
//|장치가 있을때 로드 되는 함수
//|
//---------------------------------------------------------------
EACTIVEWINDOW CTrayDlg::SmartCardConnectAndDownLoad()
{
	if(CStaticGDI::hUse)
	{
		FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
	}
	if(mMemory)
	{
		if(mMemory->init())
		{
			//return eMomoryActive;
		}
	}
	if(SCardinfo)
	{
		EAPPLICATION e= SCardinfo->initSmartCard();
		if(e!=eNon)
		{
			bCallDeviceCount=FALSE;
		}
		if(e==ePlug)
		{
			_SFILE::logfile("스마트카드 Plug타입 찾았음");
			if(mMemory)
				mMemory->SetKillMemoryWindow();
			if(mMemory->SectorCDROM()&&(mInf->inf_GetCooperVersion(SCardinfo->cooper)==""))
			{
				PostMessage(WM_CLOSE);
				return eCdRomActive;
			}
			//dll이 있든 없든 
			if(mDownload&&(mInf->Resist_GetDownloadComplet()==FALSE))
			{
				if(mDownload->DownLoadStart())
				{
					if(mDownload->DownLoad())
					{
						ThreadFlag=MYQ_DOWNLOAD;	
						mInf->Resist_SettingString("DownLoadComplet","TRUE");
						return eDownloadActive;
					}
				}
			}
			if(SCardinfo->ActiveExe())
			{
				PostMessage(WM_CLOSE);
				return ePlugActive;
			}
			else
			{

				_SFILE::logfile("plug exe파일를 찾지 못했습니다");
			}
			return ePlugActive;
		}
	}
	return eNonActive;
}
//--------------------------------------------------------------
//|
//|보안설정 상태에서 재부팅 했을때
//|
//---------------------------------------------------------------
BOOL CTrayDlg::Security_LoadExePlug()
{
	if(mInf->Resist_SecurityActive())
	{
		CString Plugexe=mInf->Resist_GetString("Cooper")+AnyQExeName;
		if(_MFILE::ActiveExe(Plugexe))
		{
			//exe 실행
			return TRUE;
		}
	}
	return FALSE;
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
			_SFILE::logfile("<--------------------------------------->");
			_SFILE::logfile("USB장치장착");
			//if(bFindMyQ||bDeviceMessage)
			//{
				bDeviceMessage=FALSE;
				if(SmartCardConnectAndDownLoad()==eWidgetActive)
				{
					_SFILE::logfile("Widget코드다...");
				}
			//}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			_SFILE::logfile("USB장치제거");
			if(bCallDeviceCount==FALSE)
			{
				if(mMemory)
				{
					mMemory->SelectDrive_Memory();
				}
				if(SCardinfo)
				{
					if(SCardinfo->AQCardLoadInfo(FALSE)==FALSE)
					{
						_SFILE::logfile("USB장치제거되어 dll 해제, 하이드 된다");
						bCallDeviceCount=TRUE; DeviceFindCount=DEVICEC_MAXCOUNT;
					}
				}
			}
		}
		break; 
	}	
	return TRUE;
}
//--------------------------------------------------------------
//|
//|윈도우가 보이고 안보이고를 결정하는 플래그 설정 부분
//|
//---------------------------------------------------------------
void CTrayDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialog::OnWindowPosChanging(lpwndpos);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}
//--------------------------------------------------------------
//|
//|SHOW, HIDE
//|
//---------------------------------------------------------------
void CTrayDlg::ShowHideWndSet(int flag)
{
	switch(flag)
	{
	case MAINWIN_HIDE: ThreadFlag=MYQ_NON; m_bSilentMode=TRUE;	ShowWindow(SW_HIDE); DlgClose();
		break;
	case MAINWIN_SHOW: ThreadFlag=MYQ_MAIN; m_bSilentMode=FALSE;	ShowWindow(SW_SHOW); SetEvent(threadEvent);
		break;
	case MAINWIN_NONHIDE: m_bSilentMode=FALSE; CStaticGDI::WindowHide(); ShowWindow(SW_SHOW);
		break;
	}
}
//--------------------------------------------------------------
//|
//|윈도우 창을 모두 HIDE시킨다(메인 윈도우 제외)
//|
//---------------------------------------------------------------
void CTrayDlg::DlgClose()
{
	if(mPopDlgInfo)
		mPopDlgInfo->DlgClose();
	if(mDownload)
		mDownload->DlgClose();
}
//--------------------------------------------------------------
//|
//|Plug의 실행 파일이 존재하는 가를 알기 위한 함수
//|
//---------------------------------------------------------------
BOOL CTrayDlg::installPlug(CString strPlugExe)
{
	CString CooperExe = MYQ_PLUGROOT+strPlugExe;
	if(_MFILE::ActiveExe(CooperExe))
	{
		return TRUE;
	}
	MessageBox("사용하려는 이미지dll을 못찾았습니다");
	return FALSE;
}
BOOL CTrayDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	return CDialog::PreTranslateMessage(pMsg);
}