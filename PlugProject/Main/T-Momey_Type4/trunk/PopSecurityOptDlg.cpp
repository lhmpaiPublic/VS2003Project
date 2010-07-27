// PopSecurityOptDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "PopCardInfoDlg.h"
#include "SVMassangerDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "staticmyfile.h"
#include "PopSecurityOptDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityOptDlg dialog


CPopSecurityOptDlg::CPopSecurityOptDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopSecurityOptDlg::IDD, pParent),
	flag(0),
	bvisible(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
	//{{AFX_DATA_INIT(CPopSecurityOptDlg)
	m_RadioLock = -1;
	//}}AFX_DATA_INIT
}


void CPopSecurityOptDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPopSecurityOptDlg)
	DDX_Control(pDX, IDC_BUTTON_FIND, m_ButtonFind);
	DDX_Control(pDX, IDOK, m_ButtonOK);
	DDX_Radio(pDX, IDC_RADIO_OK, m_RadioLock);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_RADIO_OK, m_cSet);
	DDX_Control(pDX, IDC_EDIT_PATH, m_cFindEdit);
}


BEGIN_MESSAGE_MAP(CPopSecurityOptDlg, CDialog)
	//{{AFX_MSG_MAP(CPopSecurityOptDlg)
	ON_BN_CLICKED(IDC_RADIO_OK, OnRadioOk)
	ON_BN_CLICKED(IDC_RADIO_CANCEL, OnRadioCancel)
	ON_BN_CLICKED(IDC_BUTTON_FIND, OnButtonFind)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPopSecurityOptDlg message handlers

BOOL CPopSecurityOptDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	BITMAP bmp;
	HBITMAP hBmp = (HBITMAP)::LoadImage(CSVMassangerDlg::hUse, MAKEINTRESOURCE(IDB_POP_SECUOPTION),IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS);
	((CStatic*)GetDlgItem(IDC_STATIC_SECURITY))->SetBitmap(hBmp);
	GetObject(hBmp, sizeof(BITMAP), &bmp);
//	CloseHandle(hBmp);
	
	if(flag == FALSE)
		m_ButtonOK.LoadBitmap(CSVMassangerDlg::hUse, IDB_BUTTON_OK);
	flag = TRUE;

	if(AfxGetApp()->GetProfileString("Setting", "Security") == "FALSE")
	{
		m_RadioLock = 1;
		m_ButtonFind.EnableWindow(FALSE);
	}
	else
	{
		m_RadioLock = 0;
		m_ButtonFind.EnableWindow(TRUE);
	}

	if(AfxGetApp()->GetProfileString("Setting", "PicturePath") != "")
	{
		m_FilePathName = AfxGetApp()->GetProfileString("Setting", "PicturePath");
		SetDlgItemText(IDC_EDIT_PATH, m_FilePathName);
	}
	else
		SetDlgItemText(IDC_EDIT_PATH, "지정되어 있지 않습니다.");
	CString str;
	vector<int> data;
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPSECURITYOPTDLG_1);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		((CButton*)GetDlgItem(IDC_RADIO_CANCEL))->SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPSECURITYOPTDLG_2);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		((CButton*)GetDlgItem(IDC_RADIO_OK))->SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPSECURITYOPTDLG_3);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonFind.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPSECURITYOPTDLG_4);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_cFindEdit.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
	str.LoadString(CSVMassangerDlg::hUse,POINT_POPSECURITYOPTDLG_5);
	CStaticMyFile::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data[0])
		m_ButtonOK.SetWindowPos(NULL, data[1], data[2], data[3], data[4], SWP_NOZORDER);
	if(data.size())
		data.clear();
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
	UpdateData(FALSE);
	if(!SVdlg->SmartCardThread())
	{
		EndDialog(IDCANCEL);
		return FALSE;
	}
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,198, LWA_COLORKEY|LWA_ALPHA);
	AnimateWindow(300,AW_SLIDE|AW_ACTIVATE|AW_VER_POSITIVE);
	CStaticMyFile::SetMyLayeredWindowAttrbutes(GetSafeHwnd(), color,255, LWA_COLORKEY|LWA_ALPHA);
	bvisible=TRUE;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPopSecurityOptDlg::OnOK() 
{
	if(m_RadioLock == 0)
	{
		//if(!CSVMassangerDlg::Card->bOpen(1))
		//	return;
		//CSVMassangerDlg::Card->Command("00A4040007D4106511935450");
		AfxGetApp()->WriteProfileString("Setting", "Security", "TRUE");
		AfxGetApp()->WriteProfileString("Setting", "CardSerial", SVdlg->m_PopCardInfoDlg.Chipnum);
		MessageBox("컴퓨터 보안이 설정되었습니다", "MainPlug", MB_OK);
		SVdlg->SecuOpt="TRUE";
		CStaticMyFile::logfile("레지스트리등록시리얼넘버:%s",SVdlg->m_PopCardInfoDlg.Chipnum);
		// Security 기능 FALSE
		//MessageBox("서비스 준비중입니다.", "PokoUSB", MB_OK);
	}
	else if(m_RadioLock == 1)
	{
		AfxGetApp()->WriteProfileString("Setting", "Security", "FALSE");
		AfxGetApp()->WriteProfileString("Setting", "PicturePath", "");
		AfxGetApp()->WriteProfileString("Setting", "CardSerial", "");
		MessageBox("컴퓨터 보안이 해제되었습니다", "MainPlug", MB_OK);
		SVdlg->SecuOpt="FALSE";
	}
	AnimateWindow(300,AW_SLIDE|AW_HIDE|AW_VER_POSITIVE);
	CDialog::OnOK();
}

