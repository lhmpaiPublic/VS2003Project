// SVMassangerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "HoverButton.h"
#include "staticmyfile.h"
#include <ShellAPI.h>
#include <dbt.h>
#include "PCSCControl.h"	// Added by ClassView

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
	m_ButtonOK.LoadBitmap(IDB_BUTTON_OK);
	m_ButtonOK.SetWindowPos(NULL, 229, 396, 88, 25, SWP_NOZORDER);
	m_StaticAbout.SetWindowPos(NULL, 45, 85, 236, 13, SWP_NOZORDER);
	
	// TODO: Add extra initialization here	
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

/////////////////////////////////////////////////////////////////////////////
// CSVMassangerDlg dialog

CSVMassangerDlg::CSVMassangerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSVMassangerDlg::IDD, pParent),
	mycooper("0000"),
	autologin(FALSE),
	Lflag(LIsT_NON),
	seconmenuidx(0),
	flag(0),
	m_Pindlg(this),
	//m_PopupDlg(this),
	m_PopCustomDlg(this),
	m_PopPointDlg(this),
	m_PopCardDlg(this),
	m_PopInquDlg(this),
	m_PopCertiGuide(this),
	m_PopSecuOptDlg(this),
	m_PopSecuDlg(this),
	m_PopCardInfoDlg(this),
	m_PopAutoLoginDlg(this),
	m_PopMemoryDlg(this),
	GL(NULL),
	m_hMutex(NULL)
{
	//{{AFX_DATA_INIT(CSVMassangerDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	CStaticMyFile::logfile("생성자:%d=>%s",osi.dwMajorVersion, osi.dwMajorVersion == 6 ? "VISTA":"XP");
}

void CSVMassangerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSVMassangerDlg)
	DDX_Control(pDX, IDC_STATIC_BACK, m_staticBack);
	DDX_Control(pDX, IDC_BUTTON_TMONEY, m_ButtonTm);
	DDX_Control(pDX, IDC_BUTTON_PEACE, m_ButtonPeace);
	DDX_Control(pDX, IDC_BUTTON_CERTI, m_ButtonCerti);
	DDX_Control(pDX, IDC_BUTTON_ANYQLAND, m_ButtonAnyq);
	DDX_Control(pDX, IDC_BUTTON_MIN, m_ButtonMin);
	DDX_Control(pDX, IDC_BUTTON_HELP, m_ButtonHelp);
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
#define  LOGINURL "http://t-money.co.kr/PubOpenServlet?tc=sscp.web.newpub.common.cmd.RetrieveMemberUSBLoginCmd&param="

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
		strAboutMenu.LoadString(IDS_ABOUTBOX);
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
	m_hMutex = CreateMutex(NULL, FALSE, "PokoUSB"); //do early
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		OnCancel();		return FALSE; 
	}
	BOOL Destroy=TRUE;
	PCSCControl* Card=new PCSCControl;
	if(Card)
	{
		GL= new GLDATA(Card);
		if(GL)
		{
			if(CardConnect())
				if(foInfoset())
				{
					Destroy=FALSE;
				}
		}
	}
	if(Destroy)
	{
		OnCancel(); return FALSE;
	}	
	GL->nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
	GL->nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
	GL->LoginUrl = LOGINURL;
	m_bIsTrayIcon = FALSE;
	m_PinDlgflag = FALSE;

	RECT rc;
	GetWindowRect(&rc);
	SVrc.width=rc.right-rc.left;
	SVrc.heigth=rc.bottom-rc.top;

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

	////////////////////////////// Button Position Fix ////////////////////////////
	m_ButtonMin.SetWindowPos(NULL, 270, 422, 329, 442, SWP_NOZORDER|SWP_NOREPOSITION);
	m_staticBack.SetWindowPos(NULL, 12, 100, 175, 140, NULL);
	
	////////////////////////////////// Program Mutex ///////////////////////////////
   	RegisterForDeviceNotifications();
		////////////////////////////// Card Existence Check ///////////////////////////

	SetWindowText("MainPlug");
	m_PopInquDlg.Create(CPopInquiryDlg::IDD,this);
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

	m_List.AddIcon(IDI_SEC_LOCK);    //security 0
	m_List.AddIcon(IDI_SEC_UNLOCK);  
	m_List.AddIcon(IDI_ANY_PLUGHELP);  //anyq  2
	m_List.AddIcon(IDI_ANY_LICEN);  
	m_List.AddIcon(IDI_ANY_VISION);  
	m_List.AddIcon(IDI_ANY_FAQ);  
	m_List.AddIcon(IDI_ANY_ANYQINFO);  
	m_List.AddIcon(IDI_ANY_HOME);  
	m_List.AddIcon(IDI_ANY_BOOST);
	m_List.AddIcon(IDI_PUB_CERTIFIND);   //public 9
	m_List.AddIcon(IDI_PUB_CERTIGUIDE);  
	m_List.AddIcon(IDI_HOM_1);				// home 11
	m_List.AddIcon(IDI_HOM_2);
	m_List.AddIcon(IDI_HOM_3);
	m_List.AddIcon(IDI_HOM_4);
	m_List.AddIcon(IDI_HOM_5);
	m_List.AddIcon(IDI_HOM_6);
	m_List.AddIcon(IDI_HOM_7);
	m_List.AddIcon(IDI_HOM_8);
	m_List.AddIcon(IDI_GEN_CHARGE);  //19
	m_List.AddIcon(IDI_GEN_INQUIRY);
	m_List.AddIcon(IDI_GEN_TMILEAGE); 
	m_List.AddIcon(IDI_GEN_CARD);  
	m_List.AddIcon(IDI_GEN_COUSTOM); 
	m_List.AddIcon(IDI_GEN_ANYBIZ); 
	m_List.AddIcon(IDI_GEN_AUTOLOG); 
	m_List.AddIcon(IDI_GEN_FREE);  
	m_List.AddIcon(IDI_GEN_DEMO);  
	m_List.AddIcon(IDI_GEN_SHARE);  
	m_List.AddIcon(IDI_GEN_RECHARGE); 
	m_List.AddIcon(IDI_GEN_GUIDE); 
	//////////////////////////// BitMap Menu Button 설정 /////////////////////////////
	m_ButtonTm.LoadBitmap(IDB_BUTTON_INTERMONEY);
	m_ButtonCerti.LoadBitmap(IDB_BUTTON_PUBLIC);
	m_ButtonPeace.LoadBitmap(IDB_BUTTON_COMSECURITY);
	m_ButtonAnyq.LoadBitmap(IDB_BUTTON_ANYQTOWN);
	m_ButtonHelp.LoadBitmap(IDB_BUTTON_HELP);
	m_ButtonMin.LoadBitmap(IDB_BUTTON_EXIT);

	/////////////////////////// Secu Program과 Pin 번호 할당 ////////////////////////
	SetTimer(3,1000,NULL);
	CString SecuOpt;
	SecuOpt = AfxGetApp()->GetProfileString("Setting", "Security");
	if(SecuOpt == "TRUE")
	{
		CString te=AfxGetApp()->GetProfileString("Setting", "TempPin");
		CString pincheck=PinDeCrypt(te);
		if(m_Pindlg.PinLogin(pincheck) == TRUE)
		{
			m_Pindlg.m_exitflag = TRUE;
		}
	}
	else if(SecuOpt == "FALSE")
	{
		m_Pindlg.SetWindowPos(&CWnd::wndTop,GL->nDesktopWidth/2-125,GL->nDesktopHeight/2-75,255,155,SWP_NOZORDER|SWP_NOREPOSITION); // 최상위 메뉴.
		m_Pindlg.m_PinControl.SetFocus();    // 핀입력창을 기본으로 설정.
		m_Pindlg.ShowWindow(SW_SHOW);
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
		SetFocus();
		SetForegroundWindow();
		////////////////////////////// Background Image Draw ///////////////////////////
		if(m_staticBack.m_bIsPlaying == FALSE)
			if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF4),_T("GIF")))
				m_staticBack.Draw();
		SetWindowPos(NULL,SVrc.x,SVrc.y,SVrc.width,SVrc.heigth,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_SHOW);
		SetTimer(4, 200, NULL);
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
	nid.hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME); // 아이콘 로드	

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

