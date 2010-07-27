// TCPClientDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "TCPClient.h"
#include "TCPClientDlg.h"
#include "staticmyfile.h"
#include ".\tcpclientdlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// 대화 상자 데이터
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원

// 구현
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CTCPClientDlg 대화 상자



CTCPClientDlg::CTCPClientDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTCPClientDlg::IDD, pParent),
	loopstop(0),
	hReadEvent(NULL),
	hEditSend(NULL),
	hOkButton(NULL),
	hOkButton2(NULL),
	hEditrecv(NULL),
	hWriteEvent(NULL),
	hThread(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTCPClientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTCPClientDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_B_CONNECT, OnBnClickedBConnect)
	ON_BN_CLICKED(IDC_B_DISCONNECT, OnBnClickedBDisconnect)
	ON_BN_CLICKED(IDC_B_REMOVE, OnBnClickedBRemove)
	ON_BN_CLICKED(IDC_ENABLE, OnBnClickedEnable)
	ON_BN_CLICKED(IDC_DISABLE, OnBnClickedDisable)
END_MESSAGE_MAP()


// CTCPClientDlg 메시지 처리기

BOOL CTCPClientDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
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

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	hEditrecv=GetDlgItem(IDC_E_RECVDATA);
	hEditSend=GetDlgItem(IDC_E_SENDDATA);
	hOkButton=GetDlgItem(IDC_ENABLE);
	hOkButton->EnableWindow(FALSE);
	hOkButton2=GetDlgItem(IDC_DISABLE);
	hOkButton2->EnableWindow(FALSE);
	hDisConnectButton=GetDlgItem(IDC_B_DISCONNECT);
	hDisConnectButton->EnableWindow( FALSE);
	hConnetButton=GetDlgItem(IDC_B_CONNECT);
	
	::SetDlgItemText(m_hWnd,IDC_IPADDRESS, "127.0.0.1");
	::SetDlgItemText(m_hWnd,IDC_E_PORT, "25000");
	::SetDlgItemText(m_hWnd,IDC_E_SENDDATA, "1SPORT");
	::SetDlgItemText(m_hWnd,IDC_E_SENDDATA2, "0SPORT");
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

void CTCPClientDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CTCPClientDlg::OnPaint() 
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
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CTCPClientDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CTCPClientDlg::DisplayText(char* fmt,...)
{
	va_list arg;
	va_start(arg,fmt);
	char cbuf[BUFSIZE+256];
	vsprintf(cbuf,fmt, arg);
	int nLength=hEditrecv->GetWindowTextLength();
	hEditrecv->SendMessage(EM_SETSEL,nLength, nLength);
	hEditrecv->SendMessage( EM_REPLACESEL, FALSE, (LPARAM)cbuf);
	va_end(arg);
}

void CTCPClientDlg::err_quit(char* msg)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,WSAGetLastError(),MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	::MessageBox(NULL, (LPCTSTR)lpMsgBuf, msg, MB_ICONERROR);
	LocalFree(lpMsgBuf);
	exit(-1);
}

void CTCPClientDlg::err_display(char* msg)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,WSAGetLastError(),MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	DisplayText("[%s] %s",msg,(LPCTSTR)lpMsgBuf);
	LocalFree(lpMsgBuf);
}

int CTCPClientDlg::recvn(SOCKET s, char* buf, int len , int flags)
{
	int received;
	char *ptr=buf;
	int left = len;
	while(left>0)
	{
		received=recv(s,ptr,left, flags);
		if(received==SOCKET_ERROR)
			return SOCKET_ERROR;
		else if(received==0)
			break;
		left-= received;
		ptr += received;
	}
	return (len-left);
}

