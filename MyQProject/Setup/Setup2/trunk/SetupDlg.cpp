// SetupDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "Setup.h"
#include "SetupDlg.h"
#include ".\setupdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CSetupDlg 대화 상자

#define  WM_SETUPSTART_MSG WM_USER+51
//애니쿼터스 드라이버 장치관리자 네임
#define MYQ_AQ20ADEVICE_NAME "USB Smart Card Reader(AnyQuitous Co.,Ltd.)" // 드라이버가 인식된 상태
CSetupDlg::CSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupDlg::IDD, pParent),
	m_bSilentMode(TRUE),
	mask(NULL),
	skin(NULL),
	bDriverSetup(FALSE),
	bWidgetSetup(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	but.clear();
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osv); 
	CStaticGDI::OSversion=osv.dwMajorVersion == 6 ? "VISTA":osv.dwMajorVersion == 5?"XP":"";
	_SFILE::logfile("11006_%d",osv.dwMajorVersion);
}
CSetupDlg::~CSetupDlg()
{

}
void CSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUT_SETUP, but1);
	DDX_Control(pDX, IDC_BUT_CANCEL, but2);
}

BEGIN_MESSAGE_MAP(CSetupDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_WM_WINDOWPOSCHANGING()
	ON_MESSAGE(WM_SETUPSTART_MSG, SetupStartMsg)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUT_SETUP, OnBnClickedButSetup)
	ON_BN_CLICKED(IDC_BUT_CANCEL, OnBnClickedButCancel)
END_MESSAGE_MAP()


// CSetupDlg 메시지 처리기

BOOL CSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	// 프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	_GRAPHICGDI::ResourceLoadLibrary(NULL);
	initActive();
	if(FindSetup())
	{
		m_bSilentMode=FALSE;
		ShowWindow(SW_SHOW);
	}
	else
		PostMessage(WM_CLOSE);
	return TRUE;  // 컨트롤에 대한 포커스를 설정하지 않을 경우 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면 
// 아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
// 프레임워크에서 이 작업을 자동으로 수행합니다.

void CSetupDlg::OnPaint() 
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
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트
		if(!skin->IsNull())
		{
			skin->Draw(dc.m_hDC, Imagelocalpos[1],Imagelocalpos[2],skin->GetWidth(), skin->GetHeight());
		}
		CDialog::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다. 
HCURSOR CSetupDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CSetupDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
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
//|Setup Start 메시지 시작
//|
//---------------------------------------------------------------

