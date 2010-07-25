// MyQWidgetDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include <Dbt.h>
#include "MyQWidget.h"
#include "SmartCard/SmartCardInfo.h"
#include "PopupDlg/DlgControl.h"
#include "Download/Download.h"
#include "Memory/UDLLControl.h"
#include "Server/Server.h"
#include "Pipe/PipeServer.h"
#include "MyQWidgetDlg.h"
#include <CommCtrl.h>
#include "Encryption/Crypt.h"
#include "database/AccessDatabase.h"
#include "popupDlg/SecurityWindowDlg.h"
#include "TrayOptionDlg.h"
#include ".\myqwidgetdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define  TRAYICON_TIP "MYQ위젯"
#define  DEVICECALL_TIME      1500
#define  DEVICEC_MAXCOUNT      5

// CMyQWidgetDlg 대화 상자
CMyQWidgetDlg::CMyQWidgetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMyQWidgetDlg::IDD, pParent),
	m_hMutex(NULL),
	m_bIsTrayIcon(0),
	MaskType(0),
	SCardinfo(NULL),
	mPopDlgInfo(NULL),
	mDownload(NULL),
	mMemory(NULL),
	m_bSilentMode(TRUE),
	ThreadFlag(MYQ_NON),
	pThread(NULL),
	mIni(NULL),
	bCallDevice(FALSE),
	DeviceFindCount(DEVICEC_MAXCOUNT),
	threadEvent(NULL),
	MainEvent(NULL),
	bMainHomeLink(FALSE),
	mServer(NULL),
	mPipeServer(NULL),
	ActiveWindow(eNonActive)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
//	ulSHChangeNotifyRegister = NULL;
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osv); 
	CStaticGDI::OSversion=osv.dwMajorVersion == 6 ? "VISTA":osv.dwMajorVersion == 5?"XP":"";
	_SFILE::logfile("11006_%d",osv.dwMajorVersion);
}

void CMyQWidgetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCST_MAINANIMATION, m_staticAni);
	DDX_Control(pDX, IDCST_BUTANI_1, mBut_One);
	DDX_Control(pDX, IDCST_BUTANI_2, mBut_Tow);
	DDX_Control(pDX, IDCST_BUTANI_3, mBut_Three);
	DDX_Control(pDX, IDCST_BUTANI_4, mBut_four);
	DDX_Control(pDX, IDCST_BUTANI_5, mBut_Five);
	DDX_Control(pDX, IDC_BUTHIDE, mButHide);
}

BEGIN_MESSAGE_MAP(CMyQWidgetDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_DEVICECHANGE() 
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_WM_CLOSE()
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()
	ON_MESSAGE(WM_TRAYICON_MSG, TrayIconMsg)
	ON_COMMAND(ID_MENU_OPEN, OnMenuOpen)
	ON_COMMAND(ID_MENU_END, OnMenuEnd)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BUTHIDE, OnBnClickedButhide)
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_ACTIVATEAPP()
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
//	ON_MESSAGE(WM_USER_MEDIACHANGED, OnMediaChanged)
	ON_COMMAND(ID_MENU_OPTION, OnMenuOption)
END_MESSAGE_MAP()

// CMyQWidgetDlg 메시지 처리기
BOOL CMyQWidgetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	m_hMutex = CreateMutex(NULL, FALSE, "MyQ"); //do early
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnCancel();
		_SFILE::logfile("11004");
		return FALSE; 
	}
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.
	// TODO: 여기에 추가 초기화 작업을 추가합니다.
#ifndef _DEBUG
	CreateRun();
#endif
	_DEVCE::RegisterForDeviceNotifications(m_hWnd);
	mIni=new CBIniFile(MYQ_INIFILE);
