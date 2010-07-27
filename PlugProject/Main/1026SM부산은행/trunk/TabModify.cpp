// TabModify.cpp : implementation file
//

#include "stdafx.h"
#include "seedx.h"
#include "SVMassanger.h"
#include "staticmyfile.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "TabModify.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTabModify dialog


CTabModify::CTabModify(CWnd* pParent /*=NULL*/)
	: CDialog(CTabModify::IDD, pParent)
{
	GL=((CSVMassangerDlg*)pParent)->GL;
	//{{AFX_DATA_INIT(CTabModify)
	m_editNewPass = _T("");
	m_editPass = _T("");
	m_editRePass = _T("");
	//}}AFX_DATA_INIT
}


void CTabModify::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTabModify)
	DDX_Text(pDX, IDC_EDIT_NEWPASS, m_editNewPass);
	DDV_MaxChars(pDX, m_editNewPass, 8);
	DDX_Text(pDX, IDC_EDIT_PASSWORD, m_editPass);
	DDV_MaxChars(pDX, m_editPass, 8);
	DDX_Text(pDX, IDC_EDIT_RETRYPASS, m_editRePass);
	DDV_MaxChars(pDX, m_editRePass, 8);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTabModify, CDialog)
	//{{AFX_MSG_MAP(CTabModify)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTabModify message handlers


void CTabModify::OnCancel() 
{
	// TODO: Add extra cleanup here
	return;	
//	CDialog::OnCancel();
}
bool CTabModify::specialletters(CString tex)
{
	CString temp;
	char *c = tex.GetBuffer(0);
	for(int i = 0; i < tex.GetLength(); i++ )
	{
		temp.Format("%d", c[i]);
		char ch = atoi(temp);

		if(ch > 57 || ch < 48)
		{
			if(ch < 65 || ch > 90)
			{
				if(ch < 97 || ch > 122)
				{
					MessageBox("특수문자는 사용하실수 없습니다.", "MainPlug", MB_OK);
					//SetDlgItemText(IDC_EDIT_NEWPASS, "");
					return FALSE;
				}
			}
		}
	}
	return true;
}
bool CTabModify::checkSCardPWD(CString oldpass, CString newpass, CString repass)
{
	if(oldpass.GetLength()!=8||newpass.GetLength()!=8)
	{
		MessageBox("패스워드는 8자입니다", "MainPlug", MB_OK); return false;
	}
	if(newpass!=repass)
	{
		MessageBox("새로운비밀번호를 확인하십시요", "MainPlug", MB_OK); return false;
	}
	char a = *((char*)newpass.GetBuffer(0));
	if(a=='0')
	{
		MessageBox("첫글짜는 0으로 시작할수없습니다", "MainPlug", MB_OK); return false;
	}
	if(!specialletters(newpass))
	{
		MessageBox("특수문자는 사용하지 못합니다", "MainPlug", MB_OK);SetDlgItemText(IDC_EDIT_NEWPASS, ""); return false; 
	}
	return true;
}
BOOL CTabModify::ChangeAppletPWD(CString oldpass, CString newpass)
{
	CString certipin = CStaticMyFile::Changcharbyhex(oldpass);
	CString sendstring = CStaticMyFile::Changcharbyhex(newpass);

	if(!GL->Card->bOpen(1))
		return FALSE;
	GL->Card->Command("00A4040007D4106511935450");
	GL->Card->Command("0020008108" + certipin);
	if(GL->Card->Command("90EA008108" + sendstring) == "9000")
	{
		Sleep(200);
		GL->Card->Command("00A4040007D4106509900030");
		if( GL->Card->Command("0020000108" + certipin) == "9000")
		{							
			if(GL->Card->Command("9024010108" + sendstring) == "9000")
			{
				GL->Card->Command("00A4040007D4106509900040");
				GL->Card->Command("0020000108" + certipin);
				GL->Card->Command("9024010108" + sendstring);
//				GL->Card->PCSCClose();
				MessageBox("등록되었습니다", "MainPlug", MB_OK);
				return TRUE;
			}
			else
				MessageBox("공인인증서 비밀번호가 바뀌지 않았습니다.", "MainPlug", MB_OK);
		}
		else
			MessageBox("공인인증서에 접근할 수 없습니다.", "MainPlug", MB_OK);
	}
	else
		MessageBox("비밀번호가 바뀌지 않았습니다.\n다시시도해주세요.", "MainPlug", MB_OK);
//	GL->Card->PCSCClose();
	return FALSE;
}
BOOL CTabModify::ChangePin() 
{
	// TODO: Add extra validation here
	CString pass, newpass, repass, sendstring, certipin, temp;

	GetDlgItemText(IDC_EDIT_PASSWORD, pass);
	GetDlgItemText(IDC_EDIT_NEWPASS, newpass);
	GetDlgItemText(IDC_EDIT_RETRYPASS, repass);

	if(checkSCardPWD(pass, newpass, repass))
	{
		if(MessageBox("비밀번호를 변경하시겠습니까?", "MainPlug", MB_OKCANCEL) == IDOK)
		{
			if(ChangeMemoryPWD(pass, newpass))
			{
				if(ChangeAppletPWD(pass, newpass))
					return TRUE;
			}
			else
				MessageBox("비밀번호가 틀렸습니다", "MainPlug", MB_OK);
		}		
	}
	return FALSE;
}
void CTabModify::OnOK() 
{
	// TODO: Add extra validation here
}
BOOL CTabModify::ChangeMemoryPWD(CString oldPWD, CString newPWD)
{
	return Myglobal->ChangePW(oldPWD,newPWD);
}