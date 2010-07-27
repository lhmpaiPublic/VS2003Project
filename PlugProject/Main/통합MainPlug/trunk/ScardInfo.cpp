// ScardInfo.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "ScardInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CScardInfo dialog


CScardInfo::CScardInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CScardInfo::IDD, pParent),
	flag(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CScardInfo)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CScardInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CScardInfo)
	DDX_Control(pDX, IDC_EDIT_REMAINDER, m_EditRemainder);
	DDX_Control(pDX, IDC_EDIT_DESTROYCARD, m_EditDestroy);
	DDX_Control(pDX, IDC_EDIT_CREATECARD, m_EditCreateCard);
	DDX_Control(pDX, IDC_EDIT_CARDDIVISION, m_EditCarddivision);
	DDX_Control(pDX, IDC_EDIT_BUSINESSCODE, m_EditBusicode);
	DDX_Control(pDX, IDOK, m_ButtonOK);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CScardInfo, CDialog)
	//{{AFX_MSG_MAP(CScardInfo)
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CScardInfo message handlers
BOOL CScardInfo::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_TCARDINFO),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_SCINFO))->SetBitmap(hBmp);
	GetObject(hBmp,sizeof(BITMAP),&bmp);
//	CloseHandle(hBmp);

	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditRemainder.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditBusicode.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_3);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditCarddivision.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_4);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditCreateCard.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_5);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_EditDestroy.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_SCARDINFO_6);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();

	if(flag == FALSE)
		m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);

	
	Command();
	flag = TRUE;

	int cx=bmp.bmWidth;
	int hcx=cx/2;
	int cy=bmp.bmHeight;
	int hcy=cy/2;
	int hpcx=SVdlg->SVrc.x+((SVdlg->SVrc.width)/2);
	int hpcy=SVdlg->SVrc.y+((SVdlg->SVrc.heigth)/2);
	SetWindowPos(NULL,hpcx-hcx,hpcy-hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

static bool showflag = FALSE;
static CString Recv;

void CScardInfo::Command()
{
	if(!CSVMassangerDlg::Card->bOpen(1))
		return;
	///////////AID///////////////////////////////////////////////////////////////////
	BYTE select[] = {0x00,0xA4,0x04,0x00,0x07,0xD4,0x10,0x00,0x00,0x03,0x00,0x01};
	CSVMassangerDlg::Card->Command(select,12);

	if(showflag == FALSE)
	{
		CString str, RecvCheck;
		BYTE send[] = {0x00,0xC0,0x00,0x00,0x33};
		m_recv = CSVMassangerDlg::Card->Command(send,5);
		Recv = "";

		for(int i = 0 ; i < (int)CSVMassangerDlg::Card->RecvLen ; i++ )
		{
			str.Format("%02X", m_recv[i]);
			Recv += str;
			if(i < 2)
				RecvCheck += str;
		}

		if(RecvCheck == "6F31")
		{
			CString str1, str2, str3, str4;

			str1 = Recv.Mid(16,4);
			str2 = Recv.Mid(20,4);
			str3 = Recv.Mid(24,4);
			str4 = Recv.Mid(28,4);
			SetDlgItemText(IDC_EDIT_BUSINESSCODE, str1 + "-" + str2 + "-" + str3 + "-" + str4);

			str1 = Recv.Mid(42,4);
			str2 = Recv.Mid(46,2);
			str3 = Recv.Mid(48,2);
			SetDlgItemText(IDC_EDIT_CREATECARD, str1 + " / " + str2 + " / " + str3);

			str1 = Recv.Mid(50,4);
			str2 = Recv.Mid(54,2);
			str3 = Recv.Mid(56,2);
			SetDlgItemText(IDC_EDIT_DESTROYCARD, str1 + " / " + str2 + " / " + str3);

			str4 = Recv.Mid(58,2);
			str4 = CardDivision(str4);
			SetDlgItemText(IDC_EDIT_CARDDIVISION,str4);
			showflag = TRUE;
		}
	}
	else if(showflag == TRUE)
	{
		CString str1, str2, str3, str4;

		str1 = Recv.Mid(16,4);
		str2 = Recv.Mid(20,4);
		str3 = Recv.Mid(24,4);
		str4 = Recv.Mid(28,4);
		SetDlgItemText(IDC_EDIT_BUSINESSCODE, str1 + "-" + str2 + "-" + str3 + "-" + str4);

		str1 = Recv.Mid(42,4);
		str2 = Recv.Mid(46,2);
		str3 = Recv.Mid(48,2);
		SetDlgItemText(IDC_EDIT_CREATECARD, str1 + " / " + str2 + " / " + str3);

		str1 = Recv.Mid(50,4);
		str2 = Recv.Mid(54,2);
		str3 = Recv.Mid(56,2);
		SetDlgItemText(IDC_EDIT_DESTROYCARD, str1 + " / " + str2 + " / " + str3);

		str4 = Recv.Mid(58,2);
		str4 = CardDivision(str4);
		SetDlgItemText(IDC_EDIT_CARDDIVISION,str4);
	}

	BYTE money[] = {0x00,0xB2,0x01,0x24,0x1A};
	m_recv = CSVMassangerDlg::Card->Command(money,5);

	if(m_recv != NULL)
	{
		SetDlgItemText(IDC_EDIT_REMAINDER, ChangeByteToString(0, 4));
	}

}

/////////////////////////////////////////////////////////////////////////////
//////////////////////////////16진수 10진수 변환/////////////////////////////

CString CScardInfo::ChangeByteToString(int start, int circle)
{
	CString result;
	int i;
	unsigned long balmax = 0;

	balmax = (unsigned long)m_recv[start++];
	balmax <<= 8;
	for(i = start; i <= start + circle -1 ; i++)
	{
		balmax += (unsigned long)m_recv[i];
		balmax <<= 8;
	}
	balmax += (unsigned long)m_recv[i];

	result.Format(" %d 원",balmax);

	return result;
}

////////////////////////////////////////////////////////////////////
//////////////////////////////카드 구분/////////////////////////////

CString CScardInfo::CardDivision(CString code)
{
	CString result;

	if(code == "01")
		return "일반";
	else if(code == "02")
		return "초등학생";
	else if(code == "03")
		return "중고등학생";
	else if(code == "04")
		return "청소년";
	else if(code == "05")
		return "대학생";
	else if(code == "06")
		return "경로";
	else if(code == "07")
		return "장애우";
	else if(code == "08")
		return "국가유공자";
	else if(code == "09")
		return "생활보호자";
	else if(code == "0A")
		return "복지카드";
	else if(code == "0B")
		return "직원";
	else if(code == "00")
		return "테스트";
	else
		return "정의되지 않은 카드";
}

HBRUSH CScardInfo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	// TODO: Change any attributes of the DC here
	if(pWnd->GetDlgCtrlID() == IDC_EDIT_REMAINDER)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_BUSINESSCODE)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() ==	IDC_EDIT_CARDDIVISION)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_CREATECARD)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}
	else if(pWnd->GetDlgCtrlID() == IDC_EDIT_DESTROYCARD)
	{
		hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        pDC->SetTextColor(EDIT_TEXT_COLOR);  // 텍스트 색
	}

	// TODO: Return a different brush if the default is not desired
	return hbr;
}

BOOL CScardInfo::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	switch(pMsg->message)
	{
	case WM_KEYDOWN :
		{
			if (pMsg->wParam == VK_ESCAPE)
			{
				OnOK();
			}
			return TRUE;
		}
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CScardInfo::OnOK() 
{
	// TODO: Add extra validation here
	Invalidate();	
	CDialog::OnOK();
}
void CScardInfo::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}
