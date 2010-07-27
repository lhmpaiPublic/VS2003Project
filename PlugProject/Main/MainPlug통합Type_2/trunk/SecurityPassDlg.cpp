// SecurityPassDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "resource.h"		// main symbols
#include "HoverButton.h"
#include "PCSCControl.h"
#include "UDLLControl.h"
#include "staticmyfile.h"
#include "SVMassanger.h"
#include "SecurityPassDlg.h"
#include "SVMassangerDlg.h"
#include ".\securitypassdlg.h"

// CSecurityPassDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSecurityPassDlg, CDialog)
CSecurityPassDlg::CSecurityPassDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSecurityPassDlg::IDD, pParent),
	flag(TRUE)
	, m_strPass(_T(""))
{
}

CSecurityPassDlg::~CSecurityPassDlg()
{
}

void CSecurityPassDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_buttonOK);
	DDX_Text(pDX, IDC_EDIT_PASS, m_strPass);
	DDV_MaxChars(pDX, m_strPass, 8);
}


BEGIN_MESSAGE_MAP(CSecurityPassDlg, CDialog)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSecurityPassDlg 메시지 처리기입니다.

BOOL CSecurityPassDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_SECU_PIN),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_PASSPIN))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP),&bmp);

	if(flag == TRUE)
	{
		m_buttonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
		flag = FALSE;
	}
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int hcx=cx/2;
	int cy=rc.bottom-rc.top;
	int hcy=cy/2;
	int hpcx=CSVMassangerDlg::GL->nDesktopWidth/2-hcx;
	int hpcy=CSVMassangerDlg::GL->nDesktopHeight/2-hcy;
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,0, LWA_COLORKEY);
	SetWindowPos(&CWnd::wndTop,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION );

	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_SECURITYPASSDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_buttonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	SetDlgItemText(IDC_EDIT_PASS, "");
	/*CWnd* pFocusWnd = CWnd::GetFocus();
	CStaticMyFile::logfile("포커스핸들:%p,부모:%p",pFocusWnd->GetSafeHwnd(), GetParent()->GetSafeHwnd());
	CStaticMyFile::logfile("지금핸들:%p,Edit핸들:%p",GetSafeHwnd(), GetDlgItem(IDC_EDIT_PASS));
	SetFocus();
	pFocusWnd = CWnd::GetFocus();
	CStaticMyFile::logfile("포커스핸들:%p,부모:%p",pFocusWnd->GetSafeHwnd(), GetParent());
	GetDlgItem(IDC_EDIT_PASS)->SetFocus();*/
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSecurityPassDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
		if(PinCheck() == TRUE)
		{
			CDialog::OnOK();
		}
		else
		{
			MessageBox("비밀번호가 잘못 입력되었습니다", "Security", MB_ICONQUESTION);
			CStaticMyFile::logfile("비밀번호가 잘못 입력되었습니다");
			OnCancel();
		}
}
BOOL CSecurityPassDlg::PinCheck()
{
	CString edittext = "", sendstring = "";
	GetDlgItemText(IDC_EDIT_PASS, edittext);
	sendstring=CStaticMyFile::Changcharbyhex(edittext);
	if(sendstring == CSVMassangerDlg::GL->externpin)
	{
		Memorylogin(edittext);
		return TRUE;
	}
	return FALSE;
}
void CSecurityPassDlg::Memorylogin(CString pass)
{
	if(CSVMassangerDlg::bSmartM)
	{
		CSVMassangerDlg::UDll->init();
		CSVMassangerDlg::UDll->MemoryLogIn(pass);
	}
}
HBRUSH CSecurityPassDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	if(nCtlColor==CTLCOLOR_BTN)
	{
		pDC->SetBkMode(TRANSPARENT); 
		return (HBRUSH)GetStockObject(NULL_BRUSH); 
	}
	return hbr;
}
