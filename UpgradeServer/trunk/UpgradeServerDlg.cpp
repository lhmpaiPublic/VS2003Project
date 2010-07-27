// UpgradeServerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "UpgradeServer.h"
#include "UpgradeServerDlg.h"
#include ".\\include\\lib_sock.h"
#include ".\\include\\lib_log.h"
#include ".\\include\\lib_common.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

typedef struct UPGRADE_INFO
{
	int	fd;
	int nItem;
	float nVerNo;
	CString strFilePath;
	CUpgradeServerDlg *dlg;
} UPGRADE_INFO;


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	CString m_sPGMName;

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
	virtual BOOL OnInitDialog();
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

BOOL CAboutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	////////////////////////////////////////////////////////
	// 프로그램 타이틀 설정
	////////////////////////////////////////////////////////
	m_sPGMName.Format(_T("%s %s"), PGM_NAME, VER_NO); 
	SetWindowText((LPCTSTR)m_sPGMName);

	////////////////////////////////////////////////////////
	// ADO Database연결
	////////////////////////////////////////////////////////
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

/////////////////////////////////////////////////////////////////////////////
// CUpgradeServerDlg dialog

CUpgradeServerDlg::CUpgradeServerDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUpgradeServerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUpgradeServerDlg)
		// NOTE: the ClassWizard will add member initialization here
	m_nPort		= 0;

	m_dFSSize	= 0.0;
	m_sVerNo	= _T("1.0");

	m_minWidth	= m_minHeight	= 0;
	m_bMinInfo  = false;

	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDI_MAIN_ICON);
	CoInitialize(NULL);  // COM관련 개체 초기화 


}

CUpgradeServerDlg::~CUpgradeServerDlg()
{

}


void CUpgradeServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUpgradeServerDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	DDX_Text(pDX,		IDC_ESERVPORT,		m_nPort);
	DDX_Text(pDX,		IDC_EDIT_FSSIZE,	m_dFSSize);
	DDX_Text(pDX,		IDC_EDIT_VERNO,		m_sVerNo);
	DDX_Control(pDX,	IDC_EDIT_SEND,		m_ctrlEditSendFile);
	DDX_Control(pDX,	IDC_LIST,			m_List);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CUpgradeServerDlg, CDialog)
	//{{AFX_MSG_MAP(CUpgradeServerDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
	ON_WM_GETMINMAXINFO()
	ON_WM_SIZE()
	ON_WM_SIZING()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_FILEOPEN, OnButtonFileopen)
	ON_EN_CHANGE(IDC_EDIT_VERNO, OnChangeEditVerno)
	ON_COMMAND(ID_MENU_ABOUT, OnMenuAbout)
	ON_COMMAND(ID_MENU_EXIT, OnMenuExit)
	ON_COMMAND(ID_MENU_OPEN, OnMenuOpen)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_ICON_NOTIFY, OnTrayNotification)
END_MESSAGE_MAP()

BEGIN_EASYSIZE_MAP(CUpgradeServerDlg)
	EASYSIZE(IDC_LIST, ES_BORDER, ES_BORDER, ES_BORDER, ES_BORDER, 0)
	
//	EASYSIZE(IDC_LIST_MAIN, ES_BORDER, ES_KEEPSIZE, ES_KEEPSIZE, ES_KEEPSIZE, 0)
END_EASYSIZE_MAP

/////////////////////////////////////////////////////////////////////////////
// CUpgradeServerDlg message handlers

void CUpgradeServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CUpgradeServerDlg::OnPaint() 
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
HCURSOR CUpgradeServerDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

BOOL CUpgradeServerDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
    if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) 
		return TRUE;
    if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_RETURN)
		return TRUE;
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CUpgradeServerDlg::OnClose() 
{
	//if(MessageBox("프로그램을 종료하시겠습니까?", PGM_NAME, MB_OKCANCEL|MB_ICONEXCLAMATION) == IDOK)
	//{
		//CDialog::DestroyWindow();
	//	OnOK();
	//	CDialog::OnClose();
	//}
	ShowWindow(SW_HIDE);
}

void CUpgradeServerDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
}

void CUpgradeServerDlg::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    CDialog::OnGetMinMaxInfo(lpMMI);

    if (m_bMinInfo)
    {
		lpMMI->ptMinTrackSize.x = m_minWidth;
		lpMMI->ptMinTrackSize.y = m_minHeight;
    }
}