/*	switch(m_List.GetCurSel() + seconmenuidx)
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
	}*/
	
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}
//--------------------------------------------------------------
//|
//|교통 아이템
//|
//---------------------------------------------------------------
void CSVMassangerDlg::MenuTmoney()
{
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
		if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF3),_T("GIF")))
			m_staticBack.Draw();
	}
	//팝업 Close
	DlgHide();
	m_List.AddString(STRING_TRAFFIC_1, 11);
	m_List.AddString(STRING_TRAFFIC_2, 12);
	m_List.AddString(STRING_TRAFFIC_3, 13);
	m_List.AddString(STRING_TRAFFIC_4, 14);
	m_List.AddString(STRING_TRAFFIC_5, 15);
	m_List.AddString(STRING_TRAFFIC_6, 16);
	m_List.AddString(STRING_TRAFFIC_7, 17);
}
//--------------------------------------------------------------
//|
//|공인증서 관련 UI
//|
//---------------------------------------------------------------
void CSVMassangerDlg::MenuCerti()
{
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)

	{
		m_List.DeleteString(0);
	}
	m_staticBack.UnLoad();
	if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF1),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	//리스트 output
	m_List.AddString(STRING_KICA, 9);
	m_List.AddString("공인인증서 가이드", 10);
}
//--------------------------------------------------------------
//|
//|컴퓨터 보안 설정 메뉴
//|
//---------------------------------------------------------------
void CSVMassangerDlg::MenuPeace()
{
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)

	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF2),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	m_List.AddString("환경 설정", 0);
	m_List.AddString("보안 가이드", 1);
}
//--------------------------------------------------------------
//|
//|제휴사 메뉴
//|
//---------------------------------------------------------------
void CSVMassangerDlg::MenuAnyQland()
{
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF6),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	m_List.AddString(STRING_ENTERPRISE_1, 11);
	m_List.AddString(STRING_ENTERPRISE_2, 12);
	m_List.AddString(STRING_ENTERPRISE_3, 13);
	m_List.AddString(STRING_ENTERPRISE_4, 14);
	m_List.AddString(STRING_ENTERPRISE_5, 15);
	m_List.AddString(STRING_ENTERPRISE_6, 16);
	m_List.AddString(STRING_ENTERPRISE_7, 17);
	m_List.AddString(STRING_ENTERPRISE_8, 18);
}
//--------------------------------------------------------------
//|
//|ANYQ 정보및 도우미
//|
//---------------------------------------------------------------
void CSVMassangerDlg::MenuHelp()
{
	int nCount=m_List.GetCount();
	for(int i=0;i<nCount;i++)
	{
		m_List.DeleteString(0);
	}	
	m_staticBack.UnLoad();
	if(m_staticBack.Load(MAKEINTRESOURCE(IDR_GIF5),_T("GIF")))
		m_staticBack.Draw();
	//팝업 Close
	DlgHide();
	m_List.AddString(STRING_ANYQ_SURPORT, 2);
	m_List.AddString("PokoUSB 정보 조회", 3);
	m_List.AddString(STRING_ANYQ_NEWGOODS, 4);
	m_List.AddString(STRING_ANYQ_PAQ, 5);
	m_List.AddString("애니큐 정보", 6);
	m_List.AddString(STRING_ANYQ_ANYQ, 7);
	m_List.AddString("Memory Boost", 8);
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

	switch(idx = seconmenuidx + m_List.GetCurSel())
	{
	case 0 : 
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_1;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 1 : 
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_2;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 2 :
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_3;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 3 : 
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_4;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 4 : 
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_5;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 5 :
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_6;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 6 :
		{
			OnButtonMin();	

			Url = URL_TRAFFIC_7;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 10 : // 공인 인증서 조회
		{
			Url = URL_KICA;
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
			Url = URL_ENTERPRISE_1;
			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 31 :
		{
			OnButtonMin();

			Url = URL_ENTERPRISE_2;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 32 :
		{
			OnButtonMin();	

			Url = URL_ENTERPRISE_3;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 40 : //Plug 도우미 메뉴
		{
			Url = URL_SURPORT;
			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 41 :
		{
			m_PopCardInfoDlg.DoModal();
		}	break;
	case 42 :
		{
			Url = URL_NEWGOODS;
			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);	
		}	break;
	case 43 :
		{
			Url = URL_PAQ;
			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 44 :
		{
			CAboutDlg dlg;
			if(m_staticBack.m_bIsPlaying == TRUE)
				m_staticBack.Stop();

			dlg.DoModal();
		}	break;
	case 45 :
		{
			Url = URL_ANYQ;

			ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 46 :
		{
			m_PopMemoryDlg.DoModal();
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
		SetFocus();
		SetForegroundWindow();
		flag = FALSE;	SetWindowPos(NULL,SVrc.x,SVrc.y,SVrc.width,SVrc.heigth,SWP_NOZORDER|SWP_NOREPOSITION);
		ShowWindow(SW_SHOW);		SetTimer(4, 200, NULL);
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

		//m_PopupDlg.DestroyWindow();
		m_Pindlg.DestroyWindow();
		m_PopAutoLoginDlg.DestroyWindow();
		m_PopCardDlg.DestroyWindow();
		m_PopCardInfoDlg.DestroyWindow();
		m_PopCertiGuide.DestroyWindow();
		m_PopCustomDlg.DestroyWindow();
		m_PopInquDlg.DestroyWindow();
		m_PopPointDlg.DestroyWindow();
		m_PopSecuDlg.DestroyWindow();
		m_PopSecuOptDlg.DestroyWindow();
		m_PopMemoryDlg.DestroyWindow();
		KillTimer(2);
		KillTimer(1);
		if(m_hMutex)
		{ 
			ReleaseMutex(m_hMutex);	CloseHandle(m_hMutex); m_hMutex=NULL;
		}
	}

	if(GL->Card)
	{
		if(GL->Card->bOpen())
			GL->Card->PCSCClose();	delete GL->Card;
	}
	if(GL)
		delete GL;
	CString SecuOpt;
	SecuOpt = AfxGetApp()->GetProfileString("Setting", "Security");
	if(SecuOpt == "FALSE")
	{
		AfxGetApp()->WriteProfileString("Setting", "TempPin", "");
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
//	GL->Card->PCSCClose();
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
		if(!GL->Card->bOpen(1))
			return;
		GL->Card->Command("00A4040007D4106511935450");
		if(GL->Card->Command("0020008108" + GL->externpin) == "9000")
		{
			int i;
			CString rst = "" , different = "";
			rst = GL->Card->Command("00B2011434");
			if(rst.Mid(4, 4) != "0000")
			{
				///////////////////////////// ID Pass 카드에서 받아오기 //////////////////////////
				CString data = "", id = "", pass = "";
				GL->Card->Command("00A4040007D4106511935450");
				if(GL->Card->Command("0020008108" + GL->externpin) == "9000")
				{
					CString rst = "", different;
					rst = GL->Card->Command("00B2011434");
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
						GL->ID = id;
					}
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
						GL->Password = pass;
					}
				}
				GL->bAutologinCheck = TRUE;  //Auto Login 설정
			}
			autologin = TRUE;
//			GL->Card->PCSCClose();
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
	CStaticMyFile::ProcessKill("SmartMemory.exe");
	NOTIFYICONDATA  nid;
	nid.cbSize = sizeof(nid);
	nid.hWnd = m_hWnd; // 메인 윈도우 핸들
	nid.uID = IDR_MAINFRAME;

	// 작업 표시줄(TaskBar)의 상태 영역에 아이콘을 삭제한다.
	Shell_NotifyIcon(NIM_DELETE, &nid);
}
//--------------------------------------------------------------
//|
//|seedx 알고리즘으로 보안 데이타를 저장한다
//|
//---------------------------------------------------------------
#include "seedx.h"
CString CSVMassangerDlg::PinDeCrypt(CString pin)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];

	memset(pbData,0,sizeof(BYTE)*32);
	for( int i = 0 ; i <= 31 ; i++)
		pdwRoundKey[i] = 0x30;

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
	char text[256];
	sprintf(text,"%s", pbData);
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
	if(point.x >= 190 && point.x <= 330 && point.y >= 120 && point.y <= 155)
	{	
		SetListMenu(LIsT_TRAFFIC);		seconmenuidx = 0;
	}
	else if(point.x >= 190 && point.x <= 330 && point.y >= 164 && point.y <= 195)
	{
		SetListMenu(LIsT_CERTI);		seconmenuidx = 10;
	}
	else if(point.x >= 190 && point.x <= 330 && point.y >= 203 && point.y <= 235)
	{
		SetListMenu(LIST_PEACE);		seconmenuidx = 20;
	}
	else if(point.x >= 190 && point.x <= 330 && point.y >= 285 && point.y <= 315)
	{
		SetListMenu(LIsT_LAND);		seconmenuidx = 30;
	}
	else if(point.x >= 190 && point.x <= 330 && point.y >= 320 && point.y <= 355)
	{
		SetListMenu(LIsT_ANYQ);		seconmenuidx = 40;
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
			KillDriveWindow();		CStaticMyFile::ProcessKill("Poko.exe");			CStaticMyFile::ProcessKill("SmartMemory.exe");		
		}break;
	case 4:
		{
			SetListMenu(LIsT_LAND);			seconmenuidx = 30;			KillTimer(4);
		}
	default:
		break;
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
			if(!GL->Card->bOpen(1))
				if(CardConnect()) 
					if(foInfoset())
					{}
					
		if(Boost)		
			if(!Myglobal->CompareFAILE())
			{
				Boost=FALSE;
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			if(Myglobal->CompareFAILE())
			{
				Sleep(200);
				if(!Boost)
				{
					if(SecurityRegFunc() == TRUE)
					{
						char ph[256];
						GetCurrentDirectory(256,ph);
						strcat(ph,"\\");
						strcat(ph,mycooper+"Security.e");
						CStaticMyFile::logfile("보안설정=>%s호출",ph);
						if(CStaticMyFile::FindFileAndFolder(ph))
						{
							PROCESS_INFORMATION ProcessInfo; 
							::CreateProcess(ph, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);	
							WaitForInputIdle(ProcessInfo.hProcess, 100);
							if(ProcessInfo.hProcess)
								CloseHandle( ProcessInfo.hProcess );
							if(ProcessInfo.hThread)
								CloseHandle( ProcessInfo.hThread );
						}
					}
					SendMessage(WM_CLOSE);
				}
			}
			if(!foInfoset())
			{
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
	Lflag=flag;
	AutoLoginCheck();
	if(Lflag&(LIsT_TRAFFIC))		MenuTmoney();
	else if(Lflag&(LIsT_CERTI))		MenuCerti();
	else if(Lflag&(LIST_PEACE))		MenuPeace();
	else if(Lflag&(LIsT_LAND))		MenuAnyQland();
	else if(Lflag&(LIsT_ANYQ))		MenuHelp();
}
//--------------------------------------------------------------
//|
//|SmartCard 컨넥션까지
//|
//---------------------------------------------------------------
BOOL CSVMassangerDlg::CardConnect()
{
	BOOL b=FALSE;
	if(!GL->Card->bOpen(1))
		if(GL->Card->PCSCOpen())	
			if(!GL->Card->Connect(0))
			{
				Sleep(1000);
				if(GL->Card->PCSCOpen())	
					GL->Card->Connect(0);
			}
	if(GL->Card->bOpen(1))
		b= TRUE;
	else
		GL->Card->PCSCClose();
	return b;
}
//--------------------------------------------------------------
//|
//|스마트 카드와 접속하여 데이타를 가지고 온다(기본으로 제휴사 코드)
//|
//---------------------------------------------------------------
BOOL CSVMassangerDlg::foInfoset()
{
	BOOL b=TRUE;
	CString SCardInfo;
	CString cooper;
	mycooper = CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\Poko\\Setting","Cooper");
	CStaticMyFile::logfile("제휴사코드:%s",mycooper);
	if(GL->Card->Command("00A4040007D4106511935450") == "9000")
	{
		cooper = GL->Card->Command("00CA001108");	cooper = cooper.Mid(2,4);
		CStaticMyFile::logfile("스마트카드의 코드:%s",cooper);
		if(cooper!=mycooper)
		{
			GL->Card->PCSCClose(); b= FALSE;
		}
	}
	else
	{
		GL->Card->PCSCClose(); b= FALSE;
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
		sprintf(WinName,"SmartMemory (%c:)", 'E'+i);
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