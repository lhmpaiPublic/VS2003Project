// PopPointDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "PopPointDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopPointDlg dialog


CPopPointDlg::CPopPointDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopPointDlg::IDD, pParent)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopPointDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopPointDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopPointDlg)
	DDX_Control(pDX, IDC_LIST1, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopPointDlg, CDialog)
	//{{AFX_MSG_MAP(CPopPointDlg)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopPointDlg message handlers

BOOL CPopPointDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_POINT),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_POINT))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);
	m_List.InitList(LISTBOX_BACK_COLOR, LISTBOX_TEXT_COLOR, LISTBOX_SEL_COLOR, 24, 24);
	m_List.SetGrid(FALSE); 

	m_List.AddIcon(CSVMassangerDlg::hUse, IDI_POP_3);
	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPPOINTDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_List.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();

	CString load;
	load.LoadString(CSVMassangerDlg::hUse, STRING_POP3_0 );
	int MenuCount = atoi(load);
	for(int i = 0; i < MenuCount; i++)
	{
		load.LoadString(CSVMassangerDlg::hUse, STRING_POP3_1+i);
		m_List.AddString(load, 0);
	}

//	m_List.AddString("조회", 0);
//	m_List.AddString("전환", 0);
//	m_List.AddString("기부", 0);
	int cx=bmp.bmWidth;
	int cy=bmp.bmHeight;
	int hpcx=SVdlg->SVrc.x-cx;
	int hpcy=SVdlg->SVrc.y+105;
	SetWindowPos(NULL,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
LRESULT CPopPointDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	int idx = 0;
	CString encData = "", Url;
	switch(idx = m_List.GetCurSel())
	{
	case 0 : //마일리지 조회
		{
			CSVMassangerDlg::GL->bShowDlgflag = TRUE;

			if(CSVMassangerDlg::GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("040", CSVMassangerDlg::GL->ID, CSVMassangerDlg::GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(CSVMassangerDlg::GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else{
				Url.LoadString(CSVMassangerDlg::hUse, URL_POP2_1);
				if(Url!="0")
					ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}

		} 	break;
	case 1 : //마일리지 전환
		{
			CSVMassangerDlg::GL->bShowDlgflag = TRUE;

			if(CSVMassangerDlg::GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("050", CSVMassangerDlg::GL->ID, CSVMassangerDlg::GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(CSVMassangerDlg::GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url.LoadString(CSVMassangerDlg::hUse, URL_POP2_2);
				if(Url!="0")
					ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		}	break;
	case 2 : //마일리지 기부
		{
			CSVMassangerDlg::GL->bShowDlgflag = TRUE;

			if(CSVMassangerDlg::GL->bAutologinCheck == TRUE)
			{
				encData = m_IdPassChange.IdPassKey("060", CSVMassangerDlg::GL->ID, CSVMassangerDlg::GL->Password);
				ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(CSVMassangerDlg::GL->LoginUrl + encData), NULL, SW_SHOWNORMAL);
			}
			else
			{
				Url.LoadString(CSVMassangerDlg::hUse, URL_POP2_3);
				if(Url!="0")
					ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
			}
		}
	}
	return S_OK;
}
