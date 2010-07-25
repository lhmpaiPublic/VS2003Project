// MemSecDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MemSecDlg.h"
#include "DlgControl.h"
#include "../Memory/UDLLControl.h"
#include ".\memsecdlg.h"


// CMemSecDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMemSecDlg, CDialog)
CMemSecDlg::CMemSecDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMemSecDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	bDataLoad(FALSE)
{
}

CMemSecDlg::~CMemSecDlg()
{
}

void CMemSecDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCBUT_MEMSEC_0, mExit);
	DDX_Control(pDX, IDCBUT_MEMSEC_1, mButOk);
}


BEGIN_MESSAGE_MAP(CMemSecDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDCBUT_MEMSEC_0, OnBnClickedMemsec0)
	ON_BN_CLICKED(IDCBUT_MEMSEC_1, OnBnClickedMemsec1)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
	ON_BN_CLICKED(IDCRADIO_MEMSEC_2, OnBnClickedMemsec2)
	ON_BN_CLICKED(IDCRADIO_MEMSEC_3, OnBnClickedMemsec3)
END_MESSAGE_MAP()


// CMemSecDlg 메시지 처리기입니다.
BOOL CMemSecDlg::SettingMask(DWORD mask)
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
void CMemSecDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CMemSecDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(bDataLoad==FALSE)
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_MEMSECDLGPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_MEMSECDLGL_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_MEMSECDLG_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_MEMSECDLGBUT_EXIT,IDS_MEMSECDLGPOS_X,0);
				mButOk.LoadPNG(this,IDR_MEMSECDLGBUT_OK,IDS_MEMSECDLGPOS_OK,0);
				RidioSetting(IDCRADIO_MEMSEC_2,IDS_MEMSECDLGPOS_RIDIOS);
				bDataLoad=TRUE;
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
	if(CUDLLControl::UDLL->Memory_Securityset())
	{
		Ridio[0]->SetCheck(TRUE);
		Ridio[1]->SetCheck(FALSE);
	}
	else
	{
		Ridio[0]->SetCheck(FALSE);
		Ridio[1]->SetCheck(TRUE);
	}
}
void CMemSecDlg::RidioSetting(DWORD Id, DWORD pos)
{
	for(int i = 0; i < MEMSEC_RIDIOMAXNUM; i++)
	{
		Ridio[i]=(CButton *)GetDlgItem(Id+i);
		if(Ridio[i])
		{
			CStaticGDI::RIDIOSettingPos(this,Ridio[i], pos+i);
		}
	}
}
void CMemSecDlg::Clicked(DWORD flag, RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag,r);
}
BOOL CMemSecDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMemSecDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
}

HBRUSH CMemSecDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
	return hbr;
}

void CMemSecDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

void CMemSecDlg::OnBnClickedMemsec0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}

void CMemSecDlg::OnBnClickedMemsec1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUDLLControl::UDLL->ChangeSecuritySector(m_hWnd, !(Ridio[0]->GetCheck()==1));
}
HRESULT CMemSecDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CMemSecDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}
void CMemSecDlg::OnBnClickedMemsec2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(CUDLLControl::UDLL->ChangeSecuritySector(m_hWnd, !(Ridio[0]->GetCheck()==1))==FALSE)
	{
		Ridio[0]->SetCheck(FALSE);
		Ridio[1]->SetCheck(TRUE);
	}
}

void CMemSecDlg::OnBnClickedMemsec3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(CUDLLControl::UDLL->ChangeSecuritySector(m_hWnd, !(Ridio[0]->GetCheck()==1))==FALSE)
	{
		Ridio[0]->SetCheck(TRUE);
		Ridio[1]->SetCheck(FALSE);
	}
}
