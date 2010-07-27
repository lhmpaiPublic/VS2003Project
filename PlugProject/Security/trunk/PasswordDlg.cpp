// PasswordDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Security.h"
#include "staticmyfile.h"
#include "SecurityDlg.h"
#include "PasswordDlg.h"
#include ".\passworddlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg dialog


CPasswordDlg::CPasswordDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPasswordDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPasswordDlg)
	m_editPass = _T("");
	//}}AFX_DATA_INIT
}

void CPasswordDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPasswordDlg)
	DDX_Control(pDX, IDOK, m_buttonOK);
	DDX_Text(pDX, IDC_EDIT_PASS, m_editPass);
	DDV_MaxChars(pDX, m_editPass, 8);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CPasswordDlg, CDialog)
	//{{AFX_MSG_MAP(CPasswordDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPasswordDlg message handlers
bool flag = TRUE;

BOOL CPasswordDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSecurityDlg::hUse, MAKEINTRESOURCE(IDB_SECU_PIN),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_PASSPIN))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP),&bmp);
//	m_SCardControl=&Scudlg->m_SCardControl;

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
	::SetWindowPos(m_hWnd, HWND_TOPMOST,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION );
	m_buttonOK.SetWindowPos(NULL, 83, 105, 89, 25, SWP_NOZORDER|SWP_NOREPOSITION);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPasswordDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString  change;
	CSecurityDlg::Card->Command("00A4040007D4106511935450");
	change = CSecurityDlg::Card->Command("00CA001108");
	Sleep(1000);
	if(RegFunc() == change)
	{
		m_PassCheck = PinCheck();
		if(m_PassCheck == TRUE)
		{
			char ph[256];
			GetCurrentDirectory(256,ph);
			strcat(ph,"\\");
			strcat(ph,CSecurityDlg::cooper+"PokoUSB.e");
			CStaticMyFile::logfile("보안해제:호출=>%s",ph);
			if(CStaticMyFile::FindFileAndFolder(ph))
			{
				PROCESS_INFORMATION ProcessInfo; 
				STARTUPINFO   sInfo; 
				ZeroMemory(&sInfo, sizeof(STARTUPINFO));
				sInfo.cb                  = sizeof(STARTUPINFO); 
				sInfo.lpReserved      = NULL; 
				sInfo.lpReserved2    = NULL; 
				sInfo.cbReserved2   = 0; 
				sInfo.lpDesktop       = NULL; 
				sInfo.lpTitle             = NULL; 
				sInfo.dwFlags          = STARTF_USESHOWWINDOW|STARTF_USESTDHANDLES; 
				sInfo.dwX                = 0; 
				sInfo.dwY                = 0; 
				sInfo.dwFillAttribute  = 0; 
				sInfo.wShowWindow = SW_SHOWNORMAL;
				BOOL b=::CreateProcess(ph, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
				if(!b)
				{
					AfxMessageBox("Can't execute Security.exe program."); 
				}
				else 
				{
					WaitForInputIdle(ProcessInfo.hProcess, 1000);
					CWnd* pWnd=CStaticMyFile::WindowFromProcessID(ProcessInfo.dwProcessId,"MainClass");
					if(ProcessInfo.hProcess)
						CloseHandle( ProcessInfo.hProcess );
					if(ProcessInfo.hThread)
						CloseHandle( ProcessInfo.hThread );
					if(pWnd)
					{
						CStaticMyFile::logfile("MainPlug호출 성공");
						GetParent()->SendMessage(WM_CLOSE);

					}
				}			
			}
			CDialog::OnOK();
		}
		else
		{
			MessageBox("비밀번호가 잘못 입력되었습니다", "Security", MB_ICONQUESTION);
			CStaticMyFile::logfile("비밀번호가 잘못 입력되었습니다");
			SetDlgItemText(IDC_EDIT_PASS, "");
		}

	}
	else
	{
		MessageBox("보안을 설정한 카드가 아닙니다","Security", MB_OK);
		CStaticMyFile::logfile("보안을 설정한 카드가 아닙니다");
	}
}
BOOL CPasswordDlg::PinCheck()
{
	CString edittext = "", sendstring = "";
	CString pin  = "";
	CString change  = "";
	GetDlgItemText(IDC_EDIT_PASS, edittext);
	if(edittext == "")
	{
		return FALSE;
	}
	else
	{
		char *a = edittext.GetBuffer(0);
		for(int i = 0; i < edittext.GetLength(); i++ )
		{
			change.Format("%X", a[i]);
			sendstring += change;
		}		
		if(CSecurityDlg::Card->bOpen(1) == TRUE)
		{
			CSecurityDlg::Card->Command("00A4040007D4106511935450");

			pin = "0020008108" + sendstring;
			CString rt = "";
			rt = CSecurityDlg::Card->Command(pin);			
			if(rt == "9000")
				return TRUE;
			else
				return FALSE;
		}
		else
		{
			MessageBox("Poko USB가 발견되지 않았습니다.", "Security", MB_ICONQUESTION);
			return FALSE;
		}
	}
}
CString CPasswordDlg::RegFunc()
{
	CString serial;
	serial=CStaticMyFile::GetHkeyReadStringData(HKEY_CURRENT_USER,"Software\\AnyQuitous\\"+CSecurityDlg::cooper+"PokoUSB\\Setting","CardSerial");
	return serial;
}

BOOL CPasswordDlg::Create(UINT nIDTemplate, CWnd* pParentWnd)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	Scudlg=(CSecurityDlg*)pParentWnd;
	return CDialog::Create(nIDTemplate, pParentWnd);
}
