// WidgetUpdateDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WidgetUpdateDlg.h"
#include "WidgetInstall.h"

#define  WIN_STOPEVENT  1
#define  MAINSTOPCOUNT 5
// CWidgetUpdateDlg 대화 상자입니다.
#define  WM_WIDGETSETUP_MSG WM_USER+31

// CWidgetUpdateDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CWidgetUpdateDlg, CBaseDlg)
CWidgetUpdateDlg::CWidgetUpdateDlg(CWnd* pParent /*=NULL*/)
	: CBaseDlg(CWidgetUpdateDlg::IDD, pParent),
	install(NULL),
	bany(FALSE),
	stepcount(0),
	stepcountback(0),
	MainStopEvent(NULL),
	proLoopT(PROGRESS_LOOPTIME),
	MainStopCount(MAINSTOPCOUNT),
	bMainStop(0)
{
		mypos.clear();
}

CWidgetUpdateDlg::~CWidgetUpdateDlg()
{
	if(install)
	{
		delete install; install=NULL;
	}
	mypos.clear();
	DeleteItemAll();
}

void CWidgetUpdateDlg::DoDataExchange(CDataExchange* pDX)
{
	CBaseDlg::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CWidgetUpdateDlg, CBaseDlg)
	ON_WM_PAINT()
	ON_MESSAGE(WM_WIDGETSETUP_MSG, WidgetInstallMsg)
END_MESSAGE_MAP()


// CWidgetUpdateDlg 메시지 처리기입니다.

