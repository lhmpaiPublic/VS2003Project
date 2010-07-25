// InstallSetupDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "InstallSetupDlg.h"
#include "DriverInstall.h"

// CInstallSetupDlg 대화 상자입니다.
#define  WM_INSTALLSETUP_MSG WM_USER+21

IMPLEMENT_DYNAMIC(CInstallSetupDlg, CBaseDlg)
CInstallSetupDlg::CInstallSetupDlg(CWnd* pParent /*=NULL*/)
	: CBaseDlg(CInstallSetupDlg::IDD, pParent),
	bany(FALSE),
	stepcount(0),
	stepcountback(0),
	Anycount(0),
	Anymyqcount(0),
	Anycountback(0),
	Anymyqcountback(0),
	DriverInstall(NULL),
	ImageNum(LOAD_1),
	ImageNumback(LOAD_1),
	proLoopT(PROGRESS_LOOPTIME),
	memLoopT(ANYMEM_LOOPTIME),
	myqLoopT(ANYMYQ_LOOPTIME),
	bWindowClose(FALSE)
{
	mypos.clear();
}

CInstallSetupDlg::~CInstallSetupDlg()
{
	if(DriverInstall)
	{
		delete DriverInstall; DriverInstall=NULL;
	}
	mypos.clear();
	DeleteItemAll();
}

void CInstallSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CBaseDlg::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CInstallSetupDlg, CBaseDlg)
	ON_WM_PAINT()
	ON_MESSAGE(WM_INSTALLSETUP_MSG, InstallMsg)
END_MESSAGE_MAP()


// CInstallSetupDlg 메시지 처리기입니다.