void CPopSecurityOptDlg::OnRadioOk() 
{
	m_RadioLock = 0;
	m_ButtonFind.EnableWindow(TRUE);
}

void CPopSecurityOptDlg::OnRadioCancel() 
{
	m_RadioLock = 1;
	m_ButtonFind.EnableWindow(FALSE);
}

HBRUSH CPopSecurityOptDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	CBrush B;
	// TODO: Change any attributes of the DC here
	//if(pWnd->GetDlgCtrlID() == IDC_RADIO_OK)
	if(nCtlColor == CTLCOLOR_STATIC)
	{
		//hbr = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);  // 배경 브러쉬
		B.CreateStockObject(NULL_BRUSH);
        pDC->SetBkColor(LISTBOX_BACK_COLOR); // 배경색
        //pDC->SetTextColor(LISTBOX_BACK_COLOR);  // 텍스트 색
		return (HBRUSH) B;
	}
 	// TODO: Return a different brush if the default is not desired

 	return hbr;
 }

static int width, height;
void CPopSecurityOptDlg::OnButtonFind() 
{
	// TODO: Add your control notification handler code here
	CString strFilter;
	strFilter = "Picture Files (bmp.gif.jpg)|*.bmp;*.gif;*.jpg|BMP (*.bmp)|*.bmp|GIF (*.gif)|*.gif|JPG (*.jpg)|*.jpg||";
	//CFileDialog OpenFileDialog(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, strFilter);
	//OpenFileDialog.m_ofn.lpstrTitle = "열기";

	m_FilePathName = CStaticMyFile::Filedialog(TRUE,strFilter);
	if(m_FilePathName != "")
	{
		if(AfxGetApp()->GetProfileString("Setting", "PicturePath") == "")
			AfxGetApp()->WriteProfileString("Setting","PicturePath", "");

		/////////////////////////////////////// PictureSize Resist //////////////////////////////////
		//m_FilePathName = OpenFileDialog.GetPathName();
		AfxGetApp()->WriteProfileString("Setting","PicturePath", m_FilePathName);
		SetDlgItemText(IDC_EDIT_PATH, m_FilePathName);
	}
}

void CPopSecurityOptDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CClientDC pdc(this);
	
	// TODO: Add your message handler code here
	

	// Do not call CDialog::OnPaint() for painting messages
}

void CPopSecurityOptDlg::OnCancel() 
{
	// TODO: Add extra cleanup here	
	CDialog::OnCancel();
}

