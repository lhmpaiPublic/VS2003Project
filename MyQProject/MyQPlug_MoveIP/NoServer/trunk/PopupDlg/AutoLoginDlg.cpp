// AutoLoginDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AutoLoginDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "DlgControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// CAutoLoginDlg 대화 상자입니다.
CAutoLoginDlg* CAutoLoginDlg::autolog=NULL;
IMPLEMENT_DYNAMIC(CAutoLoginDlg, CDialog)
CAutoLoginDlg::CAutoLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAutoLoginDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	bDataLoad(0),
	mUserid(_T("")),
	mPass(_T("")),
	mRePass(_T("")),
	uId(""),
	uPass(""),
	bAutoLogin(FALSE)
{
	autolog=this;
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CAutoLoginDlg::~CAutoLoginDlg()
{
}

void CAutoLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCBUT_AUTOLOGIN_0, mExit);
	DDX_Control(pDX, IDCBUT_AUTOLOGIN_1, mButCancel);
	DDX_Control(pDX, IDCBUT_AUTOLOGIN_2, mButOk);
	DDX_Text(pDX, IDCEDIT_AUTOLOGIN_4, mUserid);
	DDX_Text(pDX, IDCEDIT_AUTOLOGIN_5, mPass);
	DDX_Text(pDX, IDCEDIT_AUTOLOGIN_6, mRePass);
}


BEGIN_MESSAGE_MAP(CAutoLoginDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDCBUT_AUTOLOGIN_0, OnBnClickedAutologin0)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDCBUT_AUTOLOGIN_1, OnBnClickedAutologin1)
	ON_BN_CLICKED(IDCBUT_AUTOLOGIN_2, OnBnClickedAutologin2)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// CAutoLoginDlg 메시지 처리기입니다.
BOOL CAutoLoginDlg::SettingMask(DWORD mask)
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
void CAutoLoginDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CAutoLoginDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(bDataLoad==FALSE)
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_AUTOLOGINDLGPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_AUTOLOGIN_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_AUTOLOGIN_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_AUTOLOGINBUT_X,IDS_AUTOLOGINDLGPOS_X,0);
				mButCancel.LoadPNG(this,IDR_AUTOLOGINBUT_CANCEL,IDS_AUTOLOGINDLGPOS_CANCEL,0);
				mButOk.LoadPNG(this,IDR_AUTOLOGINBUT_OK,IDS_AUTOLOGINDLGPOS_OK,0);
				bDataLoad=TRUE;
				bEnableDlg=FALSE;
			}
			data.clear();
		}
	}
	if(bAutoLogin)
	{
		EditSetting(IDCEDIT_AUTOLOGIN_4,0);
		mButCancel.EnableWindow(TRUE);
		mButOk.EnableWindow(FALSE);

	}
	else
	{
		EditSetting(IDCEDIT_AUTOLOGIN_4,IDS_AUTOLOGINDLGPOS_ID);
		mButCancel.EnableWindow(FALSE);
		mButOk.EnableWindow(TRUE);
	}
	if(bEnableDlg==FALSE)
	{
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
void CAutoLoginDlg::EditSetting(DWORD Id, DWORD pos)
{
	CWnd* p=NULL;
	for(int i = 0; i < AUTOLOGIN_EDITMAXNUM; i++)
	{
		p=GetDlgItem(Id);
		if(p)
		{
			if(pos)
				CStaticGDI::EditSettingPos(this,GetDlgItem(Id+i), pos+i);
			else
				CStaticGDI::EditSettingPos(this,GetDlgItem(Id+i), 0);
		}
		if(i==0)
			p->SetFocus();
	}
}
void CAutoLoginDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
}

void CAutoLoginDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}
//**----------------------------------------------------------
//** 자동로그인  X 버튼
//**----------------------------------------------------------
void CAutoLoginDlg::OnBnClickedAutologin0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}

HBRUSH CAutoLoginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
void CAutoLoginDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag, r);
}
//**----------------------------------------------------------
//** 자동로그인 해제 버튼
//**----------------------------------------------------------
void CAutoLoginDlg::OnBnClickedAutologin1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(SmartCardConnectFindding())
	{
		if(CSmartCardInfo::cardinfo->AutoLoginDelete())
		{
			MessageBox("자동로그인이 해제되었습니다","자동로그인해제");
			DlgClose();
		}
		/*	if(mButCancel.LinkFlag&BUTTON_POP)
		{
		Clicked(mButCancel.Link,NULL);
		}*/
		mUserid = "";mPass=""; mRePass=""; 
		UpdateData(FALSE);
	}
}
//**----------------------------------------------------------
//** 자동로그인 설정 버튼
//**----------------------------------------------------------
void CAutoLoginDlg::OnBnClickedAutologin2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(SmartCardConnectFindding())
	{
		UpdateData(TRUE);
		if(mPass==mRePass)
		{
			//uId=mUserid; uPass=mPass;
			idandpass_encode();
			if(CSmartCardInfo::cardinfo->AutoLoginSave())
			{
				MessageBox("자동로그인이 설정 되었습니다","자동로그인설정");
				DlgClose();
			}
		}
		/*	if(mButCancel.LinkFlag&BUTTON_POP)
		{
		Clicked(mButCancel.Link,NULL);
		}*/
		mUserid = "";mPass=""; mRePass=""; 
		UpdateData(FALSE);
	}
	DlgClose();
}

BOOL CAutoLoginDlg::PreTranslateMessage(MSG* pMsg)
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
typedef int (WINAPI *BASE)(const void*, int, char* );
#define ENCOD_BUFF 32

//Id: test2  -> t**e*s*t2  -> base64암호화 하여 전달
//Pw: 1234567 -> 12**3*4567 -> base64암호화 하여 전달

void CAutoLoginDlg::idandpass_encode()
{
	HINSTANCE hDll = NULL;
	BASE ipfnBase64;
	BASE ipfnBase64de;
	if(hDll = LoadLibrary("EncodeWeb.dll"))
	{
		char cid[ENCOD_BUFF], cpass[ENCOD_BUFF];
		resultchange(mUserid,cid,TRUE);
		resultchange(mPass,cpass,FALSE);
		char rid[ENCOD_BUFF], rpass[ENCOD_BUFF];
		memset(rid,0,ENCOD_BUFF);
		memset(rpass,0,ENCOD_BUFF);
		ipfnBase64 = (BASE)GetProcAddress(hDll, "ks_base64_encode");
		ipfnBase64de = (BASE)GetProcAddress(hDll, "ks_base64_decode");

		ipfnBase64((void*)(LPCSTR)cid, (int)strlen(cid), rid);
		ipfnBase64((void*)(LPCTSTR)cpass, (int)strlen(cpass),rpass);
		uId=rid;
		uPass=rpass;
		FreeLibrary(hDll); hDll=NULL;
	}
}
//pass = 1 id=2
void CAutoLoginDlg::resultchange(CString dt, char buf[], BOOL b)
{
	char rnd[5];
	memset(rnd,0,sizeof(rnd));
	char r[32];
	memset(r,0,sizeof(r));
	for(int i=0; i<4; i++)
		rnd[i]=(char)(rand()%10+48);
	if(b)
		sprintf(r,"%c%c%c%c%c%c%c%s",dt.GetAt(0),rnd[0],rnd[1],dt.GetAt(1),rnd[2],dt.GetAt(2),rnd[3],dt.Mid(3,dt.GetLength()-3));
	else
		sprintf(r,"%c%c%c%c%c%c%s",dt.GetAt(0),dt.GetAt(1),rnd[0],rnd[1],dt.GetAt(2),rnd[2],dt.Mid(3,dt.GetLength()-2));
	memcpy(buf,r,32);
}
HRESULT CAutoLoginDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CAutoLoginDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}
BOOL CAutoLoginDlg::SmartCardConnectFindding()
{
	if(CSmartCardInfo::cardinfo)
	{
		if(CSmartCardInfo::cardinfo->reinitSmartCard(FALSE))
		{
			return TRUE;
		}
	}
	_SFILE::logfile("12031");
	MessageBox("카드를 다시 장착해주세요","자동로그인");
	return FALSE;
}