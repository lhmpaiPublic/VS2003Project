// ManualDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ManualDlg.h"
#include "DlgControl.h"
#include ".\manualdlg.h"

// CManualDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CManualDlg, CDialog)
CManualDlg::CManualDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CManualDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	DataLoad(0)
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CManualDlg::~CManualDlg()
{
}

void CManualDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MANUALBUT_EXIT, mExitbut);
	DDX_Control(pDX, IDC_MANUALBUT_1, mbutF);
}


BEGIN_MESSAGE_MAP(CManualDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_MANUALBUT_EXIT, OnBnClickedManualbutExit)
	ON_BN_CLICKED(IDC_MANUALBUT_1, OnBnClickedManualbut1)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


BOOL CManualDlg::SettingMask(DWORD mask)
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
void CManualDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CManualDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos, DWORD source)
{
	if(DataLoad!=source)
	{
		CString src;
		src.LoadString(CStaticGDI::hUse,source);
		if(src.GetLength())
		{
			vector<int> srcdate;
			_STRING::Tokenize((LPSTR)(LPCTSTR)src, srcdate);
			if(srcdate[0])
			{
				pfunc=f;
				CString str;
				vector<int> data;
				str.LoadString(CStaticGDI::hUse,srcdate[1]);
				_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(srcdate[2]);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,srcdate[3],"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				int d =data[0];
				for(int i = 0; i < data[0]; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_MANUALBUT_EXIT+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,srcdate[4]+i,(srcdate[5])+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				DataLoad=source;
				bEnableDlg=FALSE;
				data.clear();
			}
		}
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
// CManualDlg 메시지 처리기입니다.
void CManualDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}

BOOL CManualDlg::PreTranslateMessage(MSG* pMsg)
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

BOOL CManualDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CManualDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

HBRUSH CManualDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	if(nCtlColor==CTLCOLOR_EDIT)
	{
		return hbr;
	}
	pDC->SetBkMode(TRANSPARENT); 
	return (HBRUSH)GetStockObject(NULL_BRUSH); 
}
void CManualDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag, r);
}
void CManualDlg::OnBnClickedManualbutExit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}

void CManualDlg::OnBnClickedManualbut1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(mbutF.LinkFlag&BUTTON_POP)
	{
		Clicked(mbutF.Link,NULL);
	}
	else
	{
		CStaticGDI::MyShellExecute(mbutF.LinkFlag,mbutF.Link);
	}
}
HRESULT CManualDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CManualDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}