//--------------------------------------------------------------
//|
//|디바이스체크 Thread 함수
//|
//---------------------------------------------------------------
DWORD WINAPI CTCPClientDlg::ClientMain(LPVOID param)
{
	CStaticMyFile::logfile("쓰래드-------------------------------------------------시작");
	CTCPClientDlg* d=(CTCPClientDlg*)param;
	//루프함수
	d->loop();
	closesocket(d->sock);
	CStaticMyFile::logfile("쓰래드-------------------------------------------------종료");
	return 0;
}
BOOL CTCPClientDlg::SetLoop()
{
	if(hWriteEvent==NULL)
	{
		DWORD ThreadId=NULL; loopstop=false;
		hWriteEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
		hReadEvent=CreateEvent(NULL, FALSE, TRUE, NULL);
		hThread = CreateThread(NULL, 0,ClientMain, (PVOID)this, 0, &ThreadId);
		return TRUE;
	}
	return FALSE;
}
BOOL CTCPClientDlg::dataLoop()
{
	CStaticMyFile::logfile("-TrayDlg--------------------------------------------------------------시작");
	int retval;
	if(strlen(buf)==0)
	{
		//
		hOkButton->EnableWindow(TRUE);
		hOkButton2->EnableWindow(TRUE);
		SetEvent(hReadEvent);
		return TRUE;
	}
	//길이, 이름 보내기
	/*INFO info;
	ZeroMemory(&info,sizeof(info));
	strcpy(info.name, "TCPDATA");
	info.len=strlen(buf);
	retval = send(sock, (char*)&info, sizeof(info), 0);
	if(retval==SOCKET_ERROR) {err_display("send()"); return FALSE; }
	DisplayText("[TCP 클라이언트][데이타이름:%s][데이타크기:%d] %d바이트를 보냇습니다\r\n",info.name, info.len, retval);
	*///데이타보내기
	retval = send(sock, buf,(int) strlen(buf), 0);
	if(retval==SOCKET_ERROR) {err_display("send()"); return FALSE; }
	DisplayText("[TCP 클라이언트에서 데이타] %d바이트를 보냇습니다\r\n",retval);

	//데이타 이름과 크기  받기
	/*ZeroMemory(&info,sizeof(info));
	retval= recvn(sock, (char*)&info, sizeof(info),0);
	if(retval==SOCKET_ERROR)
	{
		err_display("recv()"); return FALSE;
	}
	else if(retval==0)
	{
		return FALSE;
	}*/
	// buf를 정적으로 선언했슴 
	//동적으로 하려면 위 받은 데이타에서 info.len으로 메모리 할당을 하면 됨

	//실질적인 데이타 받기
	ZeroMemory(&buf,sizeof(buf));
	retval= recv(sock, buf, BUFSIZE ,0);
	if(retval==SOCKET_ERROR)
	{
		err_display("recv()"); return FALSE;
	}
	else if(retval==0)
	{
		FALSE;
	}
	DisplayText("[TCP 클라이언트][데이타이름:%s] %d바이트를 받았습니다\r\n",buf, strlen(buf));

//	DisplayText("[받은데이타] %s[받을데이타크기:%d][성공여부:%s]\r\n",buf,info.len,info.len==strlen(buf)?"성공":"실패");
	hOkButton->EnableWindow(TRUE);
	hOkButton2->EnableWindow(TRUE);
	SetEvent(hReadEvent);
	CStaticMyFile::logfile("-TrayDlg------------------------------------------------------------------종료");
	return TRUE;
}
BOOL CTCPClientDlg::StopLoop()
{
	if(hWriteEvent)
	{
		CStaticMyFile::logfile("----------쓰래드종료이벤트발생------------------");
		loopstop=true;
		return TRUE;
	}
	return FALSE;
}
BOOL CTCPClientDlg::loop()
{
	int retval;
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
		return -1;
	//socket()
	sock = socket(AF_INET, SOCK_STREAM,0);
	if(sock==INVALID_SOCKET) err_quit("socket()");
	//connect()
	SOCKADDR_IN serveraddr;
	ZeroMemory(&serveraddr, sizeof(serveraddr));
	serveraddr.sin_family=AF_INET;
	serveraddr.sin_port=htons(port);
	serveraddr.sin_addr.s_addr=inet_addr(ip);

	retval=connect(sock,(SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR) err_quit("connect()");
	//서버와 데이타통신
	bool loop=0;
	while(1)
	{
		DWORD result = WaitForSingleObject(hWriteEvent, 500);
		//문자열 길이 0이면 보내지 않음
		switch(result)
		{
		case WAIT_OBJECT_0:	if(!dataLoop()) break;
		case WAIT_TIMEOUT: if(loopstop) loop=1;
		}
		if(loop)	break;
		if(strcmp(buf,"ERROR")==0)
		{
			OnBnClickedBDisconnect();
			ZeroMemory(buf,sizeof(buf));
		}
	}
	CloseHandle(hWriteEvent); hWriteEvent=NULL;
	CloseHandle(hReadEvent);  hReadEvent=NULL;
	CloseHandle(hThread);     hThread=NULL;

}
void CTCPClientDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	OnBnClickedBDisconnect();
	CDialog::OnOK();
}

void CTCPClientDlg::OnBnClickedBConnect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	::GetDlgItemText(m_hWnd,IDC_IPADDRESS, (LPSTR)(LPCTSTR)ip,16);
	port=(u_short)::GetDlgItemInt(m_hWnd,IDC_E_PORT, NULL, FALSE );

	if(SetLoop())
	{
		hConnetButton->EnableWindow(FALSE);
		hDisConnectButton->EnableWindow(TRUE);
		hOkButton->EnableWindow(TRUE);
		hOkButton2->EnableWindow(TRUE);
	}
}

void CTCPClientDlg::OnBnClickedBDisconnect()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(StopLoop())
	{
		hConnetButton->EnableWindow(TRUE);
		hDisConnectButton->EnableWindow(FALSE);
		hOkButton->EnableWindow(FALSE);
		hOkButton2->EnableWindow(FALSE);
	}
}


void CTCPClientDlg::OnBnClickedBRemove()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	hEditrecv->SetWindowText(_T(""));
	hEditrecv->SendMessage(WM_VSCROLL,SB_TOP,0);
}

void CTCPClientDlg::OnBnClickedEnable()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	hOkButton->EnableWindow( FALSE);
	WaitForSingleObject(hReadEvent, INFINITE);
	GetDlgItemText(IDC_E_SENDDATA,buf,BUFSIZE+1);
	SetEvent(hWriteEvent);
	hEditSend->SetFocus();
	hEditSend->SendMessage(EM_SETSEL, 0, -1);
}

void CTCPClientDlg::OnBnClickedDisable()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	hOkButton2->EnableWindow( FALSE);
	WaitForSingleObject(hReadEvent, INFINITE);
	GetDlgItemText(IDC_E_SENDDATA2,buf,BUFSIZE+1);
	SetEvent(hWriteEvent);
	hEditSend->SetFocus();
	hEditSend->SendMessage(EM_SETSEL, 0, -1);
}
