// PopSecurityDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "PopSecurityDlg.h"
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
	ON_STN_CLICKED(IDB_POP_SECUHELP, OnStnClickedPopSecuhelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityDlg message handlers
BOOL CPopSecurityDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	if(flag == FALSE)
	{
		m_ButtonOK.LoadBitmap(IDB_BUTTON_OK);
	}

	flag = TRUE;	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPopSecurityDlg::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();	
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

void CPopSecurityDlg::OnStnClickedPopSecuhelp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
