// PopAutoLoginDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "PopAutoLoginDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "SVMassangerDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopAutoLoginDlg dialog


CPopAutoLoginDlg::CPopAutoLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopAutoLoginDlg::IDD, pParent),
	GL(NULL)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopAutoLoginDlg)
	//}}AFX_DATA_INIT
}


void CPopAutoLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopAutoLoginDlg)
	DDX_Control(pDX, IDC_STATIC_BACKFALSE, m_staticBackFalse);
	DDX_Control(pDX, IDC_STATIC_BACK, m_staticBack);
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
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopAutoLoginDlg message handlers

BOOL CPopAutoLoginDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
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
	if(!GL)
		GL=SVdlg->GL;
	m_ButtonSave.LoadBitmap(IDB_BUTTON_SAVE);
	m_ButtonClose.LoadBitmap(IDB_BUTTON_OK);
	m_ButtonCancel.LoadBitmap(IDB_BUTTON_DISSELECT);

	m_editID.SetWindowPos(NULL, 110, 263, 155, 18, SWP_NOZORDER);
	m_editPass.SetWindowPos(NULL, 110, 295, 155, 18, SWP_NOZORDER);
	m_editRetryPass.SetWindowPos(NULL, 110, 329, 155, 18, SWP_NOZORDER);
	
	m_ButtonSave.SetWindowPos(NULL, 129, 396, 88, 25, SWP_NOZORDER);
	m_ButtonCancel.SetWindowPos(NULL, 129, 396, 88, 25, SWP_NOZORDER);
	m_ButtonClose.SetWindowPos(NULL, 229, 396, 88, 25, SWP_NOZORDER);
	
	if(GL->bAutologinCheck == TRUE)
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

	GetDlgItemText(IDC_EDIT_ID,GL->ID);
	GetDlgItemText(IDC_EDIT_PASS,GL->Password);
	GetDlgItemText(IDC_EDIT_PASSRETRY,RetryPassword);

	if(GL->ID == "" || GL->Password == "")
	{
		if(GL->bAutologinCheck == TRUE)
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
		GL->bAutologinCheck = TRUE;

		if(GL->Password == RetryPassword)
		{
			CString edittext, id = "", pass = "", sendstring = "", ch = "";

			if(!GL->Card->bOpen(1))
				return;
			GL->Card->Command("00A4040007D4106511935450");
			if(GL->Card->Command("0020008108" + GL->externpin) = "9000")
			{
				char *a = GL->ID.GetBuffer(0);
				char *b = GL->Password.GetBuffer(0);

				for(int i = 0; i < GL->ID.GetLength(); i++ )
				{
					ch.Format("%X", a[i]);
					id += ch;
				}

				ch = "";

				for(i = 0; i < GL->Password.GetLength(); i++ )
				{
					ch.Format("%X", b[i]);
					pass += ch;
				}

				sendstring = "00DC0114347032" + id + "99" + pass + "99";

				int j = 114 - sendstring.GetLength();
				j /= 2;

				for(i = 0; i < j ; i++)
					sendstring += "30";

				if (GL->Card->Command(sendstring) == "9000")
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
//				GL->Card->PCSCClose();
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
		if(!GL->Card->bOpen(1))
			return;
		GL->Card->Command("00A4040007D4106511935450");

		/////////////////// Pin 체크 ///////////////////
		if(GL->Card->Command("0020008108" + GL->externpin) = "9000")
		{
			sendstring = "00DC01143470320000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
		}

		if (GL->Card->Command(sendstring) == "9000")
		{
			if(GL->ID != "" || GL->Password != "")
			{
				GL->ID = "";
				GL->Password = "";
				MessageBox("자동 로그인이 해제되었습니다.", "MainPlug", MB_ICONINFORMATION);
				SetDlgItemText(IDC_EDIT_ID, "");
				GL->bAutologinCheck = FALSE;

				m_editID.SetReadOnly(FALSE);
				m_editPass.SetReadOnly(FALSE);
				m_editRetryPass.SetReadOnly(FALSE);

				m_staticBack.ShowWindow(SW_SHOW);
				m_staticBackFalse.ShowWindow(SW_HIDE);
				m_ButtonSave.ShowWindow(SW_SHOW);
				m_ButtonCancel.ShowWindow(SW_HIDE);
				Invalidate();
			}
//			GL->Card->PCSCClose();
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
		OnOK();
	}
}
