// LostPass.cpp : implementation file
//

#include "stdafx.h"
#include "Security.h"
#include "SecurityDlg.h"
#include "seedx.c"
#include "staticmyfile.h"
#include "LostPass.h"
#include ".\lostpass.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLostPass dialog


CLostPass::CLostPass(CWnd* pParent /*=NULL*/)
	: CDialog(CLostPass::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLostPass)
	m_editPass = _T("");
	//}}AFX_DATA_INIT
}


void CLostPass::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLostPass)
	DDX_Control(pDX, IDOK, m_buttonOK);
	DDX_Text(pDX, IDC_EDIT_PASS, m_editPass);
	DDV_MaxChars(pDX, m_editPass, 8);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLostPass, CDialog)
	//{{AFX_MSG_MAP(CLostPass)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLostPass message handlers
static bool flag = TRUE;

BOOL CLostPass::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSecurityDlg::hUse, MAKEINTRESOURCE(IDB_SECU_PIN),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_LOSTPIN))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP),&bmp);
	if(flag == TRUE)
	{
		m_buttonOK.LoadBitmap(CSecurityDlg::hUse, IDB_BUTTON_OK);
		flag = FALSE;
	}
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int hcx=cx/2;
	int cy=rc.bottom-rc.top;
	int hcy=cy/2;
	int hpcx=Scudlg->nDesktopWidth/2-hcx;
	int hpcy=Scudlg->nDesktopHeight/2-hcy;
	SetWindowPos(&CWnd::wndTopMost,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	m_buttonOK.SetWindowPos(NULL, 83, 105, 89, 25, SWP_NOZORDER|SWP_NOREPOSITION);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
CString CLostPass::CheckPassword(CString pin)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[32];
	BYTE pbData[32];
	memset(pbData,0,sizeof(BYTE)*32);
	for( int i = 0 ; i <= 31 ; i++)
		pdwRoundKey[i] = 0x30;

	for( int j = 0 ; j < pin.GetLength() / 2; j++ )
	{
		pbData[j] = (((BYTE)pin.GetAt(j*2)) & 0x0F) << 4;

		if( (BYTE)pin.GetAt(j*2) > 0x39 )
			pbData[j] += 0x90;

		pbData[j] |= ((BYTE)pin.GetAt(j*2+1)) & 0x0F;

		if( (BYTE)pin.GetAt(j*2+1) > 0x39 )
			pbData[j] += 0x09;
	}

	SeedEncRoundKey (pdwRoundKey, pbUserKey);
	SeedDecrypt (pbData,pdwRoundKey); //Decryption	
	char text[256];
	sprintf(text,"%s", pbData);
	return text;
}

void CLostPass::OnOK() 
{
	// TODO: Add extra validation here
	CString pwd = "";
	CString  edittext;
	GetDlgItemText(IDC_EDIT_PASS, edittext);
	CString sendstring=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\"+CSecurityDlg::cooper+"PokoUSB\\Setting","TempPin");
	sendstring=CheckPassword(sendstring);
	Sleep(2000);
	if(pwd == sendstring)
	{
		RegistFunc();
		m_PassCheck = TRUE;
		CDialog::OnOK();
	}
	else if(edittext == sendstring)
	{
		RegistFunc();
		m_PassCheck = TRUE;
		CDialog::OnOK();
	}
	else
		MessageBox("비밀번호를 확인하여 주십시요", "Security", MB_OK);
}

void CLostPass::RegistFunc()
{
	HKEY key=NULL;
	char szSecuopt[16], szPin[2];
	sprintf(szSecuopt, "FALSE");
	sprintf(szPin, "");
	CStaticMyFile::CreateKeyWriteString(key, "Security",(LPBYTE)szSecuopt, 0, HKEY_CURRENT_USER,"Software\\AnyQuitous\\"+CSecurityDlg::cooper+"PokoUSB\\Setting");
	CStaticMyFile::CreateKeyWriteString(key, "TempPin", (LPBYTE)szPin);
	CStaticMyFile::CreateKeyWriteString(key, "Pin", (LPBYTE)szPin, 1);

}

BOOL CLostPass::Create(UINT nIDTemplate, CWnd* pParentWnd)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
    Scudlg=(CSecurityDlg*)pParentWnd;
	return CDialog::Create(nIDTemplate, pParentWnd);
}
