// PopCertiGuide.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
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
	flag(0),
	GL(NULL)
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
	m_ButtonOK.SetWindowPos(NULL, 131, 459, 226, 485, SWP_NOZORDER|SWP_NOREPOSITION);
	if(flag == FALSE)
	{
		if(!GL)
			GL=SVdlg->GL;
		m_ButtonOK.LoadBitmap(IDB_BUTTON_OK);
		flag = TRUE;
	}
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int hcx=cx/2;
	int cy=rc.bottom-rc.top;
	int hcy=cy/2;
	RECT Prc;
	SVdlg->GetWindowRect(&Prc);
	int hpcx=Prc.left+((Prc.right-Prc.left)/2);
	int hpcy=Prc.top+((Prc.bottom-Prc.top)/2);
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
