// PopAutoLoginDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "SVMassangerDlg.h"
#include "PopAutoLoginDlg.h"
#include ".\popautologindlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopAutoLoginDlg dialog


CPopAutoLoginDlg::CPopAutoLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopAutoLoginDlg::IDD, pParent),
	flag(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopAutoLoginDlg)
	//}}AFX_DATA_INIT
}


void CPopAutoLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopAutoLoginDlg)
	DDX_Control(pDX, IDC_STATIC_AUTORUNOFF, m_staticBackFalse);
	DDX_Control(pDX, IDC_STATIC_AUTORUNON, m_staticBack);
	DDX_Control(pDX, IDOK, m_ButtonClose);
	DDX_Control(pDX, IDC_EDIT_PASSRETRY, m_editRetryPass);
	DDX_Control(pDX, IDC_EDIT_PASS, m_editPass);
	DDX_Control(pDX, IDC_EDIT_ID, m_editID);
	DDX_Control(pDX, IDC_BUTTON_SAVE, m_ButtonSave);
	DDX_Control(pDX, IDC_BUTTON_CANCEL, m_ButtonCancel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPopAutoLoginDlg, CDialog)
	//{{AFX_MSG_MAP(CPopAutoLoginDlg)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, OnButtonCancel)
//	ON_WM_ACTIVATEAPP()
	//}}AFX_MSG_MAP
	ON_WM_ACTIVATEAPP()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopAutoLoginDlg message handlers

BOOL CPopAutoLoginDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	if(flag==0)
	{
		m_ButtonSave.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_SAVE);
		m_ButtonClose.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
		m_ButtonCancel.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_DISSELECT);
	}
	flag=1;
	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_editID.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_editPass.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_3);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_editRetryPass.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_4);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonSave.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_5);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonCancel.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_AUTOLOGINDLG_6);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonClose.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();

	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_AUTOLOGIN),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	m_staticBack.SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);

	hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_AUTOLOGINFALSE),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	m_staticBackFalse.SetBitmap(hBmp);