//	_CrtSetBreakAlloc(173);
	if(mIni)
	{
		mIni->initsetting();
		initClassItem();
		threadEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		MainEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		SetEvent(MainEvent);
		SetThread();
		CStaticGDI::pMainWnd=this;
		//컴퓨터보안설정 상태 파악해서 작동한다
		Security_LoadDllWidget();
	}
	else
	{
		_SFILE::logfile("11002");
	}
	bCallDevice=TRUE;
	SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
	CString regdat;
	regdat = AfxGetApp()->GetProfileString("Widget","TopMost");
	if(regdat.GetLength()==0)
	{
		AfxGetApp()->WriteProfileString("Widget","TopMost", "TRUE");
	}
	if(regdat.Compare("TRUE")==0)
	{
		ShowHideWndSet(MAINWIN_TOMOSTHIDE);
	}
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}
//--------------------------------------------------------------
//|
//|MyQ.exe Run등록하는 함수 (프로그램 시작시 자동 시작)
//|
//---------------------------------------------------------------
void CMyQWidgetDlg::CreateRun()
{
	char pBuffer[128] = "C:\\Program Files\\AnyMyQWidget\\MyQ.exe";
	_REGCL::CreateRegRun("MyQRun", pBuffer);
}
void CMyQWidgetDlg::initClassItem()
{
	SCardinfo=new CSmartCardInfo;
	if(SCardinfo)
		SCardinfo->init();
	mPopDlgInfo=new CDlgControl;
	if(mPopDlgInfo)
		mPopDlgInfo->init();
	mMemory = new CUDLLControl;
	if(mMemory)
		mMemory->CreateUSB_UDLL();
	mServer = new CServer;
	if(mServer)
		mServer->init();
	mPipeServer = new CPipeServer;
	if(mPipeServer)
		mPipeServer->init();
}
void CMyQWidgetDlg::VistaMessageAdd()
{
	UINT uMsgs[2] = {WM_DEVICECHANGE,NULL};
	_PROC::AddMessageFilter(uMsgs,1);
}
void CMyQWidgetDlg::DeleteClassItem()
{
	if(SCardinfo)
	{
		delete SCardinfo; SCardinfo=NULL;
	}
	if(mPopDlgInfo)
	{
		delete mPopDlgInfo; mPopDlgInfo=NULL;
	}
	if(mMemory)
	{
		delete mMemory; mMemory=NULL;
	}
	if(mIni)
	{
		delete mIni; mIni=NULL;
	}
	if(mServer)
	{
		delete mServer; mServer=NULL;
	}
	if(mPipeServer)
	{
		delete mPipeServer; mPipeServer=NULL;
	}
}
// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

BOOL CMyQWidgetDlg::initDllOfMask(LPCTSTR dll)
{
	if(mPopDlgInfo)
		mPopDlgInfo->reinit();
	if(CStaticGDI::hUse)
	{
		FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
	}
	TCHAR LoadDll[MAX_PATH]={0};
	sprintf(LoadDll,"%s%s",MYQ_ROOT,dll);
	CStaticGDI::hUse  = LoadLibrary(LoadDll);
	if(CStaticGDI::hUse)
	{
		//ini파일에 스마트카드가 들어왔을때 dll이 로드 된 상태에서 등록을 해야한다
		CString version;
		version.LoadString(CStaticGDI::hUse,IDS_VERSION);
		mIni->SetSettingCooperVersion(SCardinfo->cooper,version);
		CString WidgetPosString="";
		WidgetPosString.LoadString(CStaticGDI::hUse,IDS_WIDGETPOS_MAIN);
		WidgetPos.clear();
		if(WidgetPosString.GetLength())
		{
			_STRING::Tokenize((LPSTR)(LPCTSTR)WidgetPosString, WidgetPos);
		}
		initMainItem();
		if(SettingMask(IDR_WINMASK_2))
		{
			CString teskbar;
			teskbar.LoadString(CStaticGDI::hUse,IDS_STRING_1);
			SetWindowText(teskbar);
			MainLink();
			return TRUE;
		}
	}
	_SFILE::logfile("11003");
	return FALSE;
}
BOOL CMyQWidgetDlg::SettingMask(DWORD mask)
{
	MaskType=mask;
	CImage Image;
	CBitmap mpMask;
	if(CStaticGDI::ImageLoad(CStaticGDI::hUse,mask,"IMAGE",Image))
	{
		if(!Image.IsNull())
		{
			mpMask.Attach(HBITMAP(Image));
			COLORREF TansColor1=RGB(254,254,254);
			COLORREF TansColor2=RGB(1,1,1);
			CStaticGDI::SetShapeBitmap(m_hWnd,mpMask,TansColor1,TansColor2,TRUE,TRUE);
			mpMask.Detach();
			Image.Destroy();
			return TRUE;
		}
	}
	_SFILE::logfile("11005");
	return FALSE;
}
void CMyQWidgetDlg::initMainItem()
{
	m_staticAni.init(MAINClicked,this,IDR_ANYMAIN_1,16,IDS_MAINUI,IDS_TOOLTIP_MAIN,50,TRUE);
	mButHide.LoadPNG(this,IDR_MAINBUT0_1,IDS_MAINBUT_0,IDS_TOOLTIP_0);
	mBut_One.init(ONEClicked,this, IDR_MAINBUT1_1,4,IDS_MAINBUT_1,IDS_TOOLTIP_1,150);
	mBut_Tow.init(TWOClicked,this, IDR_MAINBUT2_1,4,IDS_MAINBUT_2,IDS_TOOLTIP_2,150);
	mBut_Three.init(THREEClicked, this, IDR_MAINBUT3_1,4,IDS_MAINBUT_3,IDS_TOOLTIP_3,150);
	mBut_four.init(FOURClicked, this, IDR_MAINBUT4_1,4,IDS_MAINBUT_4,IDS_TOOLTIP_4,150);
	mBut_Five.init(FIVEClicked,this, IDR_MAINBUT5_1,4,IDS_MAINBUT_5,IDS_TOOLTIP_5,150);
}
void CMyQWidgetDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CPaintDC dc(this);
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CMyQWidgetDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}
//--------------------------------------------------------------
//|
//|트라이 아이콘 등록
//|
//---------------------------------------------------------------
void CMyQWidgetDlg::SetTrayIcon(int nTrayFlag, UINT uTrayIconResource, CString strTooltip)
{
	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);

	switch(nTrayFlag)
	{
	case NIM_ADD:
		{
			if(m_bIsTrayIcon == TRUE)
				return;
			nid.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;
		}break;
	case NIM_DELETE:
		{
			if(m_bIsTrayIcon == FALSE)
				return;
			nid.uFlags = 0;
		}break;
	case NIM_MODIFY:
		{
			nid.uFlags = NIF_TIP|NIF_ICON;
		}break;
	}
	CString Tray;
	Tray.LoadString(CStaticGDI::hUse,IDS_ICON_TRAY);
	if(Tray.GetLength())
	{
		_tcscpy(nid.szTip,Tray.GetBuffer(0));
		Tray.ReleaseBuffer();
	}
	else if(strTooltip.GetLength())
	{
		_tcscpy(nid.szTip,strTooltip.GetBuffer(0));
		strTooltip.ReleaseBuffer();
	}
	nid.hWnd = this->m_hWnd; // 메인 윈도우 핸들
	nid.uID = uTrayIconResource;  // 아이콘 리소스 ID
	nid.uCallbackMessage = WM_TRAYICON_MSG; // 콜백메시지 설정
	if(nTrayFlag!=NIM_DELETE)
	{
		nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP; // 플래그 설정
		if(Tray.GetLength())
		{
			nid.hIcon = LoadIcon(CStaticGDI::hUse,MAKEINTRESOURCE(uTrayIconResource)); // 아이콘 로드
		}
		else
			nid.hIcon = LoadIcon(AfxGetInstanceHandle(),MAKEINTRESOURCE(uTrayIconResource)); // 아이콘 로드	
	}
	else
		nid.uFlags = 0; 
	Shell_NotifyIcon(nTrayFlag, &nid);
	if(nTrayFlag==NIM_ADD)
		m_bIsTrayIcon = TRUE;
	else if(nTrayFlag==NIM_DELETE)
		m_bIsTrayIcon = FALSE;
	
}
//--------------------------------------------------------------
//|
//|WM_TRAYICON_MS 메세지를 받으면 구동 부분
//|
//---------------------------------------------------------------
LRESULT CMyQWidgetDlg::TrayIconMsg(WPARAM wParam, LPARAM lParam)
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
		MyMenu->TrackPopupMenu( TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON, pos.x, pos.y, this );
		PostMessage(WM_NULL,0,0);
		SetForegroundWindow();
	}
	return S_OK;
}
HBRUSH CMyQWidgetDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	mBut_One.stepLoop(0);
	mBut_Tow.stepLoop(0);
	mBut_Three.stepLoop(0);
	mBut_four.stepLoop(0);
	mBut_Five.stepLoop(0);
	m_staticAni.stepLoop(0);
	pDC->SetBkMode(TRANSPARENT); 
	return (HBRUSH)GetStockObject(NULL_BRUSH); 
	return hbr;
}

void CMyQWidgetDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CPoint temp(point);
	ClientToScreen(&temp);
	//if(m_staticAni.HTCClient(temp))
	PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

void CMyQWidgetDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(CStaticGDI::hUse)
	{
		FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
	}
	DeleteClassItem();
	if(m_hMutex)
	{ 
		ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	DlgClose();
	SetEvent(MainEvent);
	StopDevFind();
	CDialog::OnClose();
}

BOOL CMyQWidgetDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	pDC->SetBkMode(TRANSPARENT);
	return FALSE;
	return CDialog::OnEraseBkgnd(pDC);
}

/*
void CMyQWidgetDlg::DrawAlphaTransParentBitmap(CDC* pDC,CDC* pcDC, int x, int y, COLORREF transColor,BYTE Alpha)
{
	CBitmap bitmap;
	bitmap.Attach((HBITMAP)Image);
	BITMAP bm;
	bitmap.GetBitmap(&bm);
	COLORREF back, src;
	BYTE srcR, srcG, srcB, dstR, dstG, dstB;
	CFastPixel dcFast(pDC);
	CFastPixel dcMemFast(pcDC);
	for(int i=0 ; i < bm.bmHeight; i++)
	{
		for (int j=0; j < bm.bmWidth; j++)
		{
			src = dcMemFast.GetPixel(j+x , i+y);
			if(src == transColor) continue;
			back = dcFast.GetPixel(j, i);
			// 다음 코드는 알파값을 적용하는 코드입니다 각각 R,G,B 에 적용합니다.
			// 150 값을 적절이 수정하여 알파값을 적용하면 됩니다.
			srcR = GetRValue(src);
			dstR = GetRValue(back);
			dstR = (BYTE)(((srcR-dstR)*Alpha+(dstR<<8))>>8);
			srcG = GetGValue(src);
			dstG = GetGValue(back);
			dstG = (BYTE)(((srcG-dstG)*Alpha+(dstG<<8))>>8);
			srcB = GetBValue(src);
			dstB = GetBValue(back);
			dstB = (BYTE)(((srcB-dstB)*Alpha+(dstB<<8))>>8);
			SetPixelV(pDC->m_hDC,j, i, RGB(dstR,dstG,dstB));
		}
	}
	bitmap.Detach();
}
*/
BOOL CMyQWidgetDlg::SetThread()
{
	pThread=NULL;
	pThread = AfxBeginThread(ThreadProc,(PVOID)this);
	if(pThread)
	{
		pThread->m_bAutoDelete = FALSE;
		return TRUE;
	}
	_SFILE::logfile("11001");
	return FALSE;
}
UINT CMyQWidgetDlg::ThreadProc(LPVOID param)
{
	CMyQWidgetDlg* d=(CMyQWidgetDlg*)param;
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
	return TRUE;
}
void CMyQWidgetDlg::ThreadFindding()
{
	if(DeviceFindCount)
	{
		if(_DEVCE::_tmain(MYQ_AQ20ADEVICE_NAME)||FindEMVDriver())
		{
			DeviceFindCount--;
			AfxGetApp()->PostThreadMessage(WM_USER_DEVICECALL,0,0);
		}
	}
}
BOOL CMyQWidgetDlg::FindEMVDriver()
{
	if(CStaticGDI::OSversion=="VISTA")
	{
		if(_DEVCE::_tmain(MYQ_EMVDEVICE_VISTANAME))
			return TRUE;
	}
	else if(CStaticGDI::OSversion=="XP")
	{
		if(_DEVCE::_tmain(MYQ_EMVDEVICE_XPNAME))
			return TRUE;
	}
	return FALSE;
}
int maini=0;
BOOL CMyQWidgetDlg::ThreadLoop()
{
	switch(ThreadFlag)
	{
	case MYQ_NON:
		{
			ThreadFindding();	 maini=1;	
		}break;
	case MYQ_MAIN:	
		{
			if(maini)
			{
				maini=0;
				DeviceFindCount=DEVICEC_MAXCOUNT;
			}
			AllstepLoop();
		}break;
	case MYQ_DOWNLOAD: 
		{
			if(_RUN::ActiveExe("Setup.exe"))
			{
				AfxGetApp()->PostThreadMessage(WM_USER_CLOSE,0,0);
			}
		}
		break;
	}
	return TRUE;
}

