// SVMassangerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "HoverButton.h"
#include "staticmyfile.h"
#include "seedx.h"
#include <ShellAPI.h>
#include <dbt.h>
#include "PCSCControl.h"	// Added by ClassView
#include "UDLLControl.h"
#include "SecurityPassDlg.h"
#include "SVMassangerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//스마트카드 전역 객체
PCSCControl* CSVMassangerDlg::Card=NULL;
GLDATA* CSVMassangerDlg::GL=NULL;
POS CSVMassangerDlg::SVrc;
BOOL CSVMassangerDlg::bSmartM=FALSE;
HMODULE  CSVMassangerDlg::hUse=NULL;
CUDLLControl*  CSVMassangerDlg::UDll=NULL;
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About
class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	CStatic	m_StaticAbout;
	CHoverButton	m_ButtonOK;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//afx_msg void OnActivateApp(BOOL bActive, HTASK hTask);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnOK();
	virtual BOOL OnInitDialog();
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
	DDX_Control(pDX, IDC_STATIC_ABOUTSTRING, m_StaticAbout);
	DDX_Control(pDX, IDOK, m_ButtonOK);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATE()
END_MESSAGE_MAP()

BOOL CAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_ANYQINFO),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_ANYQINFO))->SetBitmap(hBmp);
	GetObject(hBmp,sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);

	m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);

	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_ABOUTDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], NULL);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_ABOUTDLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_StaticAbout.SetWindowPos(NULL, data[1], data[2], data[3], data[4], NULL);
	if(data.size())
		data.clear();
	
	// TODO: Add extra initialization here
	POS SVrc=CSVMassangerDlg::SVrc;
	int cx=bmp.bmWidth;
	int hcx=cx/2;
	int cy=bmp.bmHeight;
	int hcy=cy/2;
	int hpcx=SVrc.x+((SVrc.width)/2);
	int hpcy=SVrc.y+((SVrc.heigth)/2);
	SetWindowPos(NULL,hpcx- hcx,hpcy- hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  	              
}

HBRUSH CAboutDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(pWnd->GetDlgCtrlID() == IDC_STATIC_ABOUTSTRING)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

void CAboutDlg::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();
	CDialog::OnOK();
}

CAboutDlg aboutDlg;
/////////////////////////////////////////////////////////////////////////////
// CSVMassangerDlg dialog

CSVMassangerDlg::CSVMassangerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSVMassangerDlg::IDD, pParent),
	autologin(FALSE),
	Lflag(LIsT_NON),
	seconmenuidx(0),
	flag(0),
	SCConnectCNT(0),
	pWndPrev(NULL),
	m_Pindlg(this),
	m_PopCustomDlg(this),
	m_PopPointDlg(this),
	m_PopCardDlg(this),
	m_PopInquDlg(this),
	m_PopCertiGuide(this),
	m_PopSecuOptDlg(this),
	m_PopSecuDlg(this),
	m_PopCardInfoDlg(this),
	m_PopAutoLoginDlg(this),
	m_SpeedMemoryDlg(this),
	m_SecurityDlg(this),
	m_hMutex(NULL)
{
	//{{AFX_DATA_INIT(CSVMassangerDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = LoadIcon(hUse, MAKEINTRESOURCE(IDR_MAINFRAME));
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
}

void CSVMassangerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSVMassangerDlg)
	DDX_Control(pDX, IDC_STATIC_LISTMENU, m_staticBack);
	//DDX_Control(pDX, IDC_BUTTON_TMONEY, m_ButtonTm);
	//DDX_Control(pDX, IDC_BUTTON_PEACE, m_ButtonPeace);
	//DDX_Control(pDX, IDC_BUTTON_CERTI, m_ButtonCerti);
	//DDX_Control(pDX, IDC_BUTTON_ANYQLAND, m_ButtonAnyq);
	DDX_Control(pDX, IDC_BUTTON_MIN, m_ButtonMin);
	//DDX_Control(pDX, IDC_BUTTON_HELP, m_ButtonHelp);
	DDX_Control(pDX, IDC_LIST1, m_List);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSVMassangerDlg, CDialog)
	//{{AFX_MSG_MAP(CSVMassangerDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SETCURSOR()
	ON_BN_CLICKED(IDC_BUTTON_MIN, OnButtonMin)
	ON_COMMAND(IDD_MENU_MIN, OnMenuMin)
	ON_COMMAND(IDD_MENU_EXIT, OnMenuExit)
	ON_COMMAND(IDD_MENU_OPEN, OnMenuOpen)
	ON_WM_DESTROY()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
	ON_WM_DEVICECHANGE() 
	ON_MESSAGE(WM_TRAYICON_MSG, TrayIconMsg)
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()

////////////////////////////////////////////////////////////////////////////////////////
///////////////////// Global ///////////////////////////////////////////////////////////
//#define  LOGINURL "http://t-money.co.kr/PubOpenServlet?tc=sscp.web.newpub.common.cmd.RetrieveMemberUSBLoginCmd&param="

///////////////////// Global ///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CSVMassangerDlg message handlers

//--------------------------------------------------------------
//|
//|초기화및 객체 생성
//|
//---------------------------------------------------------------
 