LRESULT CSetupDlg::SetupStartMsg(WPARAM wParam, LPARAM lParam)
{
	Setup();
	PostMessage(WM_CLOSE);
	return S_OK;
}
BOOL CSetupDlg::FindSetup()
{
	memset(ph,0,sizeof(ph));
	memset(WidgetDllFile,0,sizeof(WidgetDllFile));
	memset(AnyQDeviceName,0,sizeof(AnyQDeviceName));
	memset(DriverSysFile,0,sizeof(DriverSysFile));

	GetModuleFileName(0,ph,MAX_PATH);
	char * ActiveName =strrchr(ph,'\\');
	ActiveName++;
	strcpy(ActiveName,"SetupInfo.ini");
	if(_SFILE::FindFileAndFolder(ph))
	{
		inifile.SetFileName(ph);
		if(inifile.GetProfileString("Setting","WIDGETDLL",NULL,WidgetDllFile,MAX_PATH))
		{
			_SFILE::logfile("31003_%s",WidgetDllFile);
			if(_SFILE::FindProgramFile(WidgetDllFile)==FALSE)
			{
				bWidgetSetup=TRUE;
			}
		}
		if(inifile.GetProfileString("Setting","ANYQDEVICE",NULL,AnyQDeviceName,MAX_PATH)==FALSE)
		{
			_tcscpy(AnyQDeviceName,MYQ_AQ20ADEVICE_NAME);
		}
		_SFILE::logfile("31004_%s",AnyQDeviceName);
		if(inifile.GetProfileString("Setting","DRIVERSYS",NULL,DriverSysFile,MAX_PATH))
		{
			_SFILE::logfile("31005_%s",DriverSysFile);
			if(IsDriverExamination(DriverSysFile,AnyQDeviceName)==FALSE)
			{
				bDriverSetup=TRUE;
			}
		}
	}
	return (bWidgetSetup|bDriverSetup);
}
void CSetupDlg::Setup()
{
	if(bDriverSetup)
		DriverSetup();
	if(bWidgetSetup)
		WidgetSetup();
	if(_PROC::ExistProcess("MyQ.exe")==FALSE)
	{
		TCHAR path[MAX_PATH]="";
		_SFILE::GetCLSIDToFolderpath(m_hWnd, CSIDL_PROGRAM_FILES, path);
		TCHAR MyQEXE[MAX_PATH]="";
		wsprintf(MyQEXE,"%s\\%s",path,"AnyMyQWidget\\MyQ.exe");
		if(_RUN::ActiveExe(MyQEXE,FALSE)==FALSE)
		{
			MessageBox("Widget(MyQ.exe) 실행이 막혔습니다");
		}
	}
}
void CSetupDlg::DriverSetup()
{
	//설치 파일 이름
	TCHAR SetupFile[MAX_PATH];
	memset(SetupFile,0,sizeof(SetupFile));
	if(inifile.GetProfileString("Setting","DRIVERFILENAME",NULL,SetupFile,MAX_PATH))
	{
		char * ActiveName =strrchr(ph,'\\');
		ActiveName++;
		strcpy(ActiveName,SetupFile);
		_SFILE::logfile("31002_%s",SetupFile);

		_SFILE::logfile("31006");
		TCHAR tempph[MAX_PATH]={0,};
		::SHGetSpecialFolderPath( NULL, tempph, CSIDL_SYSTEM , TRUE );
		TCHAR AppCopy[MAX_PATH];
		wsprintf(AppCopy, "%s\\%s",tempph,SetupFile);
		_SFILE::FileCopy(m_hWnd, ph,AppCopy);
		_SFILE::logfile("31007_%s",AppCopy);
		if(_RUN::ActiveExe(AppCopy,TRUE)==FALSE)
		{
			MessageBox("드라이버 설치중에 설치파일 실행이 막혔습니다");
		}
		_GRAPHICGDI::SetWaitTime(1000);
		_SFILE::RemveFile(AppCopy);
		_SFILE::logfile("31008_%s",AppCopy);
	}
}
void CSetupDlg::WidgetSetup()
{
	//설치 파일 이름
	TCHAR SetupFile[MAX_PATH];
	memset(SetupFile,0,sizeof(SetupFile));
	if(inifile.GetProfileString("Setting","WIDGETFILENAME",NULL,SetupFile,MAX_PATH))
	{
		char * ActiveName =strrchr(ph,'\\');
		ActiveName++;
		strcpy(ActiveName,SetupFile);
		_SFILE::logfile("31002_%s",SetupFile);

		_SFILE::logfile("31006");
		TCHAR tempph[MAX_PATH]={0,};
		::SHGetSpecialFolderPath( NULL, tempph, CSIDL_SYSTEM , TRUE );
		TCHAR AppCopy[MAX_PATH];
		wsprintf(AppCopy, "%s\\%s",tempph,SetupFile);
		_SFILE::FileCopy(m_hWnd, ph,AppCopy);
		_SFILE::logfile("31007_%s",AppCopy);
		if(_RUN::ActiveExe(AppCopy,TRUE)==FALSE)
		{
			MessageBox("위젯 설치중에 설치파일 실행이 막혔습니다");
		}
		_GRAPHICGDI::SetWaitTime(1000);
		_SFILE::RemveFile(AppCopy);
		_SFILE::logfile("31008_%s",AppCopy);
	}
}
void CSetupDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	_GRAPHICGDI::ResourceFreeLibrary();
	CDialog::OnClose();
}
//--------------------------------------------------------------
//|
//|드라이버 파일이 있고 드라이버 통신이 정상적일 때
//|
//---------------------------------------------------------------
BOOL CSetupDlg::IsDriverExamination(LPCTSTR sys,LPCTSTR DeviceName)
{
	if(_SFILE::FindDriverFile(sys))
	{
		_GRAPHICGDI::SetWaitTime(1000);	
		if(_DEVCE::_tmain(DeviceName))
			return TRUE;
	}
	return FALSE;
}
BOOL CSetupDlg::initActive()
{
	initLoadImage();
	vector<short> data;
	CString str;
	str.LoadString(CStaticGDI::hUse,IDS_SELECTSCREEN_POS_0);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			str.LoadString(CStaticGDI::hUse,IDS_SELECTSCREEN_IMAGEPOS_1);
			_STRING::Tokenize((LPSTR)(LPCTSTR)str, Imagelocalpos);
			_GRAPHICGDI::SettingMask(m_hWnd,mask);
			int nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
			int nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
			RECT rc;
			GetWindowRect(&rc);
			int cx=rc.right-rc.left;
			int hcx=cx/2;
			int cy=rc.bottom-rc.top;
			int hcy=cy/2;
			int hpcx=(nDesktopWidth/2)-hcx;
			int hpcy=(nDesktopHeight/2)-hcy;
			SetWindowPos(NULL,hpcx+(data[1]),hpcy+(data[2]),0,0,SWP_NOZORDER|SWP_NOSIZE);
			SettingButton(IDS_SELECTSCREENBUT_INFO);
		}
	}
	return TRUE;
}
void CSetupDlg::initLoadImage()
{
	mask=new CImage;
	_GRAPHICGDI::ImageLoad(IDR_SELECTMASK_1,"SELECTSCREEN",*mask);
	skin=new CImage;
	_GRAPHICGDI::ImageLoad(IDR_SELECTSKIN_1,"SELECTSCREEN",*skin);
	CImage* tempImage;
	for(DWORD im= IDR_SELECTBUT_1; im<MAINBUT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"SELECTSCREEN",*tempImage))
		{
			if(tempImage)
			{
				but.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
}
void CSetupDlg::DeleteItemAll(void)
{
	if(mask)
	{
		delete mask; mask=NULL;
	}
	if(skin)
	{
		delete skin; skin=NULL;
	}
	for(DWORD im= IDR_SELECTBUT_1; im<(DWORD)but.size(); im++)
	{
		delete but[im];
	}
	but.clear();
}
//butdata => 버튼 갯수, 버튼을 만들때 필요한 정보, Button컨트롤 첫번째 ID
BOOL CSetupDlg::SettingButton(UINT ButInfo)
{
	if(!CStaticGDI::hUse)
		return FALSE;

	vector<short> butdata;
	CString datainfo;
	datainfo.LoadString(CStaticGDI::hUse,ButInfo);
	_STRING::Tokenize((LPSTR)(LPCTSTR)datainfo, butdata);

	CHoverButton* pBut=NULL;
	for(UINT v=0; v<(UINT)butdata[0]; v++)
	{
		vector<short> data;
		CString info;
		info.LoadString(CStaticGDI::hUse,butdata[1]+v);
		_STRING::Tokenize((LPSTR)(LPCTSTR)info, data);

		pBut=(static_cast<CHoverButton *>(GetDlgItem(butdata[2]+v)));
		if(data[0])
		{
			CString ImageString;
			ImageString.LoadString(CStaticGDI::hUse,data[1]);
			if(pBut->LoadPNG(this,ImageString,data[2],data[3],data[4]))
			{
				pBut->EnableWindow(TRUE);
			}
		}
		else
			pBut->Hide(this);
		pBut=NULL;
	}
	return TRUE;
}
BOOL CSetupDlg::SettingAnimation(UINT AniInfo,UINT count)
{
	if(!CStaticGDI::hUse)
		return FALSE;
	vector<short> anidata;
	CString datainfo;
	datainfo.LoadString(CStaticGDI::hUse,AniInfo);
	_STRING::Tokenize((LPSTR)(LPCTSTR)datainfo, anidata);

	CImage* tempImage;
	for(UINT im= 0; im<(UINT)anidata[0]; im++)
	{
		vector<short> data;
		CString info;
		info.LoadString(CStaticGDI::hUse,anidata[1]+im);
		_STRING::Tokenize((LPSTR)(LPCTSTR)info, data);
		if(data[0])
		{
			CString ImageString;
			ImageString.LoadString(CStaticGDI::hUse,data[1]);
			tempImage=new CImage;
			if(_GRAPHICGDI::ImageLoad(anidata[2]+im,ImageString,*tempImage))
			{
				if(tempImage)
				{
					AniImage[count].push_back(tempImage);
				}
			}
			tempImage=NULL;
		}
	}
	return TRUE;
}
void CSetupDlg::OnBnClickedButSetup()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bSilentMode=FALSE;
	ShowWindow(SW_HIDE);
	PostMessage(WM_SETUPSTART_MSG);
}

void CSetupDlg::OnBnClickedButCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	PostMessage(WM_CLOSE);
}