BOOL CMyQWidgetDlg::StopDevFind()
{
	if(pThread)
	{
		pThread->PostThreadMessage(WM_MYTHREADCLOSE,0,0);
		WaitForSingleObject(pThread->m_hThread, INFINITE); 
		delete pThread; pThread = NULL;
	}
	return 0;
}
void CMyQWidgetDlg::AllstepLoop(void)
{
	mBut_One.stepLoop(MAINTHREAD_DELAYTIME);
	mBut_Tow.stepLoop(MAINTHREAD_DELAYTIME);
	mBut_Three.stepLoop(MAINTHREAD_DELAYTIME);
	mBut_four.stepLoop(MAINTHREAD_DELAYTIME);
	mBut_Five.stepLoop(MAINTHREAD_DELAYTIME);
	m_staticAni.stepLoop(MAINTHREAD_DELAYTIME);
	if(mDownload)
		mDownload->stepLoop(MAINTHREAD_DELAYTIME);
	if(mMemory)
		mMemory->stepLoop(MAINTHREAD_DELAYTIME);
	if(mPopDlgInfo)
		mPopDlgInfo->stepLoop(MAINTHREAD_DELAYTIME);
}
/*
void CMyQWidgetDlg::AllDraw(void)
{
	mButHide.InvalidateRect(NULL);
	mBut_One.Draw();
	mBut_Tow.Draw();
	mBut_Three.Draw();
	mBut_four.Draw();
	mBut_Five.Draw();
	m_staticAni.Draw();
	if(mDownload)
		mDownload->Draw();
}*/
void CMyQWidgetDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(CStaticGDI::hUse)
	{
		FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
	}
	if(m_hMutex)
	{ 
		ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
	}
	StopDevFind();
	DeleteClassItem();
}

void CMyQWidgetDlg::OnMenuOpen()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	if(SCardinfo)
	{
		if(SCardinfo->bSCardConnect)
		{
			ShowHideWndSet(MAINWIN_SHOW);
		}
	}
}
void CMyQWidgetDlg::OnMenuOption()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CTrayOptionDlg dlg;
	dlg.DoModal();
}
void CMyQWidgetDlg::OnMenuEnd()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	//AfxGetApp()->PostThreadMessage(WM_USER_CLOSE,0,0);
	ShowHideWndSet(MAINWIN_HIDE);
}

void CMyQWidgetDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	
	CDialog::OnLButtonDown(nFlags, point);
}
void CMyQWidgetDlg::ActiveMask1()
{
	bMainHomeLink=TRUE;
	if(mPopDlgInfo)
		mPopDlgInfo->DlgClose();
	if(MaskType==IDR_WINMASK_2)
	{
		CString MaskException;
		MaskException.LoadString(CStaticGDI::hUse,IDS_WINMASK_EXCEPTION);
		if(MaskException.GetLength())
		{
			if(MaskException.Compare("TRUE")==0)
			{
				SettingMask(IDR_WINMASK_3);
			}
			else if(CStaticGDI::bMemoryType)
			{
				SettingMask(IDR_WINMASK_3);
			}
			else
			{
				SettingMask(IDR_WINMASK_1);
			}
		}
		else
		{
			if(CStaticGDI::bMemoryType)
			{
				SettingMask(IDR_WINMASK_3);
			}
			else
			{
				SettingMask(IDR_WINMASK_1);
			}
		}
		bMainHomeLink=FALSE;
	}
}
void CMyQWidgetDlg::OnBnClickedButhide()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ShowHideWndSet(MAINWIN_HIDE);
}
//--------------------------------------------------------------
//|
//|CDROM이고 Settting에 정보가 없을 때
//|
//---------------------------------------------------------------
BOOL CMyQWidgetDlg::cdromPluscooperversionnot(CString cooper)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR p[MAX_PATH];
	wsprintf(p,"%s\\%s%s","AnyMyQWidget",cooper,"MyQDll.dll");
	if((mMemory->SectorCDROM()||(SCardinfo->kind=="0003"))&&(_SFILE::FindProgramFile(p)==FALSE))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|장치가 있을때 로드 되는 함수
//|
//---------------------------------------------------------------
EACTIVEWINDOW CMyQWidgetDlg::SmartCardConnectAndDownLoad()
{
	WaitForSingleObject(MainEvent,INFINITE);
	if(CStaticGDI::hUse)
	{
		FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
	}
	if(SCardinfo)
	{
		EAPPLICATION e= SCardinfo->initSmartCard();
		if(e!=eNon)
		{
			bCallDevice=FALSE;
		}
		if(e==eWidget)
		{
			DeviceFindCount=0;
			if(mMemory)
				mMemory->SetKillMemoryWindow();
			BOOL bcdrom = cdromPluscooperversionnot(SCardinfo->cooper);
			if(bcdrom)
			{
				AfxGetApp()->PostThreadMessage(WM_USER_CLOSE,0,0);
				return eCdRomActive;
			}
			//dll이 있든 없든 
			if((mIni->GetDownloadComplet()==FALSE)&&(bcdrom==FALSE))
			{
				mDownload = new CDownload;
				if(mDownload)
				{
					if(mDownload->DownLoadStart())
					{
						if(mDownload->DownLoad())
						{
							ThreadFlag=MYQ_DOWNLOAD;	
							mIni->SetDownloadComplet("TRUE");
						}
					}
					delete mDownload; mDownload=NULL;
					if(ThreadFlag==MYQ_DOWNLOAD)
						return eDownloadActive;
				}
			}
			if(SCardinfo->GetFindDll())
			{
				if(initDllOfMask(SCardinfo->cooperdll))
				{
					ShowHideWndSet(MAINWIN_SHOW);
					mIni->ini_Activecooperupdate(SCardinfo->cooper);
					ActiveWindow = eWidgetActive;
					return ActiveWindow;
				}
			}
		}
		else if(e==ePlug)
		{
			DeviceFindCount=0;
			ActiveWindow = ePlugActive;
			return ActiveWindow;
		}
	}
	SetEvent(MainEvent);
	return eNonActive;
}

//--------------------------------------------------------------
//|
//|보안설정 상태에서 재부팅 했을때
//|
//---------------------------------------------------------------

