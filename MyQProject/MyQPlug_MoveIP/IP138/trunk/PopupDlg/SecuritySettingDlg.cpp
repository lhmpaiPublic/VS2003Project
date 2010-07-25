// SecuritySettingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SecuritySettingDlg.h"
#include "../SmartCard/SmartCardInfo.h"
#include "Dlgcontrol.h"
#include ".\securitysettingdlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// CSecuritySettingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSecuritySettingDlg, CDialog)
CSecuritySettingDlg::CSecuritySettingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSecuritySettingDlg::IDD, pParent),
	bEnableDlg(FALSE),
	Width(0),
	Height(0),
	bDataLoad(FALSE)
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CSecuritySettingDlg::~CSecuritySettingDlg()
{
}

void CSecuritySettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCBUT_SSTTING_0, mExit);
	DDX_Control(pDX, IDCBUT_SSTTING_1, mButOk);
	DDX_Control(pDX, IDCBUT_SSTTING_2, mButFind);
}


BEGIN_MESSAGE_MAP(CSecuritySettingDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDCBUT_SSTTING_0, OnBnClickedSstting0)
	ON_BN_CLICKED(IDCBUT_SSTTING_1, OnBnClickedSstting1)
	ON_BN_CLICKED(IDCBUT_SSTTING_2, OnBnClickedSstting2)
	ON_BN_CLICKED(IDCRADIO_SSTTING_3, OnBnClickedSstting3)
	ON_BN_CLICKED(IDCRADIO_SSTTING_4, OnBnClickedSstting4)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()

BOOL CSecuritySettingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	bSetttingSecurity=FALSE;
	if(CBIniFile::ini->Security_Settingfind())
	{
		bSetttingSecurity=TRUE;
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
// CSecuritySettingDlg 메시지 처리기입니다.
BOOL CSecuritySettingDlg::SettingMask(DWORD mask)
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
void CSecuritySettingDlg::DlgClose()
{
	if(bEnableDlg)
	{
		ShowWindow(SW_HIDE);	bEnableDlg=FALSE;
	}
}
void CSecuritySettingDlg::initActive(void (CDlgControl::*f)(DWORD,RECT*),POINT pos)
{
	if(bDataLoad==FALSE)
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_SECRITYSTTINGPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				Skinpos.x=data[1];Skinpos.y=data[2];
				Winpos.x=data[3];Winpos.y=data[4];
				SettingMask(IDR_SECURITYSETTING_MASK);
				if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_SECURITYSETTING_SKIN,"IMAGE",SkinImage))
				{
					Width=SkinImage.GetWidth();
					Height=SkinImage.GetHeight();
				}
				mExit.LoadPNG(this,IDR_SECURITYSETTING_X,IDS_SECRITYSTTINGPOS_X,0);
				mButOk.LoadPNG(this,IDR_SECURITYSETTING_OK,IDS_SECRITYSTTINGPOS_OK,0);
				mButFind.LoadPNG(this,IDR_SECURITYSETTING_FIND,IDS_SECRITYSTTINGPOS_FIND,0);
				RidioSetting(IDCRADIO_SSTTING_3,IDS_SECRITYSTTINGPOS_RIDIOS);
				EditSetting(IDCEDIT_SSTTING_6,IDS_SECRITYSTTINGPOS_EDITFIND);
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
		//InvalidateRect(NULL);
	}
	if(bSetttingSecurity)
	{
		Ridio[0]->SetCheck(TRUE);
		Ridio[1]->SetCheck(FALSE);
		mButFind.EnableWindow(TRUE);
	}
	else
	{
		Ridio[0]->SetCheck(FALSE);
		Ridio[1]->SetCheck(TRUE);
		mButFind.EnableWindow(FALSE);
	}
}
void CSecuritySettingDlg::RidioSetting(DWORD Id, DWORD pos)
{
	for(int i = 0; i < SECURITY_RIDIOMAXNUM; i++)
	{
		Ridio[i]=(CButton *)GetDlgItem(Id+i);
		if(Ridio[i])
		{
			CStaticGDI::RIDIOSettingPos(this,Ridio[i], pos+i);
		}
	}
}
void CSecuritySettingDlg::EditSetting(DWORD Id, DWORD pos)
{
	CWnd* p=GetDlgItem(Id);
	if(p)
	{
		CStaticGDI::EditSettingPos(this,p, pos);
	}
}
HBRUSH CSecuritySettingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CSecuritySettingDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
}

void CSecuritySettingDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}
void CSecuritySettingDlg::Clicked(DWORD flag, RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag,r);
}
//**----------------------------------------------------------
//** 보안설정 X 버튼
//**----------------------------------------------------------
void CSecuritySettingDlg::OnBnClickedSstting0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}
//**----------------------------------------------------------
//** 보안설정 확인 버튼
//**----------------------------------------------------------
void CSecuritySettingDlg::OnBnClickedSstting1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(CBIniFile::ini)
	{
		if(Ridio[0]->GetCheck()==1)
		{
			char path[MAX_PATH];
			GetDlgItemText(IDCEDIT_SSTTING_6,path,MAX_PATH);
			CBIniFile::ini->Ini_securitysetting("TRUE",CSmartCardInfo::cardinfo->Chipnum,path);
			bSetttingSecurity=TRUE;
			MessageBox("컴퓨터 보안이 설정되었습니다", "보안설정", MB_OK);
		}
		else
		{
			CBIniFile::ini->Ini_securitysetting("FALSE","","");
			SetDlgItemText(IDCEDIT_SSTTING_6,"");
			bSetttingSecurity=FALSE;
			MessageBox("컴퓨터 보안이 해제되었습니다", "보안설정", MB_OK);
		}
	}
	DlgClose();
}
//**----------------------------------------------------------
//** 보안설정 찾기 버튼
//**----------------------------------------------------------
void CSecuritySettingDlg::OnBnClickedSstting2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strFilter;
	strFilter = "Picture Files (bmp.gif.jpg)|*.bmp;*.gif;*.jpg|BMP (*.bmp)|*.bmp|GIF (*.gif)|*.gif|JPG (*.jpg)|*.jpg||";
	CString Filename = _SFILE::Filedialog(TRUE,strFilter);
	if(Filename.GetLength())
	{
		SetDlgItemText(IDCEDIT_SSTTING_6, Filename);
	}
}
//**----------------------------------------------------------
//** 보안설정 설정 라디오 버튼
//**----------------------------------------------------------
void CSecuritySettingDlg::OnBnClickedSstting3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mButFind.EnableWindow(TRUE);
}
//**----------------------------------------------------------
//** 보안설정 해제 라디오 버튼
//**----------------------------------------------------------
void CSecuritySettingDlg::OnBnClickedSstting4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	mButFind.EnableWindow(FALSE);
}


BOOL CSecuritySettingDlg::PreTranslateMessage(MSG* pMsg)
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
			case VK_RETURN: OnBnClickedSstting1();
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
HRESULT CSecuritySettingDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CSecuritySettingDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}
