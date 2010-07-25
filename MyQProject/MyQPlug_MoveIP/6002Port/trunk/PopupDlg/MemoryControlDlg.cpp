// MemoryControlDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MemoryControlDlg.h"
#include "DlgControl.h"
#include "../Memory/UDLLControl.h"

// CMemoryControlDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMemoryControlDlg, CDialog)
CMemoryControlDlg::CMemoryControlDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMemoryControlDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	bDataLoad(0)
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CMemoryControlDlg::~CMemoryControlDlg()
{
}

void CMemoryControlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_EXIT, mExitbut);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_1, mButHana);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_2, mButDul);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_3, mButSett);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_4, mButNet);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_5, mButDasos);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_6, mButAusos);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_7, mButIrgob);
	DDX_Control(pDX, IDC_MEMCONDLGBUT_8, mButAudal);
}


BEGIN_MESSAGE_MAP(CMemoryControlDlg, CDialog)
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_MEMCONDLGBUT_EXIT, OnBnClickedMemcondlgbutExit)
	ON_BN_CLICKED(IDC_MEMCONDLGBUT_1, OnBnClickedMemcondlgbut1)
	ON_BN_CLICKED(IDC_MEMCONDLGBUT_2, OnBnClickedMemcondlgbut2)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// CMemoryControlDlg 메시지 처리기입니다.

BOOL CMemoryControlDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CMemoryControlDlg::PreTranslateMessage(MSG* pMsg)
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

void CMemoryControlDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

void CMemoryControlDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}
BOOL CMemoryControlDlg::SettingMask(DWORD mask)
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
void CMemoryControlDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CMemoryControlDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(bDataLoad==FALSE)
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_DLGMEMORYCONTROLPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_DLGMEMORYCONTROL_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_DLGMEMORYCONTROL_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				for(int i = 0; i < MEMORY_MAXBUTNUM; i++)
				{
					CWnd* pWnd=GetDlgItem(IDC_MEMCONDLGBUT_1+i);
					if(pWnd)
					{
						if(((CHoverButton*)pWnd)->LoadPNG(this,IDR_DLGMEMORYCONTROLBUT_1+i,IDS_DLGMEMORYCONTROLPOS_1+i,0))
						{
							pWnd->EnableWindow(TRUE);
						}
						else
						{
							pWnd->EnableWindow(FALSE);
						}
					}
				}
				mExitbut.LoadPNG(this,IDR_DLGMEMORYCONTROLBUT_EXIT,IDS_DLGMEMORYCONTROLPOS_EXIT,0);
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
}
//**----------------------------------------------------------
//** MemoryControlDlg  X 버튼
//**----------------------------------------------------------
void CMemoryControlDlg::OnBnClickedMemcondlgbutExit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}

void CMemoryControlDlg::OnBnClickedMemcondlgbut1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	static int b=1;
	CUDLLControl::UDLL->ChangeSecuritySector(m_hWnd, b);
	if(b)
		b=0;
	else
		b=1;

}

void CMemoryControlDlg::OnBnClickedMemcondlgbut2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
HRESULT CMemoryControlDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CMemoryControlDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}