void CUpgradeServerDlg::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);

	CRect rect;
	GetClientRect(&rect);

    if (m_bMinInfo == false) // first time
	{
		m_minWidth = rect.Width();
		m_minHeight = rect.Height();

        m_bMinInfo = true;
    }

	UPDATE_EASYSIZE;
}

void CUpgradeServerDlg::OnSizing(UINT fwSide, LPRECT pRect) 
{
	CDialog::OnSizing(fwSide, pRect);

	EASYSIZE_MINSIZE(m_minWidth,m_minHeight,fwSide,pRect);
}

void CUpgradeServerDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default

//	if(!m_bShow)	
//		ShowWindow(SW_HIDE);
	
	KillTimer(1);

	CDialog::OnTimer(nIDEvent);
}

BOOL CUpgradeServerDlg::OnInitDialog()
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
	//SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	////////////////////////////////////////////////////////
	// 프로그램 타이틀 설정
	////////////////////////////////////////////////////////
	m_sPGMName.Format(_T("%s %s"), PGM_NAME, VER_NO); 
	SetWindowText((LPCTSTR)m_sPGMName);
	
	m_nPort = PORT_NO;
	UpdateData(FALSE);

	m_hMutex = CreateMutex(NULL, FALSE, "PokoTray"); //do early
	
	if(GetLastError() == ERROR_ALREADY_EXISTS)
	{ 
		//MessageBox("이미 실행중입니다", "PokoUSB", MB_ICONSTOP);
		OnCancel();
		return FALSE; 
	}
	
	////////////////////////////////////////////////////////
	// ADO DB 연결
	////////////////////////////////////////////////////////
	DB_Init();

	if( ConnectDB(".\\PROGRAMDB.MDB"))
	{
		IsDBOpen = TRUE;
	}
    else
	{
		IsDBOpen = FALSE;
	}	
	
	////////////////////////////////////////////////////////
	// 버전번호 설정
	////////////////////////////////////////////////////////
	m_sVerNo = VER_NO;

	////////////////////////////////////////////////////////
	// Tray Icon 생성
	////////////////////////////////////////////////////////
     if (!m_TrayIcon.Create(this, WM_ICON_NOTIFY, PGM_NAME, NULL, IDR_MENU_MAIN))
		return FALSE;
	m_TrayIcon.SetIcon(IDI_MAIN_ICON);
	SetTimer(1, 1, NULL);

	//////////////////////////////////////
	// 소켓 서버 실행
	//////////////////////////////////////
	if(!StartSockServer())
	{
		OnCancel();
		return FALSE;
	}

	//////////////////////////////////////
	// LIST Control 설정
	//////////////////////////////////////
	// XListCtrl must have LVS_EX_FULLROWSELECT if combo boxes are used
	//m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT);
	m_List.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	// call EnableToolTips to enable tooltip display
	//m_List.EnableToolTips(TRUE);
	InitListCtrl(m_List);

	//////////////////////////////////////
	// WINDOW 크기 조정 초기화
	//////////////////////////////////////
	INIT_EASYSIZE;

	return TRUE;  // return TRUE  unless you set the focus to a control
}

///////////////////////////////////////////////////////////////////////////////
//
LRESULT CUpgradeServerDlg::OnTrayNotification(WPARAM wParam, LPARAM lParam)
{
	return m_TrayIcon.OnTrayNotification(wParam, lParam);
}

