// OneMenuDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OneMenuDlg.h"
#include "DlgControl.h"
#include "../Memory/UDLLControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
// COneMenuDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(COneMenuDlg, CDialog)
COneMenuDlg::COneMenuDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COneMenuDlg::IDD, pParent),
	SelectFlag(0),
	Width(0),
	Height(0),
	bEnableDlg(0)
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

COneMenuDlg::~COneMenuDlg()
{
}

void COneMenuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTDLGONE_1, mButHana);
	DDX_Control(pDX, IDC_BUTDLGONE_2, mButDul);
	DDX_Control(pDX, IDC_BUTDLGONE_3, mButSett);
	DDX_Control(pDX, IDC_BUTDLGONE_4, mButNet);
	DDX_Control(pDX, IDC_BUTDLGONE_5, mButDasos);
	DDX_Control(pDX, IDC_BUTDLGONE_6, mButausos);
	DDX_Control(pDX, IDC_BUTDLGONE_7, mButIrgob);
	DDX_Control(pDX, IDC_BUTDLGONE_8, mButaudal);
	DDX_Control(pDX, IDC_BUTDLGONE_9, mButAhob);
	DDX_Control(pDX, IDC_BUTDLGONE_10, mButaul);
	DDX_Control(pDX, IDC_BUTDLGONE_11, mButaulhana);
	DDX_Control(pDX, IDC_BUTDLGONE_12, mButauldul);
	DDX_Control(pDX, IDC_DLGONEBUTEXIT, mExitbut);
}


BEGIN_MESSAGE_MAP(COneMenuDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_DLGONEBUTEXIT, OnBnClickedDlgonebutexit)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTDLGONE_4, OnBnClickedButdlgone4)
	ON_BN_CLICKED(IDC_BUTDLGONE_1, OnBnClickedButdlgone1)
	ON_BN_CLICKED(IDC_BUTDLGONE_2, OnBnClickedButdlgone2)
	ON_BN_CLICKED(IDC_BUTDLGONE_3, OnBnClickedButdlgone3)
	ON_BN_CLICKED(IDC_BUTDLGONE_5, OnBnClickedButdlgone5)
	ON_BN_CLICKED(IDC_BUTDLGONE_6, OnBnClickedButdlgone6)
	ON_BN_CLICKED(IDC_BUTDLGONE_7, OnBnClickedButdlgone7)
	ON_BN_CLICKED(IDC_BUTDLGONE_8, OnBnClickedButdlgone8)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// COneMenuDlg 메시지 처리기입니다.