BOOL CMyQWidgetDlg::Security_LoadDllWidget()
{
	CString cooper;
	if(mIni->ini_GetSecrityActive())
	{
		cooper = mIni->ini_GetSecuritycooper();
		CString imageDll=cooper+AnyQDllName;
		if(installWidget(imageDll))
		{
			if(initDllOfMask(imageDll))
			{
				CString str;
				str.LoadString(CStaticGDI::hUse,IDS_STRING_SAMPLE);
				if(str.Compare("보안해제")==0)
				{
					CBIniFile::ini->Ini_securitysetting("FALSE","","");
					CDlgControl::pDlgCon->swindowdlg->bEnableDlg=TRUE;
					CDlgControl::bLoginDlgHatkey=FALSE;
					CDlgControl::pDlgCon->LoginDlg_Security(DLGLOGIN_SECURITY_ABSOLUT,NULL);					
				}
				else
				{
					ShowHideWndSet(MAINWIN_NONHIDE);
					if(mPopDlgInfo)
						mPopDlgInfo->SCardLoginChack(POPWINNAME_SECURITYWINDOW, NULL);
					return TRUE;
				}
			}
		}
		
	}
	else
	{
		mIni->Ini_securitysetting("FALSE","","");
	}
	_SFILE::logfile("15001");
	return FALSE;
}
//--------------------------------------------------------------
//|
//|보안설정을 해지 할때
//|
//---------------------------------------------------------------
BOOL CMyQWidgetDlg::Security_Absolute()
{
	if(SCardinfo)
	{
		if(SCardinfo->initSmartCard()==eWidget)
		{
			if(mMemory)
				mMemory->SetKillMemoryWindow();
			maini=1;
			if(mPopDlgInfo)
			{
				mPopDlgInfo->SCardLoginChack(POPWINNAME_SCARDLOGINS,NULL);
				return TRUE;
			}
		}
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|보안 해제시 이미지 Dll 다시로드 해서  엑티브 윈도우 한다
//|
//---------------------------------------------------------------
void CMyQWidgetDlg::Absolute_ActiveWindow(BOOL bLogin)
{
	if(bLogin)
	{
		if(SCardinfo->GetFindDll())
		{
			initDllOfMask(SCardinfo->cooperdll);
			ShowHideWndSet(MAINWIN_SHOW);
			mIni->ini_Activecooperupdate(SCardinfo->cooper);
		}
	}
	else
	{
		ShowHideWndSet(MAINWIN_HIDE);
	}
}
//--------------------------------------------------------------
//|
//|장치가 감지 함수  함수
//|
//---------------------------------------------------------------
BOOL CMyQWidgetDlg::SmartDeviceFind()
{
	if(mIni->ini_WidgetActiveWindow()==FALSE)
	{
		if(mIni->ini_GetSecrityActive())
		{
			_SFILE::logfile("15002");
			if(Security_Absolute()==FALSE)
			{
			}
		}
		else
		{
			if(SmartCardConnectAndDownLoad()==ePlugActive)
			{
				mIni->ini_Activecooperupdate(SCardinfo->cooper);
				_SFILE::logfile("16001");
			}
		}
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|장치가 들어오면 작동되는 함수
//|
//---------------------------------------------------------------
BOOL CMyQWidgetDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	pDBH = (PDEV_BROADCAST_HDR)(DWORD_PTR)dwData ; //lParam입니다.
 	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			if(mMemory)
			{
				if(CStaticGDI::bMemoryType==FALSE)
					CStaticGDI::bMemoryType=mMemory->IsMemory();
				if(CStaticGDI::bMemoryType)
					mMemory->initMemoryDevice();
			}
			if(DeviceFindCount)
			{
				AfxGetApp()->PostThreadMessage(WM_USER_DEVICECALL,0,0);
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				_SFILE::logfile("16002");
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			if(mMemory)
			{
				if(CStaticGDI::bMemoryType)
				{
					CStaticGDI::bMemoryType=mMemory->IsMemory();
				}
				if(CStaticGDI::bMemoryType==FALSE)
				{
					mMemory->CountDevice();
				}
			}
			if(SCardinfo)
			{
				if(SCardinfo->AQCardLoadInfo(FALSE)==FALSE)
				{
					if(mIni->Security_Settingfind())
					{
						mIni->ini_SetSecrityActive("TRUE");
						ShowHideWndSet(MAINWIN_NONHIDE);
						if(mPopDlgInfo)
							mPopDlgInfo->SCardLoginChack(POPWINNAME_SECURITYWINDOW, NULL);
						bCallDevice=TRUE;  DeviceFindCount=DEVICEC_MAXCOUNT;
						SetEvent(MainEvent);
					}
					else
					{
						if(CStaticGDI::hUse)
						{
							ShowHideWndSet(MAINWIN_HIDE);
							FreeLibrary(CStaticGDI::hUse); CStaticGDI::hUse=NULL;
						}
						bCallDevice=TRUE;  DeviceFindCount=DEVICEC_MAXCOUNT;
						AfxGetApp()->WriteProfileString("Widget","number", "");
						SetTrayIcon(NIM_DELETE,IDI_ICON_TRAY,TRAYICON_TIP);
						SetEvent(MainEvent);
					}
				}
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				_SFILE::logfile("16003");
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
void CMyQWidgetDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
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
void CMyQWidgetDlg::ShowHideWndSet(int flag)
{
	switch(flag)
	{
	case MAINWIN_HIDE: ThreadFlag=MYQ_NON; m_bSilentMode=TRUE;
		ShowWindow(SW_HIDE); DlgClose();
		break;
	case MAINWIN_SHOW:
		{
			if(WidgetPos.size())
			{
				if(WidgetPos[0])
				{
					int nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
					SetWindowPos(NULL,nDesktopWidth-WidgetPos[1], WidgetPos[2],0,0,SWP_NOZORDER|SWP_NOSIZE);
				}
				else
					CenterWindow();

			}
			else
				CenterWindow();
			CString regdat;
			regdat = AfxGetApp()->GetProfileString("Widget","TopMost");
			if(regdat.Compare("FALSE")!=0) 
			{
				m_bSilentMode=FALSE;
				::SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW); 
			}
			else
			{
				m_bSilentMode=FALSE;
				::SetWindowPos(m_hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW); 
			}
			ThreadFlag=MYQ_MAIN;
			SetEvent(threadEvent);
			SetTrayIcon(NIM_ADD,IDI_ICON_TRAY,TRAYICON_TIP);
		}
		break;
	case MAINWIN_TOMOSTSHOW:
		m_bSilentMode=FALSE;
		::SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW);
		ThreadFlag=MYQ_MAIN;	SetEvent(threadEvent);
		break;
	case MAINWIN_TOMOSTHIDE:
		m_bSilentMode=TRUE;
		::SetWindowPos(m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW);
		break;
	case MAINWIN_NOTOMOSTSHOW:	ThreadFlag=MYQ_MAIN;	m_bSilentMode=FALSE;
		::SetWindowPos(m_hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW); 
		SetEvent(threadEvent);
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
void CMyQWidgetDlg::DlgClose()
{
	if(mPopDlgInfo)
		mPopDlgInfo->DlgClose();
}
//--------------------------------------------------------------
//|
//|장치가 들어오면 작동되는 함수
//|
//---------------------------------------------------------------
BOOL CMyQWidgetDlg::installWidget(CString strImageDll)
{
	CString CooperImage = MYQ_ROOT;
	CooperImage=CooperImage+strImageDll;
	if(_SFILE::FindFileAndFolder(CooperImage))
	{
		return TRUE;
	}
	_SFILE::logfile("11010_%s",strImageDll);
	return FALSE;
}
void CMyQWidgetDlg::MAINClicked(CPoint p)
{
	if(m_staticAni.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
		{
			mPopDlgInfo->SCardLoginChack(m_staticAni.Link, NULL, m_staticAni.Link&BUTTON_LOGINPOP);
		}
	}
	else
	{
		if(bMainHomeLink)
		{
			CStaticGDI::MyShellExecute(m_staticAni.LinkFlag,m_staticAni.Link);
		}
	}
}
void CMyQWidgetDlg::ONEClicked(CPoint p)
{
	if(mBut_One.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
			mPopDlgInfo->SCardLoginChack(mBut_One.Link, NULL, mBut_One.LinkFlag&BUTTON_LOGINPOP);
	}
	else
	{
		CStaticGDI::MyShellExecute(mBut_One.LinkFlag,mBut_One.Link);
	}
}
void CMyQWidgetDlg::TWOClicked(CPoint p)
{
	if(mBut_Tow.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
			mPopDlgInfo->SCardLoginChack(mBut_Tow.Link, NULL,mBut_Tow.LinkFlag&BUTTON_LOGINPOP);
	}
	else
	{
		CStaticGDI::MyShellExecute(mBut_Tow.LinkFlag,mBut_Tow.Link);
	}
}
void CMyQWidgetDlg::THREEClicked(CPoint p)
{
	if(mBut_Three.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
			mPopDlgInfo->SCardLoginChack(mBut_Three.Link, NULL, mBut_Three.LinkFlag&BUTTON_LOGINPOP);
	}
	else
	{
		CStaticGDI::MyShellExecute(mBut_Three.LinkFlag,mBut_Three.Link);
	}
}

void CMyQWidgetDlg::FOURClicked(CPoint p)
{
	if(mBut_four.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
			mPopDlgInfo->SCardLoginChack(mBut_four.Link, NULL, mBut_four.LinkFlag&BUTTON_LOGINPOP);
	}
	else
	{
		CStaticGDI::MyShellExecute(mBut_four.LinkFlag,mBut_four.Link);
	}
}
void CMyQWidgetDlg::FIVEClicked(CPoint p)
{
	if(mBut_Five.LinkFlag&BUTTON_POP)
	{
		if(mPopDlgInfo)
			mPopDlgInfo->SCardLoginChack(mBut_Five.Link, NULL, mBut_Five.LinkFlag&BUTTON_LOGINPOP);
	}
	else
	{
		CStaticGDI::MyShellExecute(mBut_Five.LinkFlag,mBut_Five.Link);
	}
	//mPopDlgInfo->DlgPopupActive(POPWINNAME_SHORTCUT,NULL);
}
BOOL CMyQWidgetDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_USER_DEVICECALL:
		{
			if(bCallDevice)
			{
				SmartDeviceFind();
			}
		}
		break;
	case WM_USER_CLOSE:
		{
			SendMessage(WM_CLOSE);
		}
		break;
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE:		return TRUE;
			}
		}
		break;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMyQWidgetDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(mIni->ini_WidgetActiveWindow())
	{
		if(bActive==FALSE)
		{
			DlgClose();
		}
	}
}
HRESULT CMyQWidgetDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CMyQWidgetDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}
//--------------------------------------------------------------
//|
//|위젯 실행 시 실행 시킬 코드
//|
//---------------------------------------------------------------
void CMyQWidgetDlg::MainLink()
{
	if(WidgetPos.size())
	{
		if(WidgetPos[3])
		{
			if(WidgetPos[3]&BUTTON_POP)
			{
				if(mPopDlgInfo)
				{
					mPopDlgInfo->SCardLoginChack(WidgetPos[4], NULL, WidgetPos[3]&BUTTON_LOGINPOP);
				}
			}
			else
			{
				CStaticGDI::MyShellExecute(WidgetPos[3],WidgetPos[4]);
			}
		}
	}
}
/*
//테스크바에 있는 윈도우 목록 가지고 오기
void CMyQWidgetDlg::GetZWindow()
{
	HWND hwnd=::GetTopWindow(NULL);
	char szText[100];
	while(hwnd!=NULL)
	{
		if(::GetParent(hwnd)!=NULL){}
		else if(::GetWindowLong(hwnd,GWL_EXSTYLE)&WS_EX_TOOLWINDOW){}
		else if(::IsWindowVisible(hwnd)){}
		else if(::GetWindowTextLength(hwnd)==0){}
		else
		{
			::GetWindowText(hwnd, szText, 100);
			printf("WindowText::%s\n",szText);
		}
		hwnd = ::GetWindow(hwnd, GW_HWNDNEXT);
	}
}*/
/*
void CMyQWidgetDlg::drive_add()
{
	HWND hWnd = GetSafeHwnd();
	LPITEMIDLIST ppidl;
	if(SHGetSpecialFolderLocation(hWnd, CSIDL_DESKTOP, &ppidl) == NOERROR)
	{
		SHChangeNotifyEntry shCNE;
		shCNE.pidl = ppidl;
		shCNE.fRecursive = TRUE;

		// Returns a positive integer registration identifier (ID).
		// Returns zero if out of memory or in response to invalid parameters.
		ulSHChangeNotifyRegister = SHChangeNotifyRegister(hWnd,                                            // Hwnd to receive notification
			SHCNE_DISKEVENTS,                                                                    // Event types of interest (sources)
			SHCNE_DRIVEADD  | SHCNE_DRIVEREMOVED,                                             // Events of interest - use                                           // SHCNE_ALLEVENTS for all events
			WM_USER_MEDIACHANGED,                                               // Notification message to be sent                                           // upon the event
			1,                                                                   // Number of entries in the pfsne array
			&shCNE);  // Array of SHChangeNotifyEntry structures that                           // contain the notifications. This array should                           // always be set to one when calling SHChnageNotifyRegister
		// or SHChangeNotifyDeregister will not work properly.

		ASSERT(ulSHChangeNotifyRegister != 0);    // Shell notification failed
	}
	else
		ASSERT(FALSE);    // Failed to get desktop location

}
typedef struct {
	DWORD dwItem1;    // dwItem1 contains the previous PIDL or name of the folder. 
	DWORD dwItem2;    // dwItem2 contains the new PIDL or name of the folder. 
} SHNOTIFYSTRUCT;

LRESULT CMyQWidgetDlg::OnMediaChanged(WPARAM wParam, LPARAM lParam)
{
	SHNOTIFYSTRUCT *shns = (SHNOTIFYSTRUCT *)wParam;
	CString strPath, strMsg;

	switch(lParam)
	{
	case SHCNE_DRIVEADD:        // media inserted event
		{
			strPath = GetPathFromPIDL(shns->dwItem1);
			if(!strPath.IsEmpty())
			{
				_SFILE::logfile("Media inserted into %s", strPath);
			}
		}
		break;
	case SHCNE_DRIVEREMOVED:        // media removed event
		{
			strPath = GetPathFromPIDL(shns->dwItem1);
			if(!strPath.IsEmpty())
			{
				_SFILE::logfile("Media removed from %s", strPath);
			}
		}
		break;
	}
	return NULL;
}
//컨텍된 드라이버 ROOT네임 가지고오기
CString CMyQWidgetDlg::GetPathFromPIDL(DWORD pidl)
{
	char sPath[MAX_PATH];
	CString strTemp = _T("");
	if(SHGetPathFromIDList((struct _ITEMIDLIST *)pidl, sPath))
		strTemp = sPath;
	return strTemp;
}
void CMyQWidgetDlg::driver_destroy() 
{
	if(ulSHChangeNotifyRegister)
		VERIFY(SHChangeNotifyDeregister(ulSHChangeNotifyRegister));
}*/
/*
AdjustTokenPrivileges
LookupPrivilegeValue
ImpersonateLoggedOnUser
LogonUser
*/