BOOL CSVMassangerDlg::OnInitDialog()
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
		//strAboutMenu.LoadString(IDS_ABOUTBOX);
		LoadString(hUse,IDS_ABOUTBOX,(LPSTR)(LPCTSTR)strAboutMenu,128);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}
	//_CrtSetBreakAlloc(403261);
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(hUse, MAKEINTRESOURCE(IDB_MAINUI),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_MAINUI))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP), &bmp);
	
	//보안설정상태 파악
	CString SecuOpt;
	SecuOpt = AfxGetApp()->GetProfileString("Setting", "Security");
	BOOL Destroy=TRUE;
	Card=new PCSCControl;
	if(Card)
	{
		GL= new GLDATA();
		if(GL)
		{
			if(CardConnect()) 
			{
				if(foInfoset())
				{
					if(Card->GetConnectSmartCard())
						GL->bAnyQ=true;
					Destroy=FALSE;
					if(SecuOpt == "TRUE")
					{
						SecuOpt = "FALSE";
					}
				}
			}
			if(SecuOpt == "TRUE")
			{
				Destroy=FALSE;
			}
		}
	}
	if(Destroy)
	{
		OnCancel(); return FALSE;
	}
	extern HWND tohwnd;
	if(tohwnd)
	{
		CStaticMyFile::logfile("MainClass중복실행방지하다");
		::SetForegroundWindow(tohwnd);
		OnCancel(); return FALSE;
	}
	CString Mousestr;
	Mousestr.LoadString(hUse,POIN_MOUSEMOVe_0 );
	int loadcount=atoi(Mousestr);
	for(int i=0; i<loadcount; i++)
	{
		Mousestr.LoadString(hUse,POIN_MOUSEMOVe_1+i );
		CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)Mousestr, Mousedata[i]);
	}
	GL->nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
	GL->nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
	GL->LoginUrl.LoadString(hUse,URL_AUTOLOGIN_1);
	m_bIsTrayIcon = FALSE;
	m_PinDlgflag = FALSE;
	
	SVrc.width=bmp.bmWidth;
	SVrc.heigth=bmp.bmHeight;

	SVrc.x=GL->nDesktopWidth-SVrc.width;
	SVrc.y=GL->nDesktopHeight-(SVrc.heigth+25);
	SetWindowPos(NULL,GL->nDesktopWidth,GL->nDesktopHeight,SVrc.width,SVrc.heigth,SWP_NOZORDER|SWP_NOREPOSITION);
	ShowWindow(SW_HIDE);
	PostMessage(WM_SYSCOMMAND, SC_MINIMIZE);
	///////////////////////////////// Create Dialog ///////////////////////////////
	m_Pindlg.Create(CPinDlg::IDD,this);
	m_PopCardDlg.Create(CPopCardDlg::IDD,this);
	m_PopPointDlg.Create(CPopPointDlg::IDD,this);
	m_PopCustomDlg.Create(CPopCustomDlg::IDD,this);
	m_SecurityDlg.Create(CSecurityDlg::IDD,this);
	m_PopInquDlg.Create(CPopInquiryDlg::IDD,this);
	m_SecurityDlg.ShowWindow(SW_HIDE);
	////////////////////////////// Button Position Fix ////////////////////////////
	CString str;
	vector<int> data;
	str.LoadString(hUse,POINT_SVMASSAGERDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonMin.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER|SWP_NOREPOSITION);
	if(data.size())
		data.clear();
	str.LoadString(hUse,POINT_SVMASSAGERDLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_staticBack.SetWindowPos(NULL,  data[1], data[2], data[3], data[4], NULL);
	if(data.size())
		data.clear();
	str.LoadString(hUse,POINT_SVMASSAGERDLG_3);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_List.SetWindowPos(NULL,  data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	////////////////////////////////// Program Mutex ///////////////////////////////
    m_hMutex = CreateMutex(NULL, FALSE, "PokoUSB"); //do early
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnCancel();
		return FALSE; 
	}
	RegisterForDeviceNotifications();
	////////////////////////////// Card Existence Check ///////////////////////////
	SetWindowText("MainPlug");
	///////////////////////////////// 레지스트리 생성 //////////////////////////////
	if(AfxGetApp()->GetProfileString("Setting", "Security") == "")
	{
		AfxGetApp()->WriteProfileString("Setting","Security", "FALSE");
	}
	if(AfxGetApp()->GetProfileString("Setting", "TempPin") == "")
	{
		AfxGetApp()->WriteProfileString("Setting","TempPin", "");
	}
	if(AfxGetApp()->GetProfileString("Setting", "PicturePath") == "")
	{
		AfxGetApp()->WriteProfileString("Setting","PicturePath", "");
	}
	///////////////////////////////// ListBox 초기화 ///////////////////////////////
	m_List.InitList(LISTBOX_BACK_COLOR, LISTBOX_TEXT_COLOR, LISTBOX_SEL_COLOR, 24, 24);
	m_List.SetGrid(TRUE);   

	////////////////////////////////// 아이콘 로드 /////////////////////////////////

	m_List.AddIcon(hUse,IDI_SEC_LOCK);          // 컴퓨터 보안설정 리스트메뉴 아이콘 
	m_List.AddIcon(hUse,IDI_SEC_UNLOCK);  
	m_List.AddIcon(hUse,IDI_ANY_PLUGHELP);  //anyq  2 //애니쿼터스 정보 리스트메뉴 아이콘
	m_List.AddIcon(hUse, IDI_ANY_LICEN);  
	m_List.AddIcon(hUse, IDI_ANY_VISION);  
	m_List.AddIcon(hUse,IDI_ANY_FAQ);  
	m_List.AddIcon(hUse,IDI_ANY_ANYQINFO);  
	m_List.AddIcon(hUse, IDI_ANY_HOME);  
	m_List.AddIcon(hUse, IDI_ANY_BOOST);
	m_List.AddIcon(hUse, IDI_PUB_CERTIFIND);   //public 9 공인인증서    리스트메뉴 아이콘
	m_List.AddIcon(hUse, IDI_PUB_CERTIGUIDE);  
	m_List.AddIcon(hUse, IDI_HOM_1);				// home 11  //제휴사 리스트메뉴  아이콘
	m_List.AddIcon(hUse, IDI_HOM_2);
	m_List.AddIcon(hUse, IDI_HOM_3);
	m_List.AddIcon(hUse, IDI_HOM_4);
	m_List.AddIcon(hUse, IDI_HOM_5);
	m_List.AddIcon(hUse, IDI_HOM_6);
	m_List.AddIcon(hUse,IDI_HOM_7);
	m_List.AddIcon(hUse, IDI_HOM_8);
	m_List.AddIcon(hUse, IDI_GEN_CHARGE);  //19  교통
	m_List.AddIcon(hUse, IDI_GEN_INQUIRY);
	m_List.AddIcon(hUse, IDI_GEN_TMILEAGE); 
	m_List.AddIcon(hUse, IDI_GEN_CARD);  
	m_List.AddIcon(hUse, IDI_GEN_COUSTOM); 
	m_List.AddIcon(hUse, IDI_GEN_ANYBIZ); 
	m_List.AddIcon(hUse, IDI_GEN_AUTOLOG); 
	m_List.AddIcon(hUse, IDI_GEN_FREE);  
	m_List.AddIcon(hUse, IDI_GEN_DEMO);  
	m_List.AddIcon(hUse, IDI_GEN_SHARE);  
	m_List.AddIcon(hUse, IDI_GEN_RECHARGE); 
	m_List.AddIcon(hUse, IDI_GEN_GUIDE); 
	//////////////////////////// BitMap Menu Button 설정 /////////////////////////////
	m_ButtonMin.LoadBitmap(hUse, IDB_BUTTON_EXIT);

	if(bSmartM)
		SetTimer(3, 200, NULL);
	/////////////////////////// Secu Program과 Pin 번호 할당 ////////////////////////
	if(SecuOpt == "TRUE")
	{
		CString te=AfxGetApp()->GetProfileString("Setting", "TempPin");
		m_Pindlg.m_exitflag=TRUE;
		GL->externpin=PinDeCrypt(te);
		//if(m_SecurityDlg.flag==0)
		m_SecurityDlg.SetSecurity();
	}
	else if(SecuOpt == "FALSE")
	{
		//m_Pindlg.SetWindowPos(&CWnd::wndTop,GL->nDesktopWidth/2-125,GL->nDesktopHeight/2-75,255,155,SWP_NOZORDER|SWP_NOREPOSITION); // 최상위 메뉴.
		m_Pindlg.SetWindowPos(&CWnd::wndTop, 	0,   0,   0, 	0,   SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOMOVE); 

		m_Pindlg.m_PinControl.SetFocus();    // 핀입력창을 기본으로 설정.
		m_Pindlg.ShowWindow(SW_SHOW);
		m_Pindlg.SetActiveWindow();
		m_PinDlgflag = m_Pindlg.m_exitflag;
	}
	///////////////////////////////// Tray Icon Regist //////////////////////////////
	RegistTrayIcon();
	return TRUE;  // return TRUE  unless you set the focus to a control
}
//--------------------------------------------------------------
//|
//| 시스템 영역 메시지 처리
//|
//---------------------------------------------------------------
#define SC_COMMAND 0xF021
void CSVMassangerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if(nID == SC_MINIMIZE)
	{	
		ShowWindow(SW_HIDE);
	}
	else if(nID == SC_MAXIMIZE)
	{
		////////////////////////////// Background Image Draw ///////////////////////////
		m_PinDlgflag = m_Pindlg.m_exitflag;
		SetWindowPos(NULL,SVrc.x,SVrc.y,SVrc.width,SVrc.heigth,SWP_NOZORDER|SWP_NOREPOSITION);
		SetListMenu(LIsT_TRAFFIC);		seconmenuidx = 0;
		ShowWindow(SW_SHOW); SetActiveWindow();	
		CStaticMyFile::logfile("MAX_활성화");
	}
	else if(nID == SC_COMMAND)
	{
		Invalidate(false);
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}
//--------------------------------------------------------------
//|
//|그리는 부분
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnPaint() 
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
//--------------------------------------------------------------
//|
//|이이콘 설정
//|
//---------------------------------------------------------------
// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSVMassangerDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}
//--------------------------------------------------------------
//|
//|트라이 아이콘 등록
//|
//---------------------------------------------------------------
void CSVMassangerDlg::RegistTrayIcon()
{
	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);
	nid.hWnd = m_hWnd; // 메인 윈도우 핸들
	nid.uID = IDR_MAINFRAME;  // 아이콘 리소스 ID
	nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP; // 플래그 설정
	nid.uCallbackMessage = WM_TRAYICON_MSG; // 콜백메시지 설정
	nid.hIcon = LoadIcon(hUse, MAKEINTRESOURCE(IDR_MAINFRAME)); // 아이콘 로드	

	char strTitle[256];
	GetWindowText(strTitle, sizeof(strTitle)); // 캡션바에 출력된 문자열 얻음
	lstrcpy(nid.szTip, strTitle); 
	Shell_NotifyIcon(NIM_ADD, &nid);
	SendMessage(WM_SETICON, (WPARAM)TRUE, (LPARAM)nid.hIcon);
	m_bIsTrayIcon = TRUE;
}
//--------------------------------------------------------------
//|
//|WM_TRAYICON_MS 메세지를 받으면 구동 부분
//|
//---------------------------------------------------------------
LRESULT CSVMassangerDlg::TrayIconMsg(WPARAM wParam, LPARAM lParam)
{
	
	// 등록된 TrayIcon 클릭하면 Show....
	if(lParam == WM_LBUTTONDBLCLK)
	{
		CStaticMyFile::logfile("다블클릭메시지");
		if(flag == TRUE)
		{
			m_PinDlgflag = m_Pindlg.m_exitflag;
			if(m_Pindlg.m_exitflag == TRUE)
			{
				///////////////////////////// Background Image Draw //////////////////////////
				OnMenuOpen();
			}
			else if(m_Pindlg.m_exitflag == FALSE)
			{
				m_Pindlg.ShowWindow(SW_SHOW);
			}
		}
		else
		{	
			flag = TRUE;
		}
	}
	else if(lParam == WM_RBUTTONUP)
	{
		CMenu *ptMenu = new CMenu;
		CWnd* pTarget = AfxGetMainWnd();
		
		CPoint pos;
        GetCursorPos(&pos);
		ptMenu->CreatePopupMenu();

		ptMenu->AppendMenu(MF_STRING,IDD_MENU_OPEN,"열기");
		ptMenu->AppendMenu(MF_STRING,IDD_MENU_MIN,"최소화");
		ptMenu->AppendMenu(MF_SEPARATOR);
		ptMenu->AppendMenu(MF_STRING,IDD_MENU_EXIT,"종료");
		ptMenu->TrackPopupMenu(TPM_LEFTBUTTON, pos.x, pos.y, this );
		delete ptMenu;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|메인 메뉴 컨트롤 부분
//|
//---------------------------------------------------------------
BOOL CSVMassangerDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// TODO: Add your message handler code here and/or call default
	CString Url = "";
	switch(m_List.GetCurSel() + seconmenuidx)
	{
	case 0 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		

		}break;
	case 1 :
		{
			Url.LoadString(hUse, URL_TRAFFIC_2);
			if(Url!="0")
			{
				break;
			}

			m_staticBack.Stop();
			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopInquDlg.ShowWindow(SW_SHOW);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	case 2 :
		{
			Url.LoadString(hUse, URL_TRAFFIC_3);
			if(Url!="0")
			{
				break;
			}
			m_staticBack.Stop();
			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_SHOW);
			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	case 3 :
		{
			Url.LoadString(hUse, URL_TRAFFIC_4);
			if(Url!="0")
			{
				break;
			}

			m_staticBack.Stop();
			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCardDlg.ShowWindow(SW_SHOW);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	case 4 :
		{
			Url.LoadString(hUse, URL_TRAFFIC_5);
			if(Url!="0")
			{
				break;
			}

			m_staticBack.Stop();
			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_SHOW);
		}break;
	case 5 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();

			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	case 6 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();

			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	case 10 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 11 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 20 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 21 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 30 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 31 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 32 :
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 40:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 41:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 42:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 43:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 44:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	case 45:
		{
			if(m_staticBack.m_bIsPlaying == FALSE)
				m_staticBack.Draw();
		}break;
	default :
		{
			m_PopInquDlg.m_List.SetCurSel(-1);
			m_PopPointDlg.m_List.SetCurSel(-1);
			m_PopCardDlg.m_List.SetCurSel(-1);
			m_PopCustomDlg.m_List.SetCurSel(-1);

			m_PopInquDlg.ShowWindow(SW_HIDE);
			m_PopPointDlg.ShowWindow(SW_HIDE);
			m_PopCardDlg.ShowWindow(SW_HIDE);
			m_PopCustomDlg.ShowWindow(SW_HIDE);
		}break;
	}
	
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}
//--------------------------------------------------------------
//|
//|교통 아이템
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::MenuTmoney()
{
	CString load;
	load.LoadString(hUse, STRING_TRAFFIC_0 );
	int MenuCount = atoi(load);
	if(MenuCount==0)
		return false;
	seconmenuidx = 0;
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}
	//메뉴라인 비트맵 제어
	nCount = 0;
	if(nCount == 0)
	{
		m_staticBack.UnLoad();
		if(m_staticBack.Load(hUse, MAKEINTRESOURCE(IDR_GIF3),_T("GIF")))
			m_staticBack.Draw();
	}
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(hUse, STRING_TRAFFIC_1+i);
		m_List.AddString(load, 19+i);
	}
	//팝업 Close
	DlgHide();
	//m_List.AddString(STRING_TMOMEY_1, 19);
	//m_List.AddString(STRING_TMOMEY_2, 20);
	//m_List.AddString(STRING_TMOMEY_3, 21);
	//m_List.AddString(STRING_TMOMEY_4, 22);
	//m_List.AddString(STRING_TMOMEY_5, 23);
	//m_List.AddString(STRING_TMOMEY_6, 24);
	//m_List.AddString(STRING_TMOMEY_7, 25);
	return true;
}
//--------------------------------------------------------------
//|
//|공인증서 관련 UI
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::MenuCerti()
{
	CString load;
	load.LoadString(hUse, STRING_KICA_0 );
	int MenuCount = atoi(load);
	if(MenuCount==0)
		return false;
	seconmenuidx = 10;
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)

	{
		m_List.DeleteString(0);
	}
	m_staticBack.UnLoad();
	if(m_staticBack.Load(hUse, MAKEINTRESOURCE(IDR_GIF1),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(hUse, STRING_KICA_1+i);
		m_List.AddString(load, 9+i);
	}
	DlgHide();
	//리스트 output
	//m_List.AddString(STRING_KICA, 9);
	//m_List.AddString("공인인증서 가이드", 10);
	return true;
}
//--------------------------------------------------------------
//|
//|컴퓨터 보안 설정 메뉴
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::MenuPeace()
{
	CString load;
	load.LoadString(hUse, STRING_PUBLIC_0 );
	int MenuCount = atoi(load);
	if(MenuCount==0)
		return false;
	seconmenuidx = 20;
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)

	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(hUse, MAKEINTRESOURCE(IDR_GIF2),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(hUse, STRING_PUBLIC_1+i);
		m_List.AddString(load, i);
	}
	//m_List.AddString("환경 설정", 0);
	//m_List.AddString("보안 가이드", 1);
	return true;
}
//--------------------------------------------------------------
//|
//|제휴사 메뉴
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::MenuAnyQland()
{
	CString load;
	load.LoadString(hUse, STRING_ENTERPRISE_0 );
	int MenuCount = atoi(load);
	if(MenuCount==0)
		return false;
	seconmenuidx = 30;
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(hUse, MAKEINTRESOURCE(IDR_GIF6),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(hUse, STRING_ENTERPRISE_1+i);
		m_List.AddString(load, 11+i);
	}
//	m_List.AddString(STRING_ENTERPRISE_1, 26);
//	m_List.AddString(STRING_ENTERPRISE_2, 27);
//	m_List.AddString(STRING_ENTERPRISE_3, 28);
	return true;
}
//--------------------------------------------------------------
//|
//|ANYQ 정보및 도우미
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::MenuHelp()
{
	CString load;
	load.LoadString(hUse, STRING_ANYQ_0 );
	int MenuCount = atoi(load);
	if(MenuCount==0)
		return false;
	seconmenuidx = 40;
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(hUse, MAKEINTRESOURCE(IDR_GIF5),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(hUse, STRING_ANYQ_1+i);
		m_List.AddString(load, 2+i);
	}
	//m_List.AddString(STRING_ANYQ_SURPORT, 2);
	//m_List.AddString("PokoUSB 정보 조회", 3);
	//m_List.AddString(STRING_ANYQ_NEWGOODS, 4);
	//m_List.AddString(STRING_ANYQ_PAQ, 5);
	//m_List.AddString("애니큐 정보", 6);
	//m_List.AddString(STRING_ANYQ_ANYQ, 7);
	return true;
}
#include "IdPassChage.h"
//--------------------------------------------------------------
//|
//|서브 메뉴 컨트롤 부분
//|
//---------------------------------------------------------------
LRESULT CSVMassangerDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	int idx = 0;
	CString Url = "";
	IdPassChage Change;
	CString encData = "";
	cursorset=false;

	switch(idx = seconmenuidx + m_List.GetCurSel())
	{
	case 0 : 
		{
				OnButtonMin();
			if(GL->bAutologinCheck == TRUE)
			{
				encData = Change.IdPassKey("100", GL->ID, GL->Password);  
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url.LoadString(hUse, URL_TRAFFIC_1);
				if(Url!="0")
				{
					ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
				}
			}
		} 	break;
	case 1 : 
		{
			OnButtonMin();
			Url.LoadString(hUse, URL_TRAFFIC_2);
			if(Url!="0")
			{
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		} 	break;
	case 2 : 
		{
			OnButtonMin();
			Url.LoadString(hUse, URL_TRAFFIC_3);
			if(Url!="0")
			{
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		} 	break;
	case 3 : 
		{
			OnButtonMin();
			Url.LoadString(hUse, URL_TRAFFIC_4);
			if(Url!="0")
			{
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		} 	break;
	case 4 : 
		{
			OnButtonMin();
			Url.LoadString(hUse, URL_TRAFFIC_5);
			if(Url!="0")
			{
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		} 	break;
	case 5 :
		{
			OnButtonMin();
			if(GL->bAutologinCheck == TRUE)
			{
				encData = Change.IdPassKey(GL->ID, GL->Password, Url);    						// 암호화 Method 호출
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url.LoadString(hUse, URL_TRAFFIC_6);
				if(Url!="0")
				{
					ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
				}
			}
		}	break;
	case 6 :
		{
			Url.LoadString(hUse, URL_TRAFFIC_7);
			if(Url!="0")
			{
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
			else
			{
				if(m_staticBack.m_bIsPlaying == TRUE)
					m_staticBack.Stop();
				m_PopAutoLoginDlg.DoModal();
			}			
		}	break;
	case 10 : // 공인 인증서 조회
		{
			Url.LoadString(hUse, URL_KICA_1);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 11 : // 공인 인증서 가이드
		{		
			m_PopCertiGuide.DoModal();
		}	break;
	case 20 : // 컴퓨터 보안 메뉴
		{	
			m_PopSecuOptDlg.DoModal();
		}	break;
	case 21 :
		{
			m_PopSecuDlg.DoModal();
		}	break;
	case 30 : // AnyQland 메뉴
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_1);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 31 :
		{
			OnButtonMin();
			Url.LoadString(hUse, URL_ENTERPRISE_2);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 32 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_3);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 33 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_4);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 34 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_5);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 35 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_6);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 36 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_7);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 37 :
		{
			OnButtonMin();	
			Url.LoadString(hUse, URL_ENTERPRISE_8);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 40 : //Plug 도우미 메뉴
		{
			Url.LoadString(hUse, URL_ANYQ_1);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 41 :
		{
			m_PopCardInfoDlg.DoModal();
		}	break;
	case 42 :
		{
			Url.LoadString(hUse, URL_ANYQ_2);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 43 :
		{
			Url.LoadString(hUse, URL_ANYQ_3);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 44 :
		{
			if(m_staticBack.m_bIsPlaying == TRUE)
				m_staticBack.Stop();
            aboutDlg.DoModal();
		}	break;
	case 45 :
		{
			Url.LoadString(hUse, URL_ANYQ_4);
			if(Url!="0")
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 46 :
		{
			m_SpeedMemoryDlg.DoModal();
		}	break;
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|메시지 처리전 메시지 후킹
//|
//---------------------------------------------------------------
BOOL CSVMassangerDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class

	switch(pMsg->message)
	{
	case WM_KEYDOWN :
		{
			if (pMsg->wParam == VK_ESCAPE)
			{
				PostMessage(WM_SYSCOMMAND, SC_MINIMIZE);
				DlgHide();
				flag = TRUE;
			}
			return TRUE;
		}
	}
	if(GL->bShowDlgflag == TRUE)
	{
		OnButtonMin();
		GL->bShowDlgflag = FALSE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|트라이아이콘 메뉴중 Open 클리시
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnMenuOpen() 
{
	// TODO: Add your command handler code here
	if(m_PinDlgflag == TRUE)
	{
		SetWindowPos(&CWnd::wndTopMost,SVrc.x,SVrc.y,SVrc.width,SVrc.heigth,SWP_NOZORDER|SWP_NOREPOSITION);
		SetListMenu(LIsT_TRAFFIC);		seconmenuidx = 0;
		flag = FALSE;
		m_PinDlgflag = m_Pindlg.m_exitflag;
		ShowWindow(SW_SHOW); 		SetActiveWindow();
	}
}
//--------------------------------------------------------------
//|
//| 트라이아이콘 메뉴중  MIN 클리시
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnMenuMin() 
{
	// TODO: Add your command handler code here
	OnButtonMin();
}
//--------------------------------------------------------------
//|
//| 트라이아이콘 메뉴중  EXIT 클리시
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnMenuExit() 
{
	// TODO: Add your command handler code here
	OnCancel();	
}
//--------------------------------------------------------------
//|
//|프로세서를 죽인다
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	if(m_bIsTrayIcon) // 현재 트레이 아이콘으로 설정되었는지 확인	
	{
		NOTIFYICONDATA  nid;
		nid.cbSize = sizeof(nid);
		nid.hWnd = m_hWnd; // 메인 윈도우 핸들
		nid.uID = IDR_MAINFRAME;

		// 작업 표시줄(TaskBar)의 상태 영역에 아이콘을 삭제한다.
		Shell_NotifyIcon(NIM_DELETE, &nid);

		if(m_staticBack.m_bIsPlaying == TRUE)
			m_staticBack.UnLoad();
		m_Pindlg.DestroyWindow();
		m_PopAutoLoginDlg.DestroyWindow();
		m_PopCardDlg.DestroyWindow();
		m_PopCardInfoDlg.DestroyWindow();
		m_PopCertiGuide.DestroyWindow();
		m_PopCustomDlg.DestroyWindow();
		m_PopInquDlg.DestroyWindow();
		m_PopPointDlg.DestroyWindow();
		m_PopSecuDlg.DestroyWindow();
		m_SecurityDlg.DestroyWindow();
		if(m_PopSecuOptDlg.m_hWnd)
			m_PopSecuOptDlg.SendMessage(WM_CLOSE);

		KillTimer(2);
		KillTimer(1);

		if(m_hMutex)
		{ 
			ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
		}
	}

	if(Card)
	{
		if(Card->bOpen())
			Card->PCSCClose();	delete Card;
	}
	if(GL)
		delete GL;
	CString SecuOpt;
	SecuOpt = AfxGetApp()->GetProfileString("Setting", "Security");
	if(!(SecuOpt == "TRUE"))
	{
		AfxGetApp()->WriteProfileString("Setting", "TempPin", "");
	}
	CWnd *pWndTap=FindWindow(NULL, "비밀번호등록수정");
	if(pWndTap)
		pWndTap->SendMessage(WM_CLOSE);
	if(aboutDlg.m_hWnd)
		aboutDlg.SendMessage(WM_CLOSE);
	for(int i=0; i<5; i++)
	{
		if(Mousedata[i].size())
			Mousedata[i].clear();
	}
	CDialog::OnCancel();
}
//--------------------------------------------------------------
//|
//|버튼 MIN
//|
//---------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////// All dialog Minimize /////////////////////////////////////////////////////
void CSVMassangerDlg::OnButtonMin() 
{
	// TODO: Add your control notification handler code here	
	if(m_staticBack.m_bIsPlaying == TRUE)
	{
		m_staticBack.Stop();
		m_staticBack.UnLoad();
	}
	PostMessage(WM_SYSCOMMAND, SC_MINIMIZE);
	flag = TRUE;
	Lflag=LIsT_NON;
	m_List.SetCurSel(-1);
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}
	DlgHide();
	if(!m_Pindlg.m_exitflag)
	{
		CStaticMyFile::logfile("핀창 Active(활성화)");
		m_Pindlg.ShowWindow(SW_SHOW); m_Pindlg.SetActiveWindow();
	}
	if(aboutDlg.m_hWnd)
		aboutDlg.SendMessage(WM_CLOSE);
	if(m_PopSecuOptDlg.m_hWnd)
		m_PopSecuOptDlg.SendMessage(WM_CLOSE);
}
//--------------------------------------------------------------
//|
//|교통 POPUP 메뉴 창 HIDE 시킨다
//|
//---------------------------------------------------------------
void CSVMassangerDlg::DlgHide()
{
	m_PopCardDlg.ShowWindow(SW_HIDE);
	m_PopCustomDlg.ShowWindow(SW_HIDE);
	m_PopInquDlg.ShowWindow(SW_HIDE);
	m_PopPointDlg.ShowWindow(SW_HIDE);
	
	m_PopInquDlg.m_List.SetCurSel(-1);
	m_PopPointDlg.m_List.SetCurSel(-1);
	m_PopCardDlg.m_List.SetCurSel(-1);
	m_PopCustomDlg.m_List.SetCurSel(-1);
}
//--------------------------------------------------------------
//|
//|오토로그인 체크 한다
//|
//---------------------------------------------------------------
void CSVMassangerDlg::AutoLoginCheck()
{
	////////////////////////////// Auto Login Check ///////////////////////////////
	if(autologin == FALSE)
	{
		if(!Card->bOpen(1))
			return;
		Card->Command("00A4040007D4106511935450");
		if(Card->Command("0020008108" + GL->externpin) == "9000")
		{
			int i;
			CString rst = "" , different = "";
			rst = Card->Command("00B2011434");
			if(rst.Mid(4, 4) != "0000")
			{
				///////////////////////////// ID Pass 카드에서 받아오기 //////////////////////////
				CString data = "", id = "", pass = "";
				Card->Command("00A4040007D4106511935450");
				if(Card->Command("0020008108" + GL->externpin) == "9000")
				{
					CString rst = "", different;
					rst = Card->Command("00B2011434");
					for(i = 4 ; i < rst.GetLength() ;)
					{
						CString str = "";
						char* stop;
						char cha[2];

						str = rst.GetAt(i);
						str += rst.GetAt(i+1);

						if(str == "99")
						{
							i += 2;
							break;
						}

						str = "0x" + str;

						BYTE ch = (unsigned char)strtol(str, &stop, 16);
						sprintf(cha, "%c", ch);

						id += cha;
						i += 2;
					}
					GL->ID = id;
					for(; i < rst.GetLength() ; )
					{
						CString str = "";
						char* stop;
						char cha[2];

						str = rst.GetAt(i);
						str += rst.GetAt(i+1);

						if(str == "99")
							break;

						str = "0x" + str;

						BYTE ch = (unsigned char)strtol(str, &stop, 16);
						sprintf(cha, "%c", ch);

						pass += cha;
						i += 2;
					}
					GL->Password = pass;
				}
				GL->bAutologinCheck = TRUE;  //Auto Login 설정
			}
			autologin = TRUE;
		}
	}
}
//--------------------------------------------------------------
//|
//|윈도우를 파괴한다
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
	KillTimer(2);
	KillTimer(1);

	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);
	nid.hWnd = m_hWnd; // 메인 윈도우 핸들
	nid.uID = IDR_MAINFRAME;

	// 작업 표시줄(TaskBar)의 상태 영역에 아이콘을 삭제한다.
	Shell_NotifyIcon(NIM_DELETE, &nid);
	if(aboutDlg.m_hWnd)
		aboutDlg.SendMessage(WM_CLOSE);
}
//--------------------------------------------------------------
//|
//|seedx 알고리즘으로 보안 데이타를 저장한다
//|
//---------------------------------------------------------------
CString CSVMassangerDlg::PinDeCrypt(CString pin)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];
	memset(pbData,'0',sizeof(BYTE)*32);
	//for( int i = 0 ; i <= 31 ; i++)
	//	pdwRoundKey[i] = 0x30;

	for( int j = 0 ; j < pin.GetLength() / 2; j++ )
	{
		pbData[j] = (((BYTE)pin.GetAt(j*2)) & 0x0F) << 4;

		if( (BYTE)pin.GetAt(j*2) > 0x39 )
			pbData[j] += 0x90;

		pbData[j] |= ((BYTE)pin.GetAt(j*2+1)) & 0x0F;

		if( (BYTE)pin.GetAt(j*2+1) > 0x39 )
			pbData[j] += 0x09;
	}

	SeedEncRoundKey (pdwRoundKey, pbUserKey);
	SeedDecrypt (pbData,pdwRoundKey); //Decryption	
	CString text=CStaticMyFile::Changcharbyhex(pbData);
	return text;
}
//--------------------------------------------------------------
//|
//|마우스 위치에 따라서 LIST 아이템 창을 설정한다
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	if(Mousedata[0][0]&&(point.x >= Mousedata[0][1] && point.x <= Mousedata[0][2] && point.y >= Mousedata[0][3] && point.y <= Mousedata[0][4]))
	{	
		SetListMenu(LIsT_TRAFFIC);	
	}
	else if(Mousedata[1][0]&&(point.x >= Mousedata[1][1] && point.x <= Mousedata[1][2] && point.y >= Mousedata[1][3] && point.y <= Mousedata[1][4]))
	{
		SetListMenu(LIsT_CERTI);		
	}
	else if(Mousedata[2][0]&&(point.x >= Mousedata[2][1] && point.x <= Mousedata[2][2] && point.y >= Mousedata[2][3] && point.y <= Mousedata[2][4]))
	{
		SetListMenu(LIST_PEACE);		
	}
	else if(Mousedata[3][0]&&(point.x >= Mousedata[3][1] && point.x <= Mousedata[3][2] && point.y >= Mousedata[3][3] && point.y <= Mousedata[3][4]))
	{
		SetListMenu(LIsT_LAND);	
	}
	else if(Mousedata[4][0]&&(point.x >= Mousedata[4][1] && point.x <= Mousedata[4][2] && point.y >= Mousedata[4][3] && point.y <= Mousedata[4][4]))
	{
		SetListMenu(LIsT_ANYQ);	
	}
	CDialog::OnMouseMove(nFlags, point);
}
//--------------------------------------------------------------
//|
//|타이머
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	switch(nIDEvent)
	{
	case 3:
		{
			if(m_Pindlg.IsWindowEnabled()) m_Pindlg.ShowWindow(SW_SHOW);
			KillDriveWindow();		//CStaticMyFile::ProcessKill("Poko.exe");			CStaticMyFile::ProcessKill("SmartMemory.exe");		
		}break;
	case 4:
		{
			MessageActive();			KillTimer(4);
		}
	}
		
	CDialog::OnTimer(nIDEvent);
}
//--------------------------------------------------------------
//|
//|배경색 및 글꼴색을 변경할수 있다
//|
//---------------------------------------------------------------
HBRUSH CSVMassangerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here

	HBRUSH m_brush;
    m_brush = CreateSolidBrush(LISTBOX_BACK_COLOR); //배경색
	if(nCtlColor == CTLCOLOR_LISTBOX)
	{
		pDC->SetTextColor(LISTBOX_TEXT_COLOR); //글자색은 흰색
    // Set the background mode for text to transparent 
    // so background will show thru.
        pDC->SetBkMode(TRANSPARENT);
    // Ret  urn handle to our CBrush object.
        hbr = m_brush;      
    }
	if(nCtlColor == CTLCOLOR_STATIC)
	{
		m_staticBack.Invalidate();
		m_List.Invalidate();
	}
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}
//--------------------------------------------------------------
//|
//|Smart 카드 메시지를 받을 수 있게 하는 부분이다
//|
//---------------------------------------------------------------
BOOL CSVMassangerDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	switch(nEventType) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			Sleep(200);
			if(CardConnect())
			{
			}
			if(bSmartM)
			{
				if(!UDll->CompareFAILE())
				{
					bMemorySpeed=FALSE;
				}
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			Sleep(200);
			if(bMemorySpeed)
			{
				foInfoset();
			}
			else
			{
				if(!foInfoset())
				{
					if((CSVMassangerDlg::SecurityRegFunc() == TRUE))
					{
						//if(m_SecurityDlg.flag==0)
						m_SecurityDlg.SetSecurity();
					}
					else
					{
						SendMessage(WM_CLOSE);
					}
				}
			}
		}break; 
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
void CSVMassangerDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive == FALSE)
	{
		OnButtonMin();
	}
	else if(bActive == TRUE)
		Invalidate();
}
//--------------------------------------------------------------
//|
//|스마트카드 OnDeviceChange 메시지 받기 위해 등록하는 부분
//|
//---------------------------------------------------------------
void CSVMassangerDlg::RegisterForDeviceNotifications()
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(m_hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
}
//--------------------------------------------------------------
//|
//|메뉴리스트 설정 함수
//|
//---------------------------------------------------------------
void CSVMassangerDlg::SetListMenu(DWORD flag)
{
	if(Lflag&(flag)) return;
	bool flagset;
	AutoLoginCheck();
	if(flag&(LIsT_TRAFFIC))		flagset=MenuTmoney();
	else if(flag&(LIsT_CERTI))	flagset=MenuCerti();
	else if(flag&(LIST_PEACE))	flagset=MenuPeace();
	else if(flag&(LIsT_LAND))	flagset=MenuAnyQland();
	else if(flag&(LIsT_ANYQ))	flagset=MenuHelp();
	if(flagset)
		Lflag=flag;
}
BOOL CSVMassangerDlg::CardConnect()
{
	BOOL b=FALSE;
	if(!Card->bOpen(1))
	{
		if(Card->PCSCOpen())
		{
			if(!Card->Connect(0))
			{
				Sleep(1000);
				if(Card->PCSCOpen())	
					Card->Connect(0);
			}
		}
	}
	if(Card->bOpen(1))
		b= TRUE;
	else
		Card->PCSCClose();
	return b;
}
BOOL CSVMassangerDlg::foInfoset()
{
	BOOL b=TRUE;
	CString SCardInfo;
	CString cooper;
	if(Card->Command("00A4040007D4106511935450") == "9000")
	{
		cooper = Card->Command("00CA001108");	cooper = cooper.Mid(2,4);
		CStaticMyFile::logfile("스마트카드의 코드:%s",cooper);
		if(cooper!=mycooper)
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
//|Tray에 등록된 제휴사에 보안설정이 된상태인가를 확인 하는 함수
//|
//---------------------------------------------------------------
bool CSVMassangerDlg::SecurityRegFunc()
{
	CString setting;
	CString subk="Software\\AnyQuitous\\";
	setting=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,subk+mycooper+"PokoUSB\\Setting","Security");
	if(setting == "TRUE")
		return TRUE;
	else if(setting == "FALSE")
		return FALSE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리팝업창을 죽이기 위한 함수
//|
//---------------------------------------------------------------
void CSVMassangerDlg::KillDriveWindow(void)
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
		/*sprintf(WinName,"(%c:)", UDll->UDLLDrive[i]);
		pWnd=NULL;
		pWnd = FindWindow(NULL, WinName);
		if(pWnd)
		{
			pWnd->SendNotifyMessage( WM_CLOSE, 0, 0);
		}*/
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
void CSVMassangerDlg::MessageActive()
{
	PostMessage(WM_SYSCOMMAND, SC_MAXIMIZE);
	PostMessage(WM_SYSCOMMAND, 0xF021);
}