///////////////////////////////////////////////////////////////////////////////
// InitListCtrl
void CUpgradeServerDlg::InitListCtrl(CXListCtrl& list)
{
	// set column width according to window rect
	CRect rect;
	list.GetWindowRect(&rect);

	int w = rect.Width() - 2;
	//int colwidths[6] = { 8, 14, 12, 9, 8, 13 };	// sixty-fourths
	int colwidths[7] = { 10, 15, 15, 10, 10, 10, 5 };	// sixty-fourths

	TCHAR *	lpszHeaders[] = { _T("IP"),
							  _T("시작시간"),
							  _T("종료시간"),
							  _T("진행"),
							  _T("제휴사"),
							  _T("결과"),
							  _T(""),
							  NULL };
	int i;
	int total_cx = 0;
	
	LV_COLUMN lvcolumn;
	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// add columns
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)
			break;

		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;

		//lvcolumn.fmt = (i == 5) ? LVCFMT_CENTER : LVCFMT_LEFT;
		lvcolumn.fmt = LVCFMT_CENTER;
		
		lvcolumn.pszText = lpszHeaders[i];
		lvcolumn.iSubItem = i;
		
		lvcolumn.cx = (lpszHeaders[i+1] == NULL) ? w - total_cx - 2 : (w * colwidths[i]) / 70;
		
		total_cx += lvcolumn.cx;
		list.InsertColumn(i, &lvcolumn);
	}


	// create the image list from bitmap resource
	VERIFY(list.m_cImageList.Create(IDB_CHECKBOXES, 16, 3, RGB(255, 0, 255)));
	list.m_HeaderCtrl.SetImageList(&list.m_cImageList);

	// iterate through header items and attach the image list
	HDITEM hditem;

	for (i = 0; i < list.m_HeaderCtrl.GetItemCount(); i++)
	{
		hditem.mask = HDI_IMAGE | HDI_FORMAT;
		list.m_HeaderCtrl.GetItem(i, &hditem);
		hditem.fmt |=  HDF_IMAGE;

		//if (i == 0 || i == 4)
		//	hditem.iImage = XHEADERCTRL_UNCHECKED_IMAGE;
		//else
			hditem.iImage = XHEADERCTRL_NO_IMAGE;

		list.m_HeaderCtrl.SetItem(i, &hditem);
	}

	memset(&lvcolumn, 0, sizeof(lvcolumn));

	// set the format again - must do this twice or first column does not get set
	for (i = 0; ; i++)
	{
		if (lpszHeaders[i] == NULL)
			break;

		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM;
		
		//lvcolumn.fmt = (i == 1 || i == 5) ? LVCFMT_LEFT : LVCFMT_CENTER;
		lvcolumn.fmt = (i != 3 && i != 4) ? LVCFMT_LEFT : LVCFMT_CENTER;
		
		lvcolumn.iSubItem = i;
		list.SetColumn(i, &lvcolumn);
	}
}

void CUpgradeServerDlg::InsertListItem(int nItem, CString str)
{
	char sDateTime[128];

	lib_get_dtime(sDateTime);

	m_List.LockWindowUpdate();		// ***** lock window updates while filling list *****

	CString temp;
	temp.Format("%s", sDateTime);

	m_List.InsertItem(nItem,	str);

	m_List.SetItemText(nItem, 1, (LPCTSTR)temp);
	m_List.SetItemText(nItem, 2, "");
	m_List.SetItemText(nItem, 3, "");
	m_List.SetProgress(nItem, 3);
	m_List.SetItemText(nItem, 4, "");
	m_List.SetItemText(nItem, 5, "");

	ListView_SetItemState (m_List.GetSafeHwnd(),			// handle to listview
						   nItem,							// index to listview item
						   LVIS_FOCUSED | LVIS_SELECTED,	// item state
						   0x000F);
	
	m_List.EnsureVisible(nItem, FALSE);

	m_List.UnlockWindowUpdate();	// ***** unlock window updates *****
}

void CUpgradeServerDlg::UpdateProgressItem(int nItem, int pos)
{
	m_List.UpdateProgress(nItem, 3, (int)pos);

	if(pos == 100)
	{
		m_List.DeleteProgress(nItem, 3);
		m_List.SetItemText(nItem, 3, "Complete", RGB(0,0,255), RGB(255,255,255));
		//m_List.SetBold(nItem, 0, TRUE);
	}
}

void CUpgradeServerDlg::UpdateListItem(int nItem, int nRet)
{
	char sDateTime[128];
	CString sRet;
	extern CString cooper;

	if(nRet < 0)
	{
		sRet.Format(_T("오류 : %d"), nRet);
		m_List.SetItemText(nItem, 4, (LPCTSTR)cooper, RGB(255,0,0), RGB(255,255,255));
		m_List.SetItemText(nItem, 5, (LPCTSTR)sRet, RGB(255,0,0), RGB(255,255,255));
	}
	else 
	if(nRet == 1)
	{
		m_List.DeleteProgress(nItem, 3);
		sRet.Format(_T("최신버전"));
		m_List.SetItemText(nItem, 4, (LPCTSTR)cooper, RGB(255,0,0), RGB(255,255,255));
		m_List.SetItemText(nItem, 5, (LPCTSTR)sRet, RGB(0,255,0), RGB(255,255,255));
	}
	else
	{
		sRet.Format(_T("성공 : %d"), nRet);
		m_List.SetItemText(nItem, 4, (LPCTSTR)cooper, RGB(255,0,0), RGB(255,255,255));
		m_List.SetItemText(nItem, 5, (LPCTSTR)sRet, RGB(0,0,255), RGB(255,255,255));
	}

	lib_get_dtime(sDateTime);
	m_List.SetItemText(nItem, 2, (LPCTSTR)sDateTime);
}

