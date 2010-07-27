// PopCardDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "PopCardDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopCardDlg dialog


CPopCardDlg::CPopCardDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopCardDlg::IDD, pParent),
	GL(NULL)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopCardDlg)
	//}}AFX_DATA_INIT
}


void CPopCardDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopCardDlg)
	DDX_Control(pDX, IDC_LIST1, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopCardDlg, CDialog)
	//{{AFX_MSG_MAP(CPopCardDlg)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopCardDlg message handlers

BOOL CPopCardDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(!GL)
		GL=SVdlg->GL;
	m_List.InitList(LISTBOX_BACK_COLOR, LISTBOX_TEXT_COLOR, LISTBOX_SEL_COLOR, 24, 24);
	m_List.SetGrid(FALSE); 

	m_List.AddIcon(IDI_POP_2);
	m_List.SetWindowPos(NULL, 13, 45, 180, 64, SWP_NOZORDER);

	
	m_List.AddString("일반 카드 등록", 0);
	m_List.AddString("어린이/청소년 카드 등록", 0);
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int cy=rc.bottom-rc.top;
	POS Prc;
	Prc=SVdlg->SVrc;
	int hpcx=Prc.x-cx;
	int hpcy=Prc.y+140;
	SetWindowPos(NULL,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
LRESULT CPopCardDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	int idx = 0;
	CString encData = "", Url;
	switch(idx = m_List.GetCurSel())
	{
	case 0 : //일반 카드 등록
		{
			GL->bShowDlgflag = TRUE;

			Url = URL_T_MONEY_MAN_CHARGING;

			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("070", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		} 	break;
	case 1 : //어린이 카드 등록
		{
			GL->bShowDlgflag = TRUE;

			Url = URL_T_MONEY_CHILD_CHARGING;

			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("080", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		} 	break;
	}
	return S_OK;
}

