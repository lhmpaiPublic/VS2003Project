// PopInquiryDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "PopInquiryDlg.h"
#include ".\popinquirydlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopInquiryDlg dialog


CPopInquiryDlg::CPopInquiryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopInquiryDlg::IDD, pParent),
	m_CardInfo(pParent),
	GL(NULL)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopInquiryDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopInquiryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopInquiryDlg)
	DDX_Control(pDX, IDC_LIST1, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopInquiryDlg, CDialog)
	//{{AFX_MSG_MAP(CPopInquiryDlg)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopInquiryDlg message handlers

BOOL CPopInquiryDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(!GL)
		GL=SVdlg->GL;
	m_List.InitList(LISTBOX_BACK_COLOR, LISTBOX_TEXT_COLOR, LISTBOX_SEL_COLOR, 24, 24);
	m_List.SetGrid(FALSE); 

	m_List.AddIcon(IDI_POP_1);
	m_List.SetWindowPos(NULL, 13, 45, 180, 96, SWP_NOZORDER);

	m_List.AddString("기본정보", 0);
	m_List.AddString("충전/결제내역 조회", 0);
	m_List.AddString("교통카드번호/잔액조회", 0);
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int cy=rc.bottom-rc.top;
	POS Prc;
	Prc=SVdlg->SVrc;
	int hpcx=Prc.x-cx;
	int hpcy=Prc.y+70;
	SetWindowPos(NULL,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

LRESULT CPopInquiryDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	int idx = 0;
	CString encData = "", Url;
	switch(idx = m_List.GetCurSel())
	{
	case 0 :
		{
			GL->bShowDlgflag = TRUE;

			Url = URL_T_MONEY_BASEINFO;

			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("010", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	case 1 :
		{
			GL->bShowDlgflag = TRUE;

			Url = URL_T_MONEY_CHARGING_LIQUIDATION;

			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("020", GL->ID, GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;
	/*case 2 :
		{
			GL->bShowDlgflag = TRUE;

			Url = "http://www.i-tmoney.com/Modules/MyPage/FRMPPayInfoList.jsp";

			if(GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey(GL->ID, GL->Password, Url);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
		}	break;*/
	case 2 :
		{
			m_CardInfo.DoModal();
		}	break;
	}
	return S_OK;
}
void CPopInquiryDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	m_CardInfo.DestroyWindow();
}
