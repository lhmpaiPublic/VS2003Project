// ModifyDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ModifyDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "DlgControl.h"
#include ".\modifydlg.h"


// CModifyDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CModifyDlg, CDialog)
CModifyDlg::CModifyDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CModifyDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	SelectFlag(0),
	mPass(_T("")),
	mNewPass(_T("")),
	mRePass(_T(""))
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CModifyDlg::~CModifyDlg()
{
}

void CModifyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCBUT_MODIFY_0, mExit);
	DDX_Control(pDX, IDCBUT_MODIFY_1, mButOk);
	DDX_Text(pDX, IDCEDIT_MODIFY_1, mPass);
	DDV_MaxChars(pDX, mPass, 8);
	DDX_Text(pDX, IDCEDIT_MODIFY_2, mNewPass);
	DDV_MaxChars(pDX, mNewPass, 8);
	DDX_Text(pDX, IDCEDIT_MODIFY_3, mRePass);
	DDV_MaxChars(pDX, mRePass, 8);
}


BEGIN_MESSAGE_MAP(CModifyDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDCBUT_MODIFY_0, OnBnClickedModify0)
	ON_BN_CLICKED(IDCBUT_MODIFY_1, OnBnClickedModify1)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// CModifyDlg 메시지 처리기입니다.
// CLoginDlg 메시지 처리기입니다.
BOOL CModifyDlg::SettingMask(DWORD mask)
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
void CModifyDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CModifyDlg::initActive_Resi(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&MODIFYDLG_RESI))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_MODIFYREPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_MODIFYRE_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_MODIFYRE_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_MODIFY_X,IDS_MODIFYREPOS_X,0);
				mButOk.LoadPNG(this,IDR_MODIFYRE_OK,IDS_MODIFYREPOS_OK,0);
				EditSetting(IDCEDIT_MODIFY_1,IDS_MODIFYREPOS_PASS);
				SelectFlag=MODIFYDLG_RESI;
				bEnableDlg=FALSE;
			}
			data.clear();
		}
	}
	SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
	ShowWindow(SW_SHOW);
	bEnableDlg=TRUE;
	//InvalidateRect(NULL);
}
void CModifyDlg::initActive_Modi(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&MODIFYDLG_MODI))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_MODIFYMOPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_MODIFYMO_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_MODIFYMO_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_MODIFY_X,IDS_MODIFYMOPOS_X,0);
				mButOk.LoadPNG(this,IDR_MODIFYMO_OK,IDS_MODIFYMOPOS_OK,0);
				EditSetting(IDCEDIT_MODIFY_1,IDS_MODIFYMOPOS_PASS);
				SelectFlag=MODIFYDLG_MODI;
				bEnableDlg=FALSE;
			}
			data.clear();
		}
	}
	SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
	ShowWindow(SW_SHOW);
	bEnableDlg=TRUE;
	//InvalidateRect(NULL);
}
HBRUSH CModifyDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CModifyDlg::EditSetting(DWORD Id, DWORD pos)
{
	CWnd* p=NULL;
	for(int i = 0; i < MODIFY_EDITMAXNUM; i++)
	{
		p=GetDlgItem(Id+i);
		if(p)
		{
			CStaticGDI::EditSettingPos(this,p, pos+i);
		}
		if(i==0)
			p->SetFocus();
	}
}

void CModifyDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
}

void CModifyDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CDialog::OnMouseMove(nFlags, point);
}
void CModifyDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag, r);
}
void CModifyDlg::OnBnClickedModify0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}
//**----------------------------------------------------------
//** 등록수정 확인 버튼
//**----------------------------------------------------------
void CModifyDlg::OnBnClickedModify1()
{
	BOOL b=FALSE;
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(CSmartCardInfo::cardinfo)
	{
		CString pass=""; CString newpass=""; CString repass="";
		if(SelectFlag&MODIFYDLG_RESI)
		{
			GetDlgItemText(IDCEDIT_MODIFY_2, newpass);
			GetDlgItemText(IDCEDIT_MODIFY_3, repass);
			if(CSmartCardInfo::cardinfo->checkPwdUse(m_hWnd,CStaticSmartCard::Pass_NULL,newpass, repass))
			{
				if(CSmartCardInfo::cardinfo->SmartCardPassChange(m_hWnd, CStaticSmartCard::Pass_NULL,newpass))
				{
					MessageBox("등록완료", "비밀번호등록", MB_OK);
					DlgClose();
					b=TRUE;
				}
			}

		}
		else if(SelectFlag&MODIFYDLG_MODI)
		{
			GetDlgItemText(IDCEDIT_MODIFY_1, pass);
			GetDlgItemText(IDCEDIT_MODIFY_2, newpass);
			GetDlgItemText(IDCEDIT_MODIFY_3, repass);
			if(CSmartCardInfo::cardinfo->checkPwdUse(m_hWnd, pass,newpass, repass))
			{
				if(CSmartCardInfo::cardinfo->SmartCardPassChange(m_hWnd, pass,newpass))
				{
					MessageBox("수정완료", "비밀번호수정", MB_OK);
					DlgClose();
					b=TRUE;
				}
			}
		}
		SetDlgItemText(IDCEDIT_MODIFY_1, "");
		SetDlgItemText(IDCEDIT_MODIFY_2, "");
		SetDlgItemText(IDCEDIT_MODIFY_3, "");
	}
}

BOOL CModifyDlg::PreTranslateMessage(MSG* pMsg)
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
			case VK_RETURN: OnBnClickedModify1();
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
HRESULT CModifyDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CModifyDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}