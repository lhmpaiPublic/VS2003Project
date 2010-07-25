// TrayOptionDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyQWidget.h"
#include "TrayOptionDlg.h"
#include "MyQWidgetDlg.h"
#include "MyHelpClass/BIniFile.h"


// CTrayOptionDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CTrayOptionDlg, CDialog)
CTrayOptionDlg::CTrayOptionDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTrayOptionDlg::IDD, pParent)
{
}

CTrayOptionDlg::~CTrayOptionDlg()
{
}

void CTrayOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CTrayOptionDlg, CDialog)
	ON_WM_ACTIVATEAPP()
	ON_BN_CLICKED(IDC_CHECK_TOPMOST, OnBnClickedCheckTopmost)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


// CTrayOptionDlg 메시지 처리기입니다.
#define  TROP_X 225
#define  TROP_Y 110
BOOL CTrayOptionDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CPoint pos;
	GetCursorPos(&pos);
	int nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
	int nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
	SetWindowPos(&CWnd::wndTop,nDesktopWidth - TROP_X,nDesktopHeight - TROP_Y,0,0,SWP_NOZORDER|SWP_NOSIZE);
	CButton *pButton = (CButton*)GetDlgItem(IDC_CHECK_TOPMOST);
	CString regdat;
	regdat = AfxGetApp()->GetProfileString("WidgetImageTest","TopMost");
	if(regdat.Compare("FALSE")!=0)
	{
		pButton->SetCheck(1);
	}
	else
	{
		pButton->SetCheck(0);
	}
	//pButton->EnableWindow(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CTrayOptionDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==FALSE)
	{
		SendMessage(WM_CLOSE);
	}
}

void CTrayOptionDlg::OnBnClickedCheckTopmost()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CButton *pButton = (CButton*)GetDlgItem(IDC_CHECK_TOPMOST);
	switch (pButton->GetCheck())  // 버튼의 상태를 체크
	{
	case 0 :   // unchecked
		AfxGetApp()->WriteProfileString("WidgetImageTest","TopMost", "FALSE");
		if(CBIniFile::ini->ini_WidgetActiveWindow()==TRUE)
		{
			CStaticGDI::pMainWnd->ShowHideWndSet(MAINWIN_NOTOMOSTSHOW);
		}
		break;
	case 1 :  // checked
		AfxGetApp()->WriteProfileString("WidgetImageTest","TopMost", "TRUE");
		if(CBIniFile::ini->ini_WidgetActiveWindow()==TRUE)
		{
			CStaticGDI::pMainWnd->ShowHideWndSet(MAINWIN_TOMOSTSHOW);
		}
		else
		{
			CStaticGDI::pMainWnd->ShowHideWndSet(MAINWIN_TOMOSTHIDE);
		}
		break;
	default :  // indeterminated
		break;
	}

}

void CTrayOptionDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	/*CRect rc;
	GetWindowRect(&rc);
	char h[256];
	sprintf(h,"%d,%d,%d,%d",rc.top,rc.right,rc.bottom,rc.left);
	MessageBox(h);*/
	CDialog::OnLButtonDown(nFlags, point);
}
