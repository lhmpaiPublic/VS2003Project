// DeleteDriverDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "DeleteDriver.h"
#include "DeleteDriverDlg.h"
#include <Dbt.h>
#include "staticmyfile.h"

#include "AnyDll.h"
#include ".\deletedriverdlg.h"
#pragma comment(lib, "AnyDll.lib")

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


// CDeleteDriverDlg 대화 상자



CDeleteDriverDlg::CDeleteDriverDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDeleteDriverDlg::IDD, pParent),
	font(NULL)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDeleteDriverDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_STRING, m_inform);
	DDX_Control(pDX, IDC_BUTTON_CLOSE, m_buttonclose);
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_buttondelete);
}

BEGIN_MESSAGE_MAP(CDeleteDriverDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_CTLCOLOR()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnBnClickedButtonDelete)
END_MESSAGE_MAP()


// CDeleteDriverDlg 메시지 처리기
#define  EMVDRIVER   "EMV Certified USB Smart Card Reader"
#define  AQ231DRIVER "USB Smart Card Reader(AnyQuitous Co.,Ltd.)"

BOOL CDeleteDriverDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.
   CString filter="ALL(*.*)|*.*||";
	CStaticMyFile::Filedialog(TRUE,filter);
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
	font = new CFont;
	font->CreateFont(24,0,0,0,70,0,0,0,
		  ANSI_CHARSET, OUT_DEFAULT_PRECIS,
		  CLIP_DEFAULT_PRECIS,
		  DEFAULT_QUALITY,
		DEFAULT_PITCH|FF_DONTCARE,
		"arial");
	m_inform.SetFont(font);
	m_buttonclose.ShowWindow(SW_HIDE);
	m_buttondelete.ShowWindow(SW_HIDE);
	BOOL bb = CStaticMyFile::_tmain(AQ231DRIVER);
	CStaticMyFile::logfile("드라이버를 %s", bb?"찾았습니다":"찾을 수 없습니다");
	if(bb)
	{
		m_inform.SetWindowText("드라이버 삭제 프로그램입니다\n PokoUSB장치가 발견 되었습니다\n 삭제하시려면...\n 삭제하기전 장치를 제거하고 확인을 누루세요");
		m_buttondelete.ShowWindow(SW_SHOW);
	}
	else
	{
		m_inform.SetWindowText("드라이버 삭제 프로그램입니다\n 드라이버를 삭제하시겠습니까?.\n 삭제하시려면 확인을 누루세요");
		m_buttondelete.ShowWindow(SW_SHOW);
	}

	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

void CDeleteDriverDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CDeleteDriverDlg::OnPaint() 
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
HCURSOR CDeleteDriverDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

HBRUSH CDeleteDriverDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	if(pWnd->GetDlgCtrlID() == IDC_STATIC_STRING)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
	//	pDC->SetBkColor(BACK_COLOR); // 배경색
		pDC->SetTextColor(TEXT_COLOR);  // 텍스트 색
	}	
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

void CDeleteDriverDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(font)
		delete font;
	CDialog::OnClose();
}

void CDeleteDriverDlg::OnBnClickedButtonClose()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	SendMessage(WM_CLOSE);
}

void CDeleteDriverDlg::OnBnClickedButtonDelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_buttonclose.ShowWindow(SW_HIDE);
	m_buttondelete.ShowWindow(SW_HIDE);
	BOOL bb = CStaticMyFile::_tmain(AQ231DRIVER);
	CStaticMyFile::logfile("드라이버를 %s", bb?"찾았습니다":"찾을 수 없습니다");
	if(bb)
	{
		m_inform.SetWindowText("장치가 제거되지 않았습니다!!\n 제거하고 확인을 누루세요");
		m_buttondelete.ShowWindow(SW_SHOW);
	}
	else
	{
			MSP_bSetModelInformation(IANYQ);  // 초기화 하는 루틴. 

		/* 
		MSP_Uninstall(BOOL)
		드라이브를 삭제 하는 루틴.

		BOOL 
		TRUE : 드라이브 파일을 삭제 
		FALSE : 드라이브 파일을 삭제 하지 않음. 

		*/
		MSP_Uninstall(TRUE);  // 
		m_inform.SetWindowText("정상적으로 드라이브를 삭제 했습니다.\n 재부팅해 주세요");
		m_buttonclose.ShowWindow(SW_SHOW);
	}
}