BOOL CWidgetUpdateDlg::OnInitDialog()
{
	CBaseDlg::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CWidgetUpdateDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!bany)
	{
		if(!SkinImage[0]->IsNull())
		{
			SkinImage[0]->Draw(dc.m_hDC, Imagelocalpos[SKINMAIN][1],Imagelocalpos[SKINMAIN][2],SkinImage[0]->GetWidth(), SkinImage[0]->GetHeight());
		}
		if(!MenuImage[stepcount]->IsNull())
		{
			MenuImage[stepcount]->Draw(dc.m_hDC, Imagelocalpos[UPDATEANI][1],Imagelocalpos[UPDATEANI][2],MenuImage[stepcount]->GetWidth(), MenuImage[stepcount]->GetHeight());
		}
	}
	// 그리기 메시지에 대해서는 CBaseDlg::OnPaint()을(를) 호출하지 마십시오.
}
BOOL CWidgetUpdateDlg::initActive()
{
	initLoadImage();
	vector<short> data;
	CString str;
	str.LoadString(CStaticGDI::hUse,IDS_WIDGETINSTALLSETUPDLG_POS_0);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			for(int pos=0; pos<IMAGELOCALPOSNUM; pos++)
			{
				str.LoadString(CStaticGDI::hUse,IDS_WIDGETIMAGELOCAL_POS_1+pos);
				_STRING::Tokenize((LPSTR)(LPCTSTR)str, Imagelocalpos[pos]);
			}
			_GRAPHICGDI::SettingMask(m_hWnd,MaskImage[0]);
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
			PostMessage(WM_WIDGETSETUP_MSG);
		}
	}
	return TRUE;
}
void CWidgetUpdateDlg::step(BYTE et)
{
	if(bany)
	{
		if(proLoopT<0)
		{
			stepcount++;
			if(stepcount>(int)(MenuImage.size()-1))
			{
				stepcount=0;
			}
			proLoopT=PROGRESS_LOOPTIME;
		}
		proLoopT-=et;
	}
	if(bMainStop)
	{
		CWnd* h=FindWindow("MyQ",NULL);
		if(h==NULL)
		{
			_SFILE::logfile("41008");
			SetEvent(MainStopEvent);
			bMainStop=FALSE;
			_SFILE::logfile("41010");
		}
		else
		{
			MainStopCount--;
		}
		if(MainStopCount==0)
		{
			_PROC::ProcessKill("MyQ.exe");
			_SFILE::logfile("41009");
			SetEvent(MainStopEvent);
			bMainStop=FALSE;
			_SFILE::logfile("41010");
		}
	}
}
void CWidgetUpdateDlg::Draw()
{
	if(bany)
	{
		if((stepcount!=stepcountback))
		{
			CDC* pDc = GetDC();
			if(pDc)
			{
				CMemDC memDC(pDc);
				if(!SkinImage[0]->IsNull())
				{
					SkinImage[0]->Draw(memDC.m_hDC, Imagelocalpos[SKINMAIN][1],Imagelocalpos[SKINMAIN][2],SkinImage[0]->GetWidth(), SkinImage[0]->GetHeight());
				}
				if(!MenuImage[stepcount]->IsNull())
				{
					MenuImage[stepcount]->Draw(memDC.m_hDC, Imagelocalpos[UPDATEANI][1],Imagelocalpos[UPDATEANI][2],MenuImage[stepcount]->GetWidth(), MenuImage[stepcount]->GetHeight());
				}
				stepcountback=stepcount;
			}
			ReleaseDC(pDc);
		}
	}
}
void CWidgetUpdateDlg::ShowDlg()
{
	if(mypos.size())
	{
		if(mypos[0])
		{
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
			SetWindowPos(NULL,hpcx+(mypos[1]), hpcy+(mypos[2]),0,0, SWP_NOSIZE|SWP_NOZORDER);
			ShowWindow(SW_SHOW);
		}
	}
}
void CWidgetUpdateDlg::Link(UINT link)
{

}
void CWidgetUpdateDlg::SetManager(CManager* Manager)
{
	DlgManager=(static_cast<CInstallClassManager *>(Manager));
}
void CWidgetUpdateDlg::initLoadImage()
{
	CImage* tempImage;
	for(DWORD im= IDR_WIDGETINSTALLMASK1_1; im<IDR_WIDGETINSTALLMASK1_1+1; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"WIDGETINSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MaskImage.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_WIDGETINSTALLSKIN1_1; im<IDR_WIDGETINSTALLSKIN1_1+1; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"WIDGETINSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				SkinImage.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_WIDGETINSTALLIMAGE1_1; im<IDR_WIDGETINSTALLIMAGE1_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"WIDGETINSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
}
void CWidgetUpdateDlg::DeleteItemAll(void)
{
	for(DWORD im= 0; im<(DWORD)MenuImage.size(); im++)
	{
		delete MenuImage[im];
	}
	MenuImage.clear();

	for(DWORD im= 0; im<(DWORD)MaskImage.size(); im++)
	{
		delete MaskImage[im];
	}
	MaskImage.clear();

	for(DWORD im= 0; im<(DWORD)SkinImage.size(); im++)
	{
		delete SkinImage[im];
	}
	SkinImage.clear();
}
//--------------------------------------------------------------
//|
//|
//|
//---------------------------------------------------------------
LRESULT CWidgetUpdateDlg::WidgetInstallMsg(WPARAM wParam, LPARAM lParam)
{
	bMainStop=TRUE;
	MainStopEvent=CreateEvent(NULL, FALSE, FALSE, NULL);
	WaitForSingleObject(MainStopEvent,INFINITE);
	ShowWindow(SW_SHOW);
	bany=TRUE;
	install = new	CWidgetInstall;
	if(install)
	{
		install->Start();
		((CWidgetInstall*)install)->SetWaitEvent(2000);
	}
	_GRAPHICGDI::SetWaitTime(3000);
	CBIniFile* nIni = new CBIniFile(MYQ_INIFILE);
	if(!_SFILE::FindFileAndFolder(MYQ_INIFILE))
	{
		if(nIni)
		{
			nIni->initsetting();
		}
	}
	_GRAPHICGDI::SetWaitTime(1000);
	ShowWindow(SW_HIDE);
	bany=FALSE;
	CString str="";
	str.LoadString(_GRAPHICGDI::hUse,IDS_MYQDLL_UPDATEVERSION);
	nIni->SetSettingCooperVersion(str.Mid(1,4),str);
	if(nIni->ini_WidgetActiveWindow()==TRUE)
	{
		nIni->WriteProfileString("AECTIVEWINDOW","COOPER","");
		nIni->WriteProfileString("Security","cooper","");
	}
	_GRAPHICGDI::SetWaitTime(1000);
	CString MYQexe="";
	MYQexe.LoadString(_GRAPHICGDI::hUse,IDS_WIDGETACTIVEEXE);
	if(_SFILE::FindFileAndFolder(MYQexe)==FALSE)
	{
		MYQexe=_SFILE::ProgramPathMake("AnyMyQWidget\\MyQ.exe");
		if(_SFILE::FindFileAndFolder(MYQexe))
		{
			if(_RUN::ActiveExe(MYQexe,FALSE)==FALSE)
			{
				MessageBox("Widget을 실행하지 못했습니다");
			}
		}
		else
			MessageBox("Widget 파일을 찾지 못했습니다");
	}
	else
	{
		if(_RUN::ActiveExe(MYQexe,FALSE)==FALSE)
		{
			MessageBox("Widget을 실행하지 못했습니다");
		}
	}
	return S_OK;
}