void CUpgradeServerDlg::OnButtonFileopen() 
{
	// TODO: Add your control notification handler code here
	static char BASED_CODE szFilter[] = "All Files (*.*) | *.* ||";
	CFileDialog	dlg(TRUE, NULL, ".\\*.*", 0, szFilter, this);
	
	if(dlg.DoModal() == IDOK)
	{
		m_strFileToSend = dlg.GetPathName();        //선택된 파일의 파일명과 확장자 
		m_ctrlEditSendFile.SetWindowText(m_strFileToSend);
		UpdateData(FALSE);

		GetFileSize();
	}
}

void CUpgradeServerDlg::OnMenuAbout() 
{
	// TODO: Add your command handler code here
	CAboutDlg dlgAbout;
	dlgAbout.DoModal();	
}

void CUpgradeServerDlg::OnMenuExit() 
{
	// TODO: Add your command handler code here
	if(MessageBox("프로그램을 종료하시겠습니까?", PGM_NAME, MB_OKCANCEL|MB_ICONEXCLAMATION) == IDOK)
	{
		//CDialog::DestroyWindow();
		if (IsDBOpen)	m_pCON->Close();
		CoUninitialize();	 // COM관련 개체 해제
		OnOK();
		CDialog::OnClose();
	}	
}


void CUpgradeServerDlg::OnMenuOpen() 
{
	// TODO: Add your command handler code here
	ShowWindow(SW_SHOW);	
}


