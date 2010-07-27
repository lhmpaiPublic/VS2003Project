// TabResistDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "UDLLControl.h"
#include "TabModify.h"	// Added by ClassView
#include "TabResist.h"	// Added by ClassView
#include "TabResistDlg.h"
#include "SVMassangerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabResistDlg dialog


CTabResistDlg::CTabResistDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTabResistDlg::IDD, pParent),
	bvisible(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CTabResistDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_tabModify = NULL;
	m_tabResist = NULL;
}


void CTabResistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabResistDlg)
	DDX_Control(pDX, IDC_TAB1, m_tabctrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabResistDlg, CDialog)
	//{{AFX_MSG_MAP(CTabResistDlg)
	ON_WM_CLOSE()
	ON_NOTIFY(TCN_SELCHANGING, IDC_TAB1, OnSelchangingTab1)
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabResistDlg message handlers

BOOL CTabResistDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_tabResist = new CTabResist(SVdlg);
	m_tabResist->Create(CTabResist::IDD, &m_tabctrl);
	m_tabctrl.AddTab(m_tabResist, "등록", 0);
	m_tabResist->m_pTab = &m_tabctrl;

	m_tabModify = new CTabModify(SVdlg);
	m_tabModify->Create(CTabModify::IDD, &m_tabctrl);
	m_tabctrl.AddTab(m_tabModify, "수정", 0);

	m_tabctrl.SetSelectedColor(RGB(0, 0, 255));
	m_tabctrl.SetMouseOverColor(RGB(255, 255, 255));

	if(!CSVMassangerDlg::Card->bOpen(1))
		return FALSE;
	CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
	if(CSVMassangerDlg::Card->Command("00200081083030303030303030") == "9000")
	{
		m_tabctrl.SetCurFocus(1);
		m_tabctrl.SetCurFocus(0);
	}
	else
	{
		m_tabctrl.SetCurFocus(1);
		m_tabctrl.EnableTab(0, FALSE);
	}
	UpdateData(FALSE);
	RECT rc;
	GetWindowRect(&rc);
	int sx=rc.right-rc.left;
	int sy=rc.bottom-rc.top;
	int hpcx=(CSVMassangerDlg::GL->nDesktopWidth/2)-(sx/2);
	int hpcy=(CSVMassangerDlg::GL->nDesktopHeight/2)-(sy/2);
	SetWindowPos(NULL,hpcx,hpcy,sx,sy,SWP_NOZORDER|SWP_NOREPOSITION);
	bvisible=TRUE;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTabResistDlg::OnOK() 
{
	if(CSVMassangerDlg::GL->bSmartM)
		CSVMassangerDlg::UDll->init();
	// TODO: Add extra validation here
	switch(m_tabctrl.GetCurSel()) 
	{
	case 0:
		{
			if(m_tabResist->ChangePin() == TRUE)
				CDialog::OnOK();
		}break;
	case 1:
		{
			if(m_tabModify->ChangePin() == TRUE)
				CDialog::OnOK();
		}break;
	}
}

void CTabResistDlg::OnClose() 
{
	// TODO: Add your message handler code here and/or call default
	if (m_tabResist)
	{
		delete m_tabResist;
	}

	if (m_tabModify)
	{
		delete m_tabModify;
	}
	CDialog::OnClose();
}

BOOL CTabResistDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
 
    if ( WM_KEYDOWN == pMsg->message && VK_RETURN == pMsg->wParam )
        OnOK();

	return CDialog::PreTranslateMessage(pMsg);
}

void CTabResistDlg::OnSelchangingTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	if(m_tabctrl.GetCurFocus() == 1)
	{
		if(!CSVMassangerDlg::Card->bOpen(1))
			return;
		CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
		
		if(CSVMassangerDlg::Card->Command("00200081083030303030303030") == "9000")
		{
			MessageBox("등록 후 수정하실 수 있습니다", "MainPlug", MB_OK);
			m_tabctrl.SetCurFocus(0);
 		}
	}	
	*pResult = 0;
}
void CTabResistDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnCancel();
	}
}