//	CloseHandle(hBmp);

	int cx=bmp.bmWidth;
	int hcx=cx/2;
	int cy=bmp.bmHeight;
	int hcy=cy/2;
	int hpcx=SVdlg->SVrc.x+((SVdlg->SVrc.width)/2);
	int hpcy=SVdlg->SVrc.y+((SVdlg->SVrc.heigth)/2);
	SetWindowPos(NULL,hpcx-hcx,hpcy-hcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);

	if(CSVMassangerDlg::GL->bAutologinCheck == TRUE)
	{
		SetDlgItemText(IDC_EDIT_ID, "자동 로그인 실행중.");
		SetDlgItemText(IDC_EDIT_PASS, "");
		SetDlgItemText(IDC_EDIT_PASSRETRY, "");
		
		m_editID.SetReadOnly(TRUE);
		m_editPass.SetReadOnly(TRUE);
		m_editRetryPass.SetReadOnly(TRUE);

		m_staticBack.ShowWindow(SW_HIDE);
		m_staticBackFalse.ShowWindow(SW_SHOW);
		m_ButtonCancel.ShowWindow(SW_SHOW);
		m_ButtonSave.ShowWindow(SW_HIDE);
		Invalidate();
	}
	else
	{
		m_staticBack.ShowWindow(SW_SHOW);
		m_staticBackFalse.ShowWindow(SW_HIDE);
		m_ButtonCancel.ShowWindow(SW_HIDE);
		m_ButtonSave.ShowWindow(SW_SHOW);
		Invalidate();
	}

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPopAutoLoginDlg::OnButtonSave() 
{
	// TODO: Add your control notification handler code here
	CString RetryPassword;

	GetDlgItemText(IDC_EDIT_ID,CSVMassangerDlg::GL->ID);
	GetDlgItemText(IDC_EDIT_PASS,CSVMassangerDlg::GL->Password);
	GetDlgItemText(IDC_EDIT_PASSRETRY,RetryPassword);

	if(CSVMassangerDlg::GL->ID == "" || CSVMassangerDlg::GL->Password == "")
	{
		if(CSVMassangerDlg::GL->bAutologinCheck == TRUE)
		{
			MessageBox("자동 로그인이 실행중입니다.", "MainPlug", MB_ICONQUESTION);
		}
		else
		{
			MessageBox("아이디와 비밀번호를 입력해 주세요", "MainPlug", MB_ICONQUESTION);
		}
	}
    else
	{
		CSVMassangerDlg::GL->bAutologinCheck = TRUE;

		if(CSVMassangerDlg::GL->Password == RetryPassword)
		{
			CString edittext, id = "", pass = "", sendstring = "", ch = "";

			if(!CSVMassangerDlg::Card->bOpen(1))
				return;
			CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
			if(CSVMassangerDlg::Card->Command("0020008108" + CSVMassangerDlg::GL->externpin) = "9000")
			{
				char *a = CSVMassangerDlg::GL->ID.GetBuffer(0);
				char *b = CSVMassangerDlg::GL->Password.GetBuffer(0);

				for(int i = 0; i < CSVMassangerDlg::GL->ID.GetLength(); i++ )
				{
					ch.Format("%X", a[i]);
					id += ch;
				}

				ch = "";

				for(i = 0; i < CSVMassangerDlg::GL->Password.GetLength(); i++ )
				{
					ch.Format("%X", b[i]);
					pass += ch;
				}

				sendstring = "00DC0114347032" + id + "99" + pass + "99";

				int j = 114 - sendstring.GetLength();
				j /= 2;

				for(i = 0; i < j ; i++)
					sendstring += "30";

				if (CSVMassangerDlg::Card->Command(sendstring) == "9000")
				{
					MessageBox("저장 되었습니다", "MainPlug", MB_ICONASTERISK);

					SetDlgItemText(IDC_EDIT_ID, "자동 로그인 실행중.");
					SetDlgItemText(IDC_EDIT_PASS, "");
					SetDlgItemText(IDC_EDIT_PASSRETRY, "");

					m_editID.SetReadOnly(TRUE);
					m_editPass.SetReadOnly(TRUE);
					m_editRetryPass.SetReadOnly(TRUE);

					m_staticBack.ShowWindow(SW_HIDE);
					m_staticBackFalse.ShowWindow(SW_SHOW);
					m_ButtonCancel.ShowWindow(SW_SHOW);
					m_ButtonSave.ShowWindow(SW_HIDE);
					Invalidate();
				}
			}
			else
				MessageBox("인증이 안되었습니다","MainPlug", MB_ICONEXCLAMATION);
		}
		else
			MessageBox("비밀번호를 다시한번 확인해주세요.","MainPlug", MB_ICONEXCLAMATION);
	}
}


void CPopAutoLoginDlg::OnButtonCancel() 
{
	// TODO: Add your control notification handler code here
	CString sendstring = "";

	if(MessageBox("취소 하시겠습니까?", "MainPlug", MB_OKCANCEL) == IDOK)
	{
		if(!CSVMassangerDlg::Card->bOpen(1))
			return;
		CSVMassangerDlg::Card->Command("00A4040007D4106511935450");

		/////////////////// Pin 체크 ///////////////////
		if(CSVMassangerDlg::Card->Command("0020008108" + CSVMassangerDlg::GL->externpin) = "9000")
		{
			sendstring = "00DC01143470320000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
		}

		if (CSVMassangerDlg::Card->Command(sendstring) == "9000")
		{
			if(CSVMassangerDlg::GL->ID != "" || CSVMassangerDlg::GL->Password != "")
			{
				CSVMassangerDlg::GL->ID = "";
				CSVMassangerDlg::GL->Password = "";
				MessageBox("자동 로그인이 해제되었습니다.", "MainPlug", MB_ICONINFORMATION);
				SetDlgItemText(IDC_EDIT_ID, "");
				CSVMassangerDlg::GL->bAutologinCheck = FALSE;

				m_editID.SetReadOnly(FALSE);
				m_editPass.SetReadOnly(FALSE);
				m_editRetryPass.SetReadOnly(FALSE);

				m_staticBack.ShowWindow(SW_SHOW);
				m_staticBackFalse.ShowWindow(SW_HIDE);
				m_ButtonSave.ShowWindow(SW_SHOW);
				m_ButtonCancel.ShowWindow(SW_HIDE);
				Invalidate();
			}
		}		
	}
}

void CPopAutoLoginDlg::OnOK() 
{
	CDialog::OnOK();
}

void CPopAutoLoginDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		SendMessage(WM_CLOSE);
	}
}

void CPopAutoLoginDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CDialog::OnLButtonDown(nFlags, point);
}
