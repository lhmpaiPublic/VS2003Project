// SmartCardFindDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Tray.h"
#include "SmartCardFindDlg.h"
#include "TrayDlg.h"

// CSmartCardFindDlg 대화 상자입니다.
#define PROGRESSTOTALSIzE 20

IMPLEMENT_DYNAMIC(CSmartCardFindDlg, CDialog)
CSmartCardFindDlg::CSmartCardFindDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSmartCardFindDlg::IDD, pParent),
	progress(0),
	EVent(NULL),
	bProgress(0),
	loopTime(INFINITE),
	hSmtThread(NULL)
{
	pTray=(CTrayDlg*)pParent;
}

CSmartCardFindDlg::~CSmartCardFindDlg()
{
	
}

void CSmartCardFindDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSmartCardFindDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, OnBnClickedButtonCancel)
END_MESSAGE_MAP()


// CSmartCardFindDlg 메시지 처리기입니다.
BOOL CSmartCardFindDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	RunProgress(0);
	int nDesktopWidth = GetSystemMetrics(SM_CXSCREEN);
	int nDesktopHeight = GetSystemMetrics(SM_CYSCREEN);
	RECT rc;
	GetWindowRect(&rc);
	int cx=rc.right-rc.left;
	int hcx=cx/2;
	int cy=rc.bottom-rc.top;
	int hcy=cy/2;
	int hpcx=(nDesktopWidth/2)-hcx;
	int hpcy=(nDesktopHeight/2)-hcy;
	SetWindowPos(&CWnd::wndTop,hpcx,hpcy,cx,cy,SWP_NOZORDER|SWP_NOREPOSITION);
	ShowWindow(SW_HIDE);
	CStaticMyFile::logfile("---------스마트카드 감시 클래스 초기화 ----------");
	SetDevFind();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CSmartCardFindDlg::RunProgress(int option)
{
	CWnd*    poProgress = NULL;
	CBitmap* poBitmap   = NULL;
	CWnd*    poMessage  = NULL;
	poProgress = (CStatic*) GetDlgItem(IDC_STATIC_PROGESS);
	poBitmap = new CBitmap();
	poBitmap->LoadBitmap(IDB_BMP_AQUA);
	poMessage = NULL;

#ifdef dCSP_DIALOG_PROGRESS
	{ // Pointer living CSkinProgress demonstration]

		if(poMessage != NULL)
		{ // WITH TEXT
			m_poSkinProgress = new CSkinProgress
				(
				poProgress,
				PROGRESSTOTALSIzE,
				poBitmap,
				FALSE,
				poMessage,
				"",
				0
				);
		}
		else
		{ // WITHOUT TEXT
			m_poSkinProgress = new CSkinProgress
				(
				poProgress,
				PROGRESSTOTALSIzE,
				poBitmap
				,FALSE
				);
		}
		// end
	}
#endif //dCSP_DIALOG_PROGRESS
	return 0;
}

BOOL CSmartCardFindDlg::StepProgress(int progress)
{
#ifdef dCSP_DIALOG_PROGRESS
	m_poSkinProgress->SetPos(progress);
	m_poSkinProgress->StepIt();
#endif // dCSP_DIALOG_PROGRESS
	return 0;
}
BOOL CSmartCardFindDlg::Start(void)
{
	CStaticMyFile::logfile("----------프로그래스바 시작----------");
	progress=0; bProgress=1;  ShowWindow(SW_SHOW);
	return 0;
}

BOOL CSmartCardFindDlg::Stop(void)
{
	CStaticMyFile::logfile("----------프로그래스바 종료-다시 탐색---------");
	bProgress=0;	ShowWindow(SW_HIDE);		return 0;
}
//--------------------------------------------------------------
//|
//|디바이스체크 Thread 함수
//|
//---------------------------------------------------------------
DWORD WINAPI CSmartCardFindDlg::DevFindThreadProc(LPVOID param)
{
	CStaticMyFile::logfile("스마트카드 디비이스 탐색--쓰래드-------------시작");
	CSmartCardFindDlg* d=(CSmartCardFindDlg*)param;
	bool loop=1;
	while(loop)
	{
		DWORD result=WaitForSingleObject(d->EVent,d->loopTime);
		switch(result)
		{
		case WAIT_OBJECT_0:	loop=0;CStaticMyFile::logfile("--스마트카드 디비이스 탐색--쓰래드종료이벤트받았다----------");	break;
		case WAIT_TIMEOUT: d->DevFind();
		}
	}
	CloseHandle(d->EVent); d->EVent=NULL;
	CStaticMyFile::logfile("스마트카드 디비이스 탐색--쓰래드------------종료");
	return 0;
}
BOOL CSmartCardFindDlg::SetDevFind()
{
	DWORD ThreadId=NULL;	hSmtThread=NULL; Sus=0;
	CStaticMyFile::logfile("스래드 생성");
	EVent=CreateEvent(NULL, FALSE, FALSE, NULL);
	hSmtThread = CreateThread(NULL, 0,DevFindThreadProc, (PVOID)this, 0, &ThreadId);
	loopTime=300;
	if(hSmtThread)
	{
		return TRUE;
	}
	AfxMessageBox("쓰래드를 생성하지 못했다");
	return FALSE;
}
BOOL CSmartCardFindDlg::DevFind()
{
	switch(bProgress)
	{
	case 0:
		if(CStaticMyFile::_tmain(ANYQ_DEVICE_NAME)||CStaticMyFile::_tmain(EMV_DEVICE_NAME))
		{
			if(bFindSmartCard)
				break;
			CStaticMyFile::logfile("--스마트카드 디비이스 탐색--애니쿼터스 디바이스를 찾았다");
			Start(); pTray->Resume();
		}
		break;
	case 1:
		StepProgress(progress); progress++; if(progress>=PROGRESSTOTALSIzE) progress=0;
		if((CStaticMyFile::_tmain(ANYQ_DEVICE_NAME)==0)&&(CStaticMyFile::_tmain(EMV_DEVICE_NAME)==0))
		{
			CStaticMyFile::logfile("----찾은 디바이스를 감시에 실패하여 돌아간다---");
			Stop(); pTray->Suspend();
		}
		break;
	default:
		{
			Stop(); pTray->Suspend();
		}break;
	}	
	return 0;
}
BOOL CSmartCardFindDlg::StopDevFind()
{
	if(EVent)
	{
		Resume(); bProgress=2; ShowWindow(SW_HIDE);
		CStaticMyFile::logfile("---스마트카드 디비이스 탐색--쓰래드종료이벤트발생------------------");
		SetEvent(EVent); 
	}
	return 0;
}

void CSmartCardFindDlg::OnBnClickedButtonCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	MessageBox("제품을 빼고 확인을 눌러주세요");
	Stop(); pTray->Suspend();
}
void CSmartCardFindDlg::Suspend()
{
	if(!Sus)
	{
		SuspendThread(hSmtThread);	Sus=1;
	}
}
void CSmartCardFindDlg::Resume()
{
	if(Sus)
	{
		ResumeThread(hSmtThread);	Sus=0;
	}
}