BOOL COneMenuDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void COneMenuDlg::initLoadOne(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_ONE))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS1_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_1);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_1,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT1_1+i,IDS_DLGONEBUTPOS1_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGONEBUT_EXIT,IDS_DLGONEBUTPOS1_EXIT,0);
				SelectFlag=ONEMENU_ONE;
				bEnableDlg=FALSE;
			}
			data.clear();
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
		//InvalidateRect(NULL);
	}
}
void COneMenuDlg::initLoadTow(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_TOW))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS2_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_2);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_2,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT2_1+i,IDS_DLGONEBUTPOS2_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				//DLL버전으로 리소스 로드 사용 되는 방식이 변경된 곳에 적용 한다
				CString DllVersion;
				DllVersion.LoadString(CStaticGDI::hUse,IDS_DLLVERSION);
				if(DllVersion.GetLength())
				{
					if(atoi(DllVersion)>1003)
						mExitbut.LoadPNG(this,IDR_DLGONEBUT2_EXIT,IDS_DLGONEBUTPOS2_EXIT,0);
					else
						mExitbut.LoadPNG(this,IDR_DLGONEBUT_EXIT,IDS_DLGONEBUTPOS2_EXIT,0);
				}
				else
					mExitbut.LoadPNG(this,IDR_DLGONEBUT_EXIT,IDS_DLGONEBUTPOS2_EXIT,0);
				SelectFlag=ONEMENU_TOW;
				bEnableDlg=FALSE;
			}
			data.clear();		
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void COneMenuDlg::initLoadThree(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_THREE))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS3_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_3);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_3,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT3_1+i,IDS_DLGONEBUTPOS3_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGONEBUT3_EXIT,IDS_DLGONEBUTPOS3_EXIT,0);
				SelectFlag=ONEMENU_THREE;
				bEnableDlg=FALSE;
			}
			data.clear();		
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void COneMenuDlg::initLoadFour(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_FOUR))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS4_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_4);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_4,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT4_1+i,IDS_DLGONEBUTPOS4_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGONEBUT4_EXIT,IDS_DLGONEBUTPOS4_EXIT,0);
				SelectFlag=ONEMENU_FOUR;
				bEnableDlg=FALSE;
			}
			data.clear();		
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void COneMenuDlg::initLoadFive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_FIVE))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS5_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_5);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_5,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT5_1+i,IDS_DLGONEBUTPOS5_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGONEBUT5_EXIT,IDS_DLGONEBUTPOS5_EXIT,0);
				SelectFlag=ONEMENU_FIVE;
				bEnableDlg=FALSE;
			}
			data.clear();		
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void COneMenuDlg::initLoadSix(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&ONEMENU_SIX))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGONEBUTPOS6_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGONEMASK_6);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGSKIN1_6,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MAX_BUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_BUTDLGONE_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGONEBUT6_1+i,IDS_DLGONEBUTPOS6_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGONEBUT6_EXIT,IDS_DLGONEBUTPOS6_EXIT,0);
				SelectFlag=ONEMENU_SIX;
				bEnableDlg=FALSE;
			}
			data.clear();		
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void COneMenuDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}
BOOL COneMenuDlg::SettingMask(DWORD mask)
{
	CImage Image;
	CBitmap mpMask;
	if(CStaticGDI::ImageLoad(CStaticGDI::hUse,mask,"IMAGE",Image))
	{
		if(!Image.IsNull())
		{
			mpMask.Attach(HBITMAP(Image));
			COLORREF TansColor1=RGB(254,254,254);
			COLORREF TansColor2=RGB(1,1,1);
			CStaticGDI::SetShapeBitmap(m_hWnd,mpMask,TansColor1,TansColor2,TRUE);
			mpMask.Detach();
			Image.Destroy();
			return TRUE;
		}
	}
	return FALSE;
}
void COneMenuDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}
void COneMenuDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg  X 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedDlgonebutexit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(CDlgControl::pDlgCon)
		CDlgControl::pDlgCon->DlgClose();
}
void COneMenuDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag,r);
}
void COneMenuDlg::AssertExeClick(CHoverButton* but)
{
	char root=0;
	if(CUDLLControl::UDLL)
	{
		if(but->LinkFlag&BUTTON_EXCEPT)
		{
			CUDLLControl::UDLL->GetDriverRoot(DRIVER_DISK,root);
		}
		else
		{
			CUDLLControl::UDLL->GetDriverRoot(DRIVER_CDROM,root);
		}
	}
	if(but)
		but->AssertExe(root);
}
HBRUSH COneMenuDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	pDC->SetBkMode(TRANSPARENT); 
	return (HBRUSH)GetStockObject(NULL_BRUSH); 
	return hbr;
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(1) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();	
	if(mButHana.LinkFlag&BUTTON_POP)
	{
		Clicked(mButHana.Link,NULL);
	}
	else if(mButHana.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButHana);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButHana.LinkFlag,mButHana.Link);
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(2) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButDul.LinkFlag&BUTTON_POP)
	{
		Clicked(mButDul.Link,NULL);
	}
	else if(mButDul.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButDul);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButDul.LinkFlag,mButDul.Link);
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(3) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButSett.LinkFlag&BUTTON_POP)
	{
		Clicked(mButSett.Link,NULL);
	}
	else if(mButSett.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButSett);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButSett.LinkFlag,mButSett.Link);
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(4) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButNet.LinkFlag&BUTTON_POP)
	{
		Clicked(mButNet.Link,NULL);
	}
	else if(mButNet.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButNet);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButNet.LinkFlag,mButNet.Link);
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(5) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButDasos.LinkFlag&BUTTON_POP)
	{
		Clicked(mButDasos.Link,NULL);
	}
	else if(mButDasos.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButDasos);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButDasos.LinkFlag,mButDasos.Link);
	}
}
//**----------------------------------------------------------
//** 첫번째 Dlg 항목(6) 버튼
//**----------------------------------------------------------
void COneMenuDlg::OnBnClickedButdlgone6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButausos.LinkFlag&BUTTON_POP)
	{
		Clicked(mButausos.Link,NULL);
	}
	else if(mButausos.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButausos);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButausos.LinkFlag,mButausos.Link);
	}
}
void COneMenuDlg::OnBnClickedButdlgone7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButIrgob.LinkFlag&BUTTON_POP)
	{
		Clicked(mButIrgob.Link,NULL);
	}
	else if(mButIrgob.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButIrgob);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButIrgob.LinkFlag,mButIrgob.Link);
	}
}

void COneMenuDlg::OnBnClickedButdlgone8()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
	if(mButaudal.LinkFlag&BUTTON_POP)
	{
		Clicked(mButaudal.Link,NULL);
	}
	else if(mButaudal.LinkFlag&BUTTON_ASSERTEXE)
	{
		AssertExeClick(&mButaudal);
	}
	else
	{
		CStaticGDI::MyShellExecute(mButaudal.LinkFlag,mButaudal.Link);
	}
}

BOOL COneMenuDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE: DlgClose();
				return TRUE;
			case VK_RETURN:
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
HRESULT COneMenuDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT COneMenuDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}

