// PopMemoryCtrDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SVMassanger.h"
#include "PopMemoryCtrDlg.h"
#include "PCSCControl.h"	// Added by ClassView
#include "SVMassangerDlg.h"

// CPopMemoryCtrDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPopMemoryCtrDlg, CDialog)
CPopMemoryCtrDlg::CPopMemoryCtrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPopMemoryCtrDlg::IDD, pParent)
	, m_RadioSpeed(FALSE)
{
	SVdlg=((CSVMassangerDlg*)pParent);
}

CPopMemoryCtrDlg::~CPopMemoryCtrDlg()
{
}

void CPopMemoryCtrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_LOW, m_RadioSpeed);
}


BEGIN_MESSAGE_MAP(CPopMemoryCtrDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_RADIO_LOW, OnBnClickedRadioLow)
	ON_BN_CLICKED(IDC_RADIO_HIGH, OnBnClickedRadioHigh)
	ON_WM_ACTIVATEAPP()
END_MESSAGE_MAP()


// CPopMemoryCtrDlg 메시지 처리기입니다.

BOOL CPopMemoryCtrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here
	if(!GL)
		GL=SVdlg->GL;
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
	if(GL->Card->bOpen(1))
	{
		m_RadioSpeed = 0;
	}
	else
		m_RadioSpeed = 1;
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
}

void CPopMemoryCtrDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(m_RadioSpeed == 0)
	{
		Myglobal->SPortEnable(); Boost=TRUE; 
	}
	else
	{
		Myglobal->SPortDisable(); Boost=TRUE; 
	}
	OnOK();
}

void CPopMemoryCtrDlg::OnBnClickedRadioLow()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_RadioSpeed = 0;
	UpdateData(FALSE);
}

void CPopMemoryCtrDlg::OnBnClickedRadioHigh()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_RadioSpeed = 1;
	UpdateData(FALSE);
}

void CPopMemoryCtrDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}
