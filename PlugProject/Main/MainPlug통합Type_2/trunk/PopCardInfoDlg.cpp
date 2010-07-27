// PopCardInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include ".\popcardinfodlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopCardInfoDlg dialog


CPopCardInfoDlg::CPopCardInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopCardInfoDlg::IDD, pParent),
	flag(0),
	showflag(FALSE)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopCardInfoDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CPopCardInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopCardInfoDlg)
	DDX_Control(pDX, IDC_EDIT_ISSUEYEAR, m_EditIssue);
	DDX_Control(pDX, IDC_EDIT_COOPERATION, m_EditCooper);
	DDX_Control(pDX, IDC_EDIT_CHIPNUM, m_EditChipnum);
	DDX_Control(pDX, IDC_EDIT_CARDKIND, m_EditCardkind);
	DDX_Control(pDX, IDC_EDIT_APPVERSION, m_EditApp);
	DDX_Control(pDX, IDOK, m_ButtonOK);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopCardInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CPopCardInfoDlg)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopCardInfoDlg message handlers
BOOL CPopCardInfoDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_CARDINFO),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_CARDINFO))->SetBitmap(hBmp);
	GetObject(hBmp,sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);

	CString str;
	vector<int> data;
	int posx=0;
	int posy=0;
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_0);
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
	SetWindowPos(NULL,hpcx- hcx,hpcy- hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);

	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditCardkind.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditCooper.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_3);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditIssue.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_4);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditApp.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_5);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditChipnum.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPCARDINFODLG_6);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();

	if(flag == FALSE)
	{
		m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
	}

	Command();
	flag = TRUE;
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,198, LWA_COLORKEY|LWA_ALPHA);
	AnimateWindow(300,AW_SLIDE|AW_ACTIVATE|AW_VER_POSITIVE);
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,255, LWA_COLORKEY|LWA_ALPHA);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
void CPopCardInfoDlg::Command()
{	
	if(showflag == FALSE)
	{
		if(!CSVMassangerDlg::Card->bOpen(1))
			return;
		///////////AID///////////////////////////////////////////////////////////////////
		CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
		
		Chipnum = CSVMassangerDlg::Card->Command("00CA001108");
		if(Chipnum.Right(4) == "9000")
		{
			Chipnum = Chipnum.Mid(0,16);
		}

		AppVersion = CSVMassangerDlg::Card->Command("00CA002102");
		if(AppVersion.Right(4) == "9000")
		{
			AppVersion = AppVersion.Left(4);
		}

		SCardInfo = CSVMassangerDlg::Card->Command("00B0810011");
		if(SCardInfo.Right(4) == "9000")
		{
			SetDlgItemText(IDC_EDIT_CHIPNUM, Chipnum.Mid(0,4) + "-" + Chipnum.Mid(4,4) + "-" + Chipnum.Mid(8,4) + "-" + Chipnum.Mid(12,4));
			SetDlgItemText(IDC_EDIT_APPVERSION, AppVersion);

			CString kind,cooper,year;

			kind = SCardInfo.Mid(18,4);
			cooper = Chipnum.Mid(2,4);
			year = SCardInfo.Mid(10,8);

			SetDlgItemText(IDC_EDIT_CARDKIND, CardDivision(0, kind));
			CString load;
			load.LoadString(CSVMassangerDlg::hUse, STRING_COOPERATE);
			SetDlgItemText(IDC_EDIT_COOPERATION, load);
			SetDlgItemText(IDC_EDIT_ISSUEYEAR, year.Mid(0,4) + " / " + year.Mid(4,2) + " / " + year.Mid(6,2));
			showflag = TRUE;
		}
	}
	else if(showflag == TRUE)
	{
		SetDlgItemText(IDC_EDIT_CHIPNUM, Chipnum.Mid(0,4) + "-" + Chipnum.Mid(4,4) + "-" + Chipnum.Mid(8,4) + "-" + Chipnum.Mid(12,4));
		SetDlgItemText(IDC_EDIT_APPVERSION, AppVersion);

		CString kind,cooper,year;
			
		kind = SCardInfo.Mid(18,4);
		cooper = Chipnum.Mid(2,4);
		year = SCardInfo.Mid(10,8);

		SetDlgItemText(IDC_EDIT_CARDKIND, CardDivision(0, kind));
		CString load;
		load.LoadString(CSVMassangerDlg::hUse, STRING_COOPERATE);
		SetDlgItemText(IDC_EDIT_COOPERATION, load);
		SetDlgItemText(IDC_EDIT_ISSUEYEAR, year.Mid(0,4) + " / " + year.Mid(4,2) + " / " + year.Mid(6,2));
	}
}

void CPopCardInfoDlg::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();	
	AnimateWindow(300,AW_SLIDE|AW_HIDE|AW_VER_POSITIVE);
	CDialog::OnOK();
}

HBRUSH CPopCardInfoDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(pWnd->GetDlgCtrlID() == IDC_EDIT_CARDKIND)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_COOPERATION)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() ==	IDC_EDIT_ISSUEYEAR)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_APPVERSION)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_CHIPNUM)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	if(nCtlColor==CTLCOLOR_BTN)
	{
		pDC->SetBkMode(TRANSPARENT); 
		return (HBRUSH)GetStockObject(NULL_BRUSH); 
	}
	
	// TODO: Return a different brush if the default is not desired
	return hbr;
}

///////////////////////////////////  Card Justice ///////////////////////////////////////
CString CPopCardInfoDlg::CardDivision(int kind, CString code)
{
	CString result;

	switch(kind)
	{
	case 0:
		{
			if(code == "0001")
				return "PokoUSB";
			if(code == "0003")
				return "Smart Memory";
			if(code == "0004")
				return "PokoUSBPlus";
			else
				return "정의되지 않은 카드";
		}
	case 1:
		{
			if(code == "0001")
				return "AnyQuitous";
			else if(code == "0002")
				return "COEX";
			else if(code == "0003")
				return "Seoul Messe I&C";
			else if(code == "0004")
				return "Sinsnet";
			else if(code == "0005")
				return "Hite";
			else if(code == "0006")
				return "Woongjin";
			else if(code == "0007")
				return "신협중앙회";
			else if(code == "0008")
				return "기업은행";
			else if(code == "0009")
				return "신한은행";
			else if(code == "0010")
				return "서울도시철도";
			else if(code == "0011")
				return "한신대학교";
			else if(code == "0012")
				return "인천지하철공사";
			else if(code == "0013")
				return "생기원";
			else if(code == "0014")
				return "서울유패스";
			else if(code == "0015")
				return "부산하나로카드";
			else if(code == "0016")
				return "마이비";
			else if(code == "0017")
				return "코카콜라";
			else if(code == "0018")
				return "오마일리지";
			else if(code == "0019")
				return "한양대학교";
			else if(code == "0023")
				return "서울메트로";
			else if(code == "1001")
				return "baseSmartMemory";
			else if(code == "1025")
				return "오버츄어";
			else if(code == "1026")
				return "부산은행";
			else
				return "정의되지 않은 제휴사";
		}
	default :
		{
			return "NULL";
		}
	}
}
void CPopCardInfoDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}