BOOL CUpgradeServerDlg::GetFileSize()
{
	CFile cfile;
	if(!cfile.Open(m_strFileToSend, CFile::modeRead))
		return FALSE;

	DWORD tmp;
	tmp = cfile.GetLength() ;
	// 소수점 세째 자리에서 반 올림..
	m_dFSSize = floor(100* ((double)tmp/1024.+.005) )/100;

	cfile.Close();

	//UpdateData(FALSE);

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// 소켓 서버 실행
/////////////////////////////////////////////////////////////////////////////
int CUpgradeServerDlg::StartSockServer()
{
	//////////////////////////////////////
	// TCP/IP 세팅
	//////////////////////////////////////
	WSAData WsaData;
	int ret = WSAStartup(0x0101, &WsaData);
	if( ret != 0 )
	{
		MessageBox("WSAStartup() : 프로그램을 실행할 수 없습니다!", PGM_NAME, MB_OK|MB_ICONSTOP);
		return FALSE;
	}

	//////////////////////////////////////
	// Socket Server Open
	//////////////////////////////////////
	m_iFd = SockOpenServer(m_nPort);
	if(m_iFd < 0)
	{
		MessageBox("SockOpenServer() : 서버를 실행할 수 없습니다!", PGM_NAME, MB_OK|MB_ICONSTOP);
		return FALSE;
	}
	else
	{
		//////////////////////////////////////
		// From CAT
		//////////////////////////////////////
		AfxBeginThread(Th_From_TCP_Proc, this);
	}

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// Client 접속시 처리
/////////////////////////////////////////////////////////////////////////////
UINT CUpgradeServerDlg::Th_From_TCP_Proc(LPVOID pParam)
{
	CUpgradeServerDlg* pDlg = (CUpgradeServerDlg* )pParam;

	int ret = 0;
	int listenfd=0, sfd=0;

	struct sockaddr_in fain;
	int st_len;

	int nTimeout = 5;

	listenfd = pDlg->m_iFd;

	while(1)
	{
		st_len = sizeof( struct sockaddr_in );
		sfd = accept( listenfd, (struct sockaddr*) &fain, &st_len);
		setsockopt(sfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&nTimeout, sizeof(nTimeout));
		setsockopt(sfd, SOL_SOCKET, SO_SNDTIMEO, (char *)&nTimeout, sizeof(nTimeout));	
		
		if ( sfd  < 0 )
		{
			//goto end;
			wrt_logfile("accept error [%d]--> [%s]", sfd, inet_ntoa(fain.sin_addr));
			closesocket(sfd);
			continue;
		}
		else
		{
			//thread_number++;

			UPGRADE_INFO upd_info;

			/////////////////////////////////////
			// file descriptor
			////////////////////////////////////
			upd_info.fd = sfd;

			extern CString strIPAddr;
			strIPAddr.Format(_T("%s"), inet_ntoa(fain.sin_addr));

			if(pDlg->m_List.GetItemCount() >= 1000)
			{
				pDlg->m_List.LockWindowUpdate();		// ***** lock window updates while filling list *****

				for(int i=0 ; i < pDlg->m_List.GetItemCount()-1 ; i++)
				{
					/*
					wrt_logfile("[%03d] [%15s] [%s] [%s] %s", i+1,
											   pDlg->m_List.GetItemText(i, 0),
											   pDlg->m_List.GetItemText(i, 1),
											   pDlg->m_List.GetItemText(i, 2),
											   pDlg->m_List.GetItemText(i, 4));
					*/					
					pDlg->m_List.DeleteItem(i);

				}

				pDlg->m_List.UnlockWindowUpdate();		// ***** unlock window updates *****
			}

			int nItem = pDlg->m_List.GetItemCount();
			pDlg->InsertListItem(nItem, strIPAddr);


			/////////////////////////////////////
			// Version #
			////////////////////////////////////
			upd_info.nItem = nItem;

			/////////////////////////////////////
			// List Item Row #
			////////////////////////////////////
			upd_info.nVerNo = (float)atof((LPCTSTR)pDlg->m_sVerNo);

			/////////////////////////////////////
			// 전송 파일명
			////////////////////////////////////
			//pDlg->m_ctrlEditSendFile.SetWindowText(pDlg->m_strFileToSend);
			//upd_info.strFilePath = pDlg->m_strFileToSend;

			/////////////////////////////////////
			// Dialog
			////////////////////////////////////
			upd_info.dlg = pDlg;

			CWinThread* pThread = AfxBeginThread(DoThread, 
												(LPVOID)&upd_info, 
												THREAD_PRIORITY_NORMAL, 
												0, 
												CREATE_SUSPENDED);
			pThread->ResumeThread();
			
			//SockClose(sfd);

			//thread_number--;
		}
	}

	SockClose(pDlg->m_iFd);
	pDlg->m_iFd = 0;

	ExitThread(0);

	return (0);
}

/////////////////////////////////////////////////////////////////////////////
// 파일 송신 처리
/////////////////////////////////////////////////////////////////////////////
UINT CUpgradeServerDlg::DoThread(LPVOID pParam)
{
	//제휴사 코드 (07.08.16)
	extern CString cooper; //(stdAfx.cpp)

	UPGRADE_INFO *upd_info = (UPGRADE_INFO *)pParam;

	CUpgradeServerDlg* pDlg = upd_info->dlg;

	int fd, ret=0, nErrFlag=-1;

	char sBuff[G_PACKET_SIZE+1];
	byte szFileBuff[G_PACKET_SIZE+1];
	
	LONG nRead;
	DWORD nFileSize;			// 총 파일 크기
	DWORD nSendFileSize;		// 현재까지 보내고 남아 있는 파일 크기

	CFile *cfile = NULL;		// 파일포인터

	fd = upd_info->fd;			// File Descriptor

	CString sDownFile;			// Download할 파일명

	float nVerNo = upd_info->nVerNo;

	int nItem = upd_info->nItem;// List Item Row #

	CString strFileToSend;

	///////////////////////////////////////////////////////////
	// #1-R : 파일 버전 정보 수신
	///////////////////////////////////////////////////////////
	memset(sBuff,	0x00,	sizeof(sBuff));
	ret = SockReceiveTimeOut(fd, sBuff, UDT_TIME_OUT);
	//ret = recv(fd, sBuff, sizeof(sBuff), 0);

	
	///////////////////////////////////////////////////////////
	// 제휴사 코드 식별
    ///////////////////////////////////////////////////////////
	cooper = sBuff;
	cooper = cooper.Left(5);

	WrieAddLog();
	
	wrt_logfile("#1-R : %s", sBuff);
	if(ret <= 0)
	{
		nErrFlag = -3;
		goto end;
	}
	
	sDownFile.Format("%s", sBuff);
	strFileToSend = pDlg->DBSearch(sDownFile);
	
	////////////////////////////////////////////////////////
	// #1-S : 전송할 파일이 없는 경우 종료
	////////////////////////////////////////////////////////
	if(strFileToSend.GetLength() == 1)
	{
		ret = send(fd, sBuff, strlen(sBuff), 0);
		wrt_logfile("#1-S : %s", sBuff);
		nErrFlag = 1;
		goto end;
	}


	///////////////////////////////////////////////////////
	//UI화일명 표시
	///////////////////////////////////////////////////////
	strFileToSend.Format(_T("%s"), pDlg->m_strFileToSend);
	pDlg->UpdateFileName();	

	////////////////////////////////////////////////////////
	// 파일 설정
	////////////////////////////////////////////////////////
	cfile = new CFile(strFileToSend, CFile::modeRead | CFile::shareDenyNone);
	if(cfile == NULL)
	{
		nErrFlag = -1;
		goto end;
	}

	strFileToSend = cfile->GetFileName();
	memset(szFileBuff,	0x00,	sizeof(szFileBuff));

	///////////////////////////////////////////////////////////
	// #1-S :  버전 + 파일 크기(10) +  + 파일명 송신 
	///////////////////////////////////////////////////////////
	

	nFileSize = (long)cfile->GetLength();
	nSendFileSize = 0;

	memset(sBuff,	0x00,	sizeof(sBuff));
	wsprintf(sBuff, "%s_%s%010d%s", pDlg->g_strFileType, pDlg->g_strFileVer, nFileSize,  strFileToSend);

	
	ret = send(fd, sBuff, strlen(sBuff), 0);
	wrt_logfile("#1-S : %s", sBuff);
	if(ret <= 0)
	{
		nErrFlag = -6;
		goto end;
	}

	while(TRUE)
	{
		///////////////////////////////////////////////////////////
		// #3-R : 파일 크기 송신 성공 여부
		///////////////////////////////////////////////////////////
		memset(sBuff,		0x00,	sizeof(sBuff));
		ret = SockReceiveTimeOut(fd, sBuff, UDT_TIME_OUT);
		//ret = recv(fd, sBuff, sizeof(sBuff), 0);
		wrt_logfile("#2-R : %s", sBuff);
		if(ret <= 0)
		{
			nErrFlag = -7;
			goto end;
		}
		
		if(sBuff[0] == 'H' || sBuff[0] == 'D')
		{
			nRead = cfile->Read(szFileBuff,G_PACKET_SIZE); 
			
			if(nRead <= 0)
			{
				cfile->Close();
				delete cfile;
				cfile = NULL;

				nErrFlag = 0;
				break;
			}
			memset(sBuff,	0x00,		sizeof(sBuff));
			memcpy(sBuff,	szFileBuff,	nRead);
		
			///////////////////////////////////////////////////////////
			// #4-S : 파일 송신 
			///////////////////////////////////////////////////////////
			ret = send(fd, sBuff,	nRead,	0);
			wrt_logfile("#2-S : %d", ret);
			if(ret <= 0)
			{
				nErrFlag = -8;
				goto end;
			}

			nSendFileSize += nRead; 
			double pos = (double)(nSendFileSize)/nFileSize*100;

			pDlg->UpdateProgressItem(nItem, (int)pos);

		}
		else 
		if(sBuff[0] == 'T')
		{
			cfile->Close();
			delete cfile;
			cfile = NULL;

			nErrFlag = 0;
			break;
		}
	}
end:

	if(cfile != NULL)
	{
		cfile->Close();
		delete cfile;
		cfile = NULL;
	}

	pDlg->UpdateListItem(nItem, nErrFlag);

	SockClose(fd);

	ExitThread(0);

	return 1;
}

void CUpgradeServerDlg::OnChangeEditVerno() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if(m_sVerNo.GetLength() >= 1)
	{
		if(!lib_isDecimal((LPCTSTR)m_sVerNo))
		{
			MessageBox("버전번호는 숫자입니다!", PGM_NAME, MB_OK|MB_ICONSTOP);
			m_sVerNo = m_sVerNo.Right(m_sVerNo.GetLength()-1);
			UpdateData(FALSE);
		}
	}
}

void CUpgradeServerDlg::DB_Init()
{
	 m_pCON = NULL; // 연결 포인터
	 m_pRS = NULL;   // 레코드셋 포인터
	 m_pCOM = NULL;    // 명령 포인터
	 IsDBOpen = FALSE;

    m_pCON.CreateInstance(__uuidof(Connection));
    m_pRS.CreateInstance(__uuidof(Recordset));
	m_pCOM.CreateInstance(__uuidof(Command));
}


BOOL CUpgradeServerDlg::ConnectDB(CString strFilePath)
{
	CString strDBPath;
	strDBPath = "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + strFilePath;
    _bstr_t strConnect(strDBPath);
	CString pass("1234");
	_bstr_t bstrpass(pass);
	try
	{	
    	m_pCON->Open(strConnect,"",bstrpass, adConnectUnspecified);
	}
	catch(...)
	{
		return FALSE;
	}

	return TRUE;
}


CString CUpgradeServerDlg::Convert_Variant_To_String(_variant_t &varString)
{
    if (varString.vt == VT_BSTR)
    {
        _bstr_t bstrString = (_bstr_t)varString;
        return  (LPTSTR)bstrString;
    }
    return "";
}

BOOL CUpgradeServerDlg::SendFileSetting(CString szUVer,CString sFName,CString sFVer)
{
	//////////////////////////////////////
	// 기본 파일 설정
	//////////////////////////////////////
	CString szType;
	CString szVer;
	CString szTemp;

	szType = szUVer;
	szVer  = sFVer;
	
	m_strFileToSend.Format(_T(".\\%s\\%s\\%s"),szType,szVer,sFName);
	g_strFileVer  = sFVer;
	g_strFileName = sFName;
	g_strFileType = szType;

	/*
	if(!GetFileSize())
	{
		CString sMsg;
		sMsg.Format(_T("%s 가 존재하지 않습니다!"), (LPCTSTR)m_strFileToSend);
		MessageBox((LPCTSTR)sMsg, PGM_NAME, MB_OK|MB_ICONSTOP);
		OnCancel();
	}
	*/
	return TRUE;
}


CString CUpgradeServerDlg::DBSearch(CString szFileName)
{
	if (!IsDBOpen) 
	{
		AfxMessageBox("DB연결이 안되었습니다.!!");
		return "1";
	}
	
	CString sQuery;
	CString sFileType;
	CString sFileVer;
	
	
	sFileType = szFileName.Mid(0,5);
	sFileVer  = szFileName.Mid(6,6);
	m_pCOM->ActiveConnection = m_pCON;
	sQuery.Format("Select * From PROG_INFO where PROG_TYPE ='%s' and PROG_VERSION > '%s' order by PROG_VERSION DESC", 
		          sFileType, sFileVer);
	m_pCOM->CommandText = _bstr_t(sQuery);
    m_pRS = m_pCOM->Execute(NULL,NULL,adCmdText);	

	if(m_pRS->adoEOF)		
	{
		//AfxMessageBox("데이타 없음!!");
		return "1";
	}		

	_variant_t fldItem01, fldItem02;	

    int     intFieldCount;
	intFieldCount = 1;
	while(!m_pRS->adoEOF)
	{	
		fldItem01 = m_pRS->Fields->GetItem("PROG_VERSION")->GetValue();
		fldItem02 = m_pRS->Fields->GetItem("PROG_NAME")->GetValue();
		
		g_strFileVer  = Convert_Variant_To_String(fldItem01);
		g_strFileName = Convert_Variant_To_String(fldItem02);

		m_pRS->MoveNext();
		break;
	}
	m_pRS->Close();	
	
	//////////////////////////////////////////
	// 전송 파일명 설정
	//////////////////////////////////////////
	SendFileSetting( sFileType , g_strFileName, g_strFileVer);
	return g_strFileName;
}

void CUpgradeServerDlg::UpdateFileName()
{
	m_ctrlEditSendFile.SetWindowText(m_strFileToSend);
	//UpdateData(false);
}
