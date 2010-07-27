// PopCustomDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "PopCustomDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopCustomDlg dialog


CPopCustomDlg::CPopCustomDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopCustomDlg::IDD, pParent),
	GL(NULL)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopCustomDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopCustomDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopCustomDlg)
	DDX_Control(pDX, IDC_LIST1, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopCustomDlg, CDialog)
	//{{AFX_MSG_MAP(CPopCustomDlg)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopCustomDlg message handlers

BOOL CPopCustomDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(!GL)
		GL=SVdlg->GL;
	m_List.InitList(LISTBOX_BACK_COLOR, LISTBOX_TEXT_COLOR, LISTBOX_SEL_COLOR, 24, 24);
	m_List.SetGrid(FALSE); 

	m_List.AddIcon(IDI_POP_1);
	m_List.SetWindowPos(NULL, 13, 45, 180, 64, SWP_NOZORDER);

	m_List.AddString("F&&Q", 0);
	m_List.AddString("ÀçÃæÀü", 0);
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int cy=rc.bottom-rc.top;
	POS Prc;
	Prc=SVdlg->SVrc;
	int hpcx=Prc.x-cx;
	int hpcy=Prc.y+175;
	SetWindowPos(NULL,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

LRESULT CPopCustomDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	int idx = 0;
	CString encData = "", Url;
	switch(idx = m_List.GetCurSel())
	{
	case 0 :
		{
			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("090", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url = URL_T_MONEY_FAQ;
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}

			GL->bShowDlgflag = TRUE;
		}	break;
	case 1 :
		{
			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("100", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url = URL_T_MONEY_CHARGING;
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}

			GL->bShowDlgflag = TRUE;
		}
	}
	return S_OK;
}
