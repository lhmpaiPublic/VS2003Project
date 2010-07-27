// PopCertiGuide.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "PopCertiGuide.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopCertiGuide dialog


CPopCertiGuide::CPopCertiGuide(CWnd* pParent /*=NULL*/)
	: CDialog(CPopCertiGuide::IDD, pParent),
	flag(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopCertiGuide)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopCertiGuide::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopCertiGuide)
	DDX_Control(pDX, IDOK, m_ButtonOK);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopCertiGuide, CDialog)
	//{{AFX_MSG_MAP(CPopCertiGuide)
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopCertiGuide message handlers
BOOL CPopCertiGuide::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_PUBLICGUIDE),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_CERTIGUIDE))->SetBitmap(hBmp);
	GetObject(hBmp,sizeof(BITMAP),&bmp);
//	CloseHandle(hBmp);

	if(flag == FALSE)
	{
		m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
		flag = TRUE;
	}
	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCERTIGUIDE_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	RECT rc;
	GetWindowRect(&rc);
	int cx=bmp.bmWidth;
	int hcx=cx/2;
	int cy=bmp.bmHeight;
	int hcy=cy/2;
	int hpcx=SVdlg->SVrc.x+((SVdlg->SVrc.width)/2);
	int hpcy=SVdlg->SVrc.y+((SVdlg->SVrc.heigth)/2);
	SetWindowPos(NULL,hpcx- hcx,hpcy- hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPopCertiGuide::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();
	CDialog::OnOK();
}

void CPopCertiGuide::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}