BOOL CInstallSetupDlg::OnInitDialog()
{
	CBaseDlg::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CInstallSetupDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!bany)
	{
		if(!SkinImage[0]->IsNull())
		{
			SkinImage[0]->Draw(dc.m_hDC, Imagelocalpos[SKINMAIN][1],Imagelocalpos[SKINMAIN][2],SkinImage[0]->GetWidth(), SkinImage[0]->GetHeight());
		}
		if(!MenuImage[ImageNum][stepcount]->IsNull())
		{
			MenuImage[ImageNum][stepcount]->Draw(dc.m_hDC, Imagelocalpos[PROGRESS][1],Imagelocalpos[PROGRESS][2],MenuImage[ImageNum][stepcount]->GetWidth(), MenuImage[ImageNum][stepcount]->GetHeight());
		}
		if(!AnyImage[LOAD_1][Anycount]->IsNull())
		{
			AnyImage[LOAD_1][Anycount]->TransparentBlt(dc.m_hDC, Imagelocalpos[ANY_MEM][1],Imagelocalpos[ANY_MEM][2],AnyImage[LOAD_1][Anycount]->GetWidth(),AnyImage[LOAD_1][Anycount]->GetHeight(),0,0,AnyImage[LOAD_1][Anycount]->GetWidth(),AnyImage[LOAD_1][Anycount]->GetHeight(),RGB(100,100,100));
		}
		if(!AnyImage[LOAD_2][Anymyqcount]->IsNull())
		{
			AnyImage[LOAD_2][Anymyqcount]->TransparentBlt(dc.m_hDC, Imagelocalpos[ANY_MYQ][1],Imagelocalpos[ANY_MYQ][2],AnyImage[LOAD_2][Anymyqcount]->GetWidth(),AnyImage[LOAD_2][Anymyqcount]->GetHeight(),0,0,AnyImage[LOAD_2][Anymyqcount]->GetWidth(),AnyImage[LOAD_2][Anymyqcount]->GetHeight(),RGB(100,100,100));
		}
	}
	// 그리기 메시지에 대해서는 CBaseDlg::OnPaint()을(를) 호출하지 마십시오.
}
BOOL CInstallSetupDlg::initActive()
{
	initLoadImage();
	vector<short> data;
	CString str;
	str.LoadString(CStaticGDI::hUse,IDS_INSTALLSETUPDLG_POS_0);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			for(int pos=0; pos<4; pos++)
			{
				str.LoadString(CStaticGDI::hUse,IDS_IMAGELOCAL_POS_1+pos);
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
			PostMessage(WM_INSTALLSETUP_MSG);
		}
	}
	return TRUE;
}
void CInstallSetupDlg::step(BYTE et)
{
	if(bany)
	{
		if(proLoopT<0)
		{
			stepcount++;
			if(stepcount>(int)(MenuImage[ImageNum].size()-1))
			{
				stepcount=0;
			}
			proLoopT=PROGRESS_LOOPTIME;
		}
		if(memLoopT<0)
		{
			Anycount++;
			if(Anycount>(int)(AnyImage[LOAD_1].size()-1))
			{
				Anycount=0;
			}
			memLoopT=ANYMEM_LOOPTIME;
		}
		if(myqLoopT<0)
		{
			Anymyqcount++;
			if(Anymyqcount>(int)(AnyImage[LOAD_2].size()-1))
			{
				Anymyqcount=0;
			}
			myqLoopT=ANYMYQ_LOOPTIME;
		}
		proLoopT-=et;
		memLoopT-=et;
		myqLoopT-=et;
	}
}
void CInstallSetupDlg::Draw()
{
	if(bany)
	{
		if((stepcount!=stepcountback)||(ImageNum!=ImageNumback)||(Anycount!=Anycountback)||(Anymyqcount!=Anymyqcountback))
		{
			CDC* pDc = GetDC();
			if(pDc)
			{
				CMemDC memDC(pDc);
				if(!SkinImage[0]->IsNull())
				{
					SkinImage[0]->Draw(memDC.m_hDC, Imagelocalpos[SKINMAIN][1],Imagelocalpos[SKINMAIN][2],SkinImage[0]->GetWidth(), SkinImage[0]->GetHeight());
				}
				if(!MenuImage[ImageNum][stepcount]->IsNull())
				{
					MenuImage[ImageNum][stepcount]->Draw(memDC.m_hDC, Imagelocalpos[PROGRESS][1],Imagelocalpos[PROGRESS][2],MenuImage[ImageNum][stepcount]->GetWidth(), MenuImage[ImageNum][stepcount]->GetHeight());
				}
				if(!AnyImage[LOAD_1][Anycount]->IsNull())
				{
					AnyImage[LOAD_1][Anycount]->TransparentBlt(memDC.m_hDC, Imagelocalpos[ANY_MEM][1],Imagelocalpos[ANY_MEM][2],AnyImage[LOAD_1][Anycount]->GetWidth(),AnyImage[LOAD_1][Anycount]->GetHeight(),0,0,AnyImage[LOAD_1][Anycount]->GetWidth(),AnyImage[LOAD_1][Anycount]->GetHeight(),RGB(100,100,100));
				}
				if(!AnyImage[LOAD_2][Anymyqcount]->IsNull())
				{
					AnyImage[LOAD_2][Anymyqcount]->TransparentBlt(memDC.m_hDC, Imagelocalpos[ANY_MYQ][1],Imagelocalpos[ANY_MYQ][2],AnyImage[LOAD_2][Anymyqcount]->GetWidth(),AnyImage[LOAD_2][Anymyqcount]->GetHeight(),0,0,AnyImage[LOAD_2][Anymyqcount]->GetWidth(),AnyImage[LOAD_2][Anymyqcount]->GetHeight(),RGB(100,100,100));
				}
				stepcountback=stepcount;
				ImageNumback=ImageNum;
				Anycountback=Anycount;
				Anymyqcountback=Anymyqcount;
			}
			ReleaseDC(pDc);
		}
	}
}
void CInstallSetupDlg::ShowDlg()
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
void CInstallSetupDlg::Link(UINT link)
{
	
}
void CInstallSetupDlg::SetManager(CManager* Manager)
{
	DlgManager=(static_cast<CInstallClassManager *>(Manager));
}
void CInstallSetupDlg::initLoadImage()
{
	CImage* tempImage;
	for(DWORD im= IDR_INSTALLMASK1_1; im<IDR_INSTALLMASK1_1+1; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MaskImage.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLSKIN1_1; im<IDR_INSTALLSKIN1_1+1; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				SkinImage.push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLIMAGE1_1; im<IDR_INSTALLIMAGE1_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage[LOAD_1].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLIMAGE2_1; im<IDR_INSTALLIMAGE2_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage[LOAD_2].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLIMAGE3_1; im<IDR_INSTALLIMAGE3_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage[LOAD_3].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLIMAGE4_1; im<IDR_INSTALLIMAGE4_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage[LOAD_4].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_INSTALLIMAGE5_1; im<IDR_INSTALLIMAGE5_1+PROGRESSIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"INSTALLIMAGE",*tempImage))
		{
			if(tempImage)
			{
				MenuImage[LOAD_5].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_ANYIMAGE1; im<IDR_ANYIMAGE1+ANYMEMIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"ANYIMAGE",*tempImage))
		{
			if(tempImage)
			{
				AnyImage[LOAD_1].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
	for(DWORD im= IDR_ANYMYQIMAGE1; im<IDR_ANYMYQIMAGE1+ANYMYQIMAGECOUNT_MAX; im++)
	{
		tempImage=new CImage;
		if(_GRAPHICGDI::ImageLoad(im,"ANYMYQIMAGE",*tempImage))
		{
			if(tempImage)
			{
				AnyImage[LOAD_2].push_back(tempImage);
			}
		}
		tempImage=NULL;
	}
}
void CInstallSetupDlg::DeleteItemAll(void)
{
	for(int i = 0; i < INSTALL_PROGRESSIMAGENUM; i++)
	{
		for(DWORD im= 0; im<(DWORD)MenuImage[i].size(); im++)
		{
			delete MenuImage[i][im];
		}
		MenuImage[i].clear();
	}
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
	for(int i = 0; i < ANYIMAGENUM; i++)
	{
		for(DWORD im= 0; im<(DWORD)AnyImage[i].size(); im++)
		{
			delete AnyImage[i][im];
		}
		AnyImage[i].clear();
	}
}
BOOL CInstallSetupDlg::DriverStatus(BOOL bInstall)
{
	BOOL b=FALSE;
	DWORD status = (static_cast<CDriverInstall *>(DriverInstall))->DriverStatus();
	if(bInstall)
	{
		if((status==NOT_INSTALLED)||(status==ONLY_INFORMATION))
		{
			_SFILE::logfile("21009");
			b=TRUE;
		}
		else if(status==INSTALLED)
		{
			_SFILE::logfile("21010");
		}
		else
		{
			_SFILE::logfile("21011");
		}
	}
	else
	{
		if((status==INSTALLED))
		{
			_SFILE::logfile("21012");
			b=TRUE;
		}
		else if((status==NOT_INSTALLED)||(status==ONLY_INFORMATION))
		{
			_SFILE::logfile("21013");
		}
		else
		{
			_SFILE::logfile("21014");
		}
	}
	return b;
}
//--------------------------------------------------------------
//|
//|드라이버 설치 메세지를 받으면 구동 부분
//|
//---------------------------------------------------------------
LRESULT CInstallSetupDlg::InstallMsg(WPARAM wParam, LPARAM lParam)
{
	DriverInstall= new CDriverInstall;
	if(DriverInstall)
	{
		DriverInstall->init();
		if(DriverInstall->CallFunc(DRIVER_FILECOPY))
		{
			if(DriverInstall->CallFunc(DRIVER_LOADLIBRARY))
			{
				bany=TRUE;
				ShowWindow(SW_SHOW);
				_SFILE::logfile("21015");
				_GRAPHICGDI::SetWaitTime(1000);	
				ImageNum=LOAD_2;	
				_GRAPHICGDI::SetWaitTime(1000);
				ImageNum=LOAD_3;
				_SFILE::logfile("24007");
				if(DriverInstall->CallFunc(DRIVER_SCARDSERVICE)==FALSE)
				{
					_SFILE::logfile("24006");
				}
				_GRAPHICGDI::SetWaitTime(2000);	
				ImageNum=LOAD_4;
				if(DriverInstall->CallFunc(DRIVER_INSTALL))
				{
					_SFILE::logfile("21016");
					ImageNum=LOAD_5;
					_GRAPHICGDI::SetWaitTime(3000);
				}
				else
				{
					_SFILE::logfile("21017");
					::MessageBox(NULL,"드라이버 설치 실패","MYQ 위젯",MB_OK);
				}
			}
		}
	}
	ShowWindow(SW_HIDE);
	if(bWindowClose)
		AfxGetMainWnd()->PostMessage(WM_WINDOWCLOSE_MSG);
	return S_OK;
}
void CInstallSetupDlg::GetCloseWindowMessage(BOOL b)
{
	bWindowClose=b;
}