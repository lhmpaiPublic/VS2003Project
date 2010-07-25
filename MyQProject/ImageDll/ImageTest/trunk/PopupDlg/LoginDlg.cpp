// LoginDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LoginDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "../Memory/UDLLControl.h"
#include "DlgControl.h"
#include ".\logindlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// CLoginDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLoginDlg, CDialog)
CLoginDlg::CLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLoginDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	SelectFlag(0),
	mPass(_T(""))
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CLoginDlg::~CLoginDlg()
{
}

void CLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCBUT_LOGINDLG_0, mExit);
	DDX_Control(pDX, IDCBUT_LOGINDLG_2, mButOk);
	DDX_Control(pDX, IDCBUT_LOGINDLG_1, mButModify);
	DDX_Text(pDX, IDCEDIT_LOGINDLG_4, mPass);
	DDV_MaxChars(pDX, mPass, 8);
}


BEGIN_MESSAGE_MAP(CLoginDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDCBUT_LOGINDLG_0, OnBnClickedLogindlg0)
	ON_BN_CLICKED(IDCBUT_LOGINDLG_1, OnBnClickedLogindlg1)
	ON_BN_CLICKED(IDCBUT_LOGINDLG_2, OnBnClickedLogindlg2)
	ON_WM_TIMER()
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// CLoginDlg 메시지 처리기입니다.
BOOL CLoginDlg::SettingMask(DWORD mask)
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
void CLoginDlg::SecurityDlgClose()
{
	if(CBIniFile::ini->ini_GetSecrityActive())
	{
		KillTimer(0);
		SetTimer(1,1000,NULL);
		ShowWindow(SW_HIDE);
	}
}
void CLoginDlg::DlgClose()
{
	if(CBIniFile::ini->ini_GetSecrityActive()==FALSE)
	{
		if(bEnableDlg)
		{
			ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
		}
	}
}
void CLoginDlg::initActive_Main(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&LOGINDLG_MAIN))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_LOGINMAINPOS_0);
		_SFILE::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_LOGINMAIN_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_LOGINMAIN_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_LOGIN_X,IDS_LOGINMAINPOS_X,0);
				mButOk.LoadPNG(this,IDR_LOGIN_OK,IDS_LOGINMAINPOS_OK,0);
				mButModify.LoadPNG(this,IDR_LOGIN_MODIFY,IDS_LOGINMAINPOS_MODIFY,0);
				EditSetting(IDCEDIT_LOGINDLG_4,IDS_LOGINMAINPOS_PASS);
				SelectFlag=LOGINDLG_MAIN;
				bEnableDlg=FALSE;
			}
			data.clear();
		}
	}
	if(bEnableDlg==FALSE)
	{
		if(CSmartCardInfo::cardinfo->SmartCardLogin)
		{
			if(mButOk.LinkFlag&BUTTON_EXCEPT)
			{
				Clicked(mButOk.Link,NULL);
			}
		}
		else
		{
			SetDlgItemText(IDCEDIT_LOGINDLG_4, "");
			SetWindowPos(&CWnd::wndTopMost,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
			ShowWindow(SW_SHOW);		bEnableDlg=TRUE;		//InvalidateRect(NULL);
		}
	}
}
void CLoginDlg::initActive_Security(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(!(SelectFlag&LOGINDLG_SECURITY))
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_LOGINSECURITYPOS_0);
		_SFILE::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_LOGINSECURITY_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_LOGINSECURITY_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_LOGIN_X,IDS_LOGINSECURITYPOS_X,0);
				mButOk.LoadPNG(this,IDR_LOGIN_OK,IDS_LOGINSECURITYPOS_OK,0);
				mButModify.LoadPNG(this,IDR_LOGIN_MODIFY,IDS_LOGINSECURITYPOS_MODIFY,0);
				EditSetting(IDCEDIT_LOGINDLG_4,IDS_LOGINSECURITYPOS_PASS);
				SelectFlag=LOGINDLG_SECURITY;
			}
			data.clear();
		}
	}
	bEnableDlg=TRUE;
	SetDlgItemText(IDCEDIT_LOGINDLG_4, "");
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
	SetWindowPos(&CWnd::wndTop,hpcx,hpcy,0,0,SWP_NOZORDER|SWP_NOSIZE);
	SetTimer(0,500,NULL);
	ShowWindow(SW_SHOW);
}
void CLoginDlg::EditSetting(DWORD Id, DWORD pos)
{
	CWnd* p=NULL;
	p=GetDlgItem(Id);
	if(p)
	{
		CStaticGDI::EditSettingPos(this,p, pos);
	}
	p->SetFocus();
}
HBRUSH CLoginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CLoginDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
}

void CLoginDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if(!(SelectFlag&LOGINDLG_SECURITY))
	{
		RECT rc;
		GetClientRect(&rc);
		if(rc.top+30>point.y)
			PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CLoginDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag, r);
}
//**----------------------------------------------------------
//** 로그인  X 버튼
//**----------------------------------------------------------
void CLoginDlg::OnBnClickedLogindlg0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}
//**----------------------------------------------------------
//** 로그인 등록수정 버튼
//**----------------------------------------------------------
void CLoginDlg::OnBnClickedLogindlg1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(SelectFlag&LOGINDLG_MAIN)
	{
		//if(mButModify.LinkFlag&BUTTON_POP)
		//{
		//	if(SmartCardConnectFindding())
		//	{
				RECT rc;
				memset(&rc,0,sizeof(RECT));
				GetWindowRect(&rc);
			//	CString  bytetohex = "";
			//	CStaticSmartCard::Changcharbyhex(CStaticSmartCard::Pass_NULL,bytetohex);
			//	if(CSmartCardInfo::cardinfo->SmartCardMangLogin(bytetohex))
				if(TRUE)
				{
					Clicked(DLGLOGIN_MAIN_RESI,&rc);
				}
				else
				{
					Clicked(DLGLOGIN_MAIN_MODI,&rc);
				}
			//}
			//else
			//{
			//	MessageBox("카드를 다시 장착해주세요");
			//}
		//}
	}
}
//**----------------------------------------------------------
//** 로그인 확인 버튼
//**----------------------------------------------------------
void CLoginDlg::OnBnClickedLogindlg2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString pass="";
	//int re;
	GetDlgItemText(IDCEDIT_LOGINDLG_4, pass);
	if(SelectFlag&LOGINDLG_MAIN)
	{
		//if(SmartCardConnectFindding())
		//{
		//	re=CSmartCardInfo::cardinfo->Login(m_hWnd, pass);
		//	if(re==1)
		if(TRUE)
		{
				//AfxGetApp()->WriteProfileString("Widget","number", pass);
			//	if(CUDLLControl::UDLL)
			//	{
			//		_SFILE::logfile("메모리로그인진입");
			//		CUDLLControl::UDLL->AutoPassworld(TRUE);
			//	}
				CSmartCardInfo::cardinfo->SmartCardLogin=1;
				if(mButOk.LinkFlag&BUTTON_EXCEPT)
				{
					Clicked(mButOk.Link,NULL);
				}
				DlgClose();
		}
		//	else if(re==-1)
		//	{
		//		if(mButModify.LinkFlag&BUTTON_POP)
		//		{
		//			RECT rc;
		//			GetWindowRect(&rc);
		//			Clicked(DLGLOGIN_MAIN_RESI,&rc);
		//		}
		//	}
		//}
		//else
		//{
		//	MessageBox("카드를 다시 장착해주세요");
		//}
	}
	else if(SelectFlag&LOGINDLG_SECURITY)
	{
		if(CDlgControl::bLoginDlgHatkey)
		{
			if(pass==CDlgControl::Security_Hotkey||pass==AfxGetApp()->GetProfileString("Widget", "number"))
			{
				CBIniFile::ini->Ini_securitysetting("FALSE","","");
				CDlgControl::bLoginDlgHatkey=FALSE;
				CDlgControl::pDlgCon->LoginDlg_Security(DLGLOGIN_SECURITY_ABSOLUT,NULL);
				DlgClose();
			}
		}
		else if(CSmartCardInfo::cardinfo->SecurityLogin(m_hWnd,pass))
		{
			if(CSmartCardInfo::cardinfo->SecurityChipNumSave())
			{
				if(mButOk.LinkFlag&BUTTON_EXCEPT)
				{
					Clicked(mButOk.Link,NULL);
				}
				DlgClose();
			}
			else
			{
				MessageBox("보안설정한 카드가 아닙니다");
			}
		}
	}
	SetDlgItemText(IDCEDIT_LOGINDLG_4, "");
}

BOOL CLoginDlg::PreTranslateMessage(MSG* pMsg)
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
			case VK_RETURN: OnBnClickedLogindlg2();
				return TRUE;
			case VK_F9:
			case VK_F1:
			case VK_F4:
			case VK_TAB:
				if(SelectFlag&LOGINDLG_SECURITY)
				{
					return TRUE;
				}
			}
		}
		break;
	case WM_SYSKEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE:
			case VK_RETURN:
			case VK_TAB:
			case VK_LWIN:
			case VK_RWIN:
			case VK_F4:
			case VK_F1:
				return TRUE;
			}
		}break;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CLoginDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case 0: 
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
			SetWindowPos(&CWnd::wndTop,hpcx,hpcy,0,0,SWP_NOZORDER|SWP_NOSIZE);
			ShowWindow(SW_SHOW);
		}
		break;
	case 1:
		{
			ShowWindow(SW_HIDE); bEnableDlg=FALSE;  KillTimer(1);
		}
		break;
	}
	CDialog::OnTimer(nIDEvent);
}
HRESULT CLoginDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CLoginDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}
BOOL CLoginDlg::SmartCardConnectFindding()
{
	if(CSmartCardInfo::cardinfo)
	{
		if(CSmartCardInfo::cardinfo->reinitSmartCard(TRUE))
		{
			return TRUE;
		}
	}
	MessageBox("카드를 다시 장착해주세요");
	return FALSE;
}