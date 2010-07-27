// PopSecurityDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include ".\popsecuritydlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityDlg dialog


CPopSecurityDlg::CPopSecurityDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopSecurityDlg::IDD, pParent),
	flag(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopSecurityDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopSecurityDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopSecurityDlg)
	DDX_Control(pDX, IDOK, m_ButtonOK);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopSecurityDlg, CDialog)
	//{{AFX_MSG_MAP(CPopSecurityDlg)
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityDlg message handlers
BOOL CPopSecurityDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_SECUHELP),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_SECURITYINFO))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);

	CString str;
	vector<int> data;
	int posx=0;
	int posy=0;
	str.LoadString(CSVMassangerDlg::hUse,POINT_SECURITYGUIDE_0);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
	{
		posx=data[1];
		posy=data[2];
	}
	if(data.size())
		data.clear();
	int cx=bmp.bmWidth;
	int hcx=(cx/2)-posx;
	int cy=bmp.bmHeight;
	int hcy=(cy/2)-posy;
	int hpcx=SVdlg->SVrc.x+((SVdlg->SVrc.width)/2);
	int hpcy=SVdlg->SVrc.y+((SVdlg->SVrc.heigth)/2);
	SetWindowPos(NULL,hpcx-hcx,hpcy-hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);

	if(flag == FALSE)
	{
		m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
	}

	str.LoadString(CSVMassangerDlg::hUse,POINT_SECURITYGUIDE_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();

	flag = TRUE;
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,198, LWA_COLORKEY|LWA_ALPHA);
	AnimateWindow(300,AW_SLIDE|AW_ACTIVATE|AW_VER_POSITIVE);
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,255, LWA_COLORKEY|LWA_ALPHA);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPopSecurityDlg::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();	
	AnimateWindow(300,AW_SLIDE|AW_HIDE|AW_VER_POSITIVE);
	CDialog::OnOK();
}

void CPopSecurityDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}

HBRUSH CPopSecurityDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	if(nCtlColor==CTLCOLOR_BTN)
	{
		pDC->SetBkMode(TRANSPARENT); 
		return (HBRUSH)GetStockObject(NULL_BRUSH); 
	}
	return hbr;
}
