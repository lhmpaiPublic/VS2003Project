// SpeedMemoryDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "PCSCControl.h"
#include "UDLLControl.h"
#include "staticmyfile.h"
#include "SVMassanger.h"
#include "SVMassangerDlg.h"

// CSpeedMemoryDlg 대화 상자입니다.
BOOL CSVMassangerDlg::bMemorySpeed=FALSE;
IMPLEMENT_DYNAMIC(CSpeedMemoryDlg, CDialog)
CSpeedMemoryDlg::CSpeedMemoryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSpeedMemoryDlg::IDD, pParent)
	, m_Speed(0),
	bvisible(0)
{
	SVdlg=((CSVMassangerDlg*)pParent);
}

CSpeedMemoryDlg::~CSpeedMemoryDlg()
{
}

void CSpeedMemoryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_LOW, m_Speed);
}


BEGIN_MESSAGE_MAP(CSpeedMemoryDlg, CDialog)
	ON_WM_ACTIVATEAPP()
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_RADIO_LOW, OnBnClickedRadioLow)
	ON_BN_CLICKED(IDC_RADIO_HIGH, OnBnClickedRadioHigh)
END_MESSAGE_MAP()


// CSpeedMemoryDlg 메시지 처리기입니다.

BOOL CSpeedMemoryDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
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
	
	/*if(CSVMassangerDlg::Card->bOpen(1))
	{
		m_Speed = 0;
	}
	else
		m_Speed = 1;*/

	UpdateData(FALSE);
	if(!SVdlg->SmartCardThread())
	{
		EndDialog(IDCANCEL);
		return FALSE;
	}
	bvisible=TRUE;
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSpeedMemoryDlg::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CDialog::OnActivateApp(bActive, dwThreadID);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(bActive==WA_INACTIVE)
	{
		OnOK();
	}
}

void CSpeedMemoryDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CStaticMyFile::logfile("Speed:%s", m_Speed ? "TRUE":"FALSE");
	if(m_Speed == 0)
	{
		CSVMassangerDlg::UDll->SPortEnable(); CSVMassangerDlg::bMemorySpeed=TRUE;
	}
	else
	{
		CSVMassangerDlg::UDll->SPortDisable();CSVMassangerDlg::bMemorySpeed=TRUE; 
	}
	OnOK();
}

void CSpeedMemoryDlg::OnBnClickedRadioLow()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Speed = 0;
	UpdateData(FALSE);
}

void CSpeedMemoryDlg::OnBnClickedRadioHigh()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_Speed = 1;
	UpdateData(FALSE);
}
