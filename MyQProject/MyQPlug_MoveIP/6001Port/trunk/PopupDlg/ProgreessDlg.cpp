// ProgreessDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ProgreessDlg.h"

// CProgreessDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CProgreessDlg, CDialog)
CProgreessDlg::CProgreessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CProgreessDlg::IDD, pParent),
	m_poSkinProgress(NULL),
	bShow(0)
{
}

CProgreessDlg::~CProgreessDlg()
{
	if(m_poSkinProgress)
	{
		delete m_poSkinProgress; m_poSkinProgress=NULL;
	}
}

void CProgreessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CProgreessDlg, CDialog)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CProgreessDlg 메시지 처리기입니다.

BOOL CProgreessDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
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
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
BOOL CProgreessDlg::RunProgress(int size)
{
	CWnd*    poProgress = NULL;
	CBitmap poBitmap;//  = NULL;
	CWnd*    poMessage  = NULL;
	poProgress = (CStatic*) GetDlgItem(IDCSTATIC_PROGREESS);
	//poBitmap = new CBitmap();
	poBitmap.LoadBitmap(IDB_PROGREESSBAR);
	poMessage = NULL;

#ifdef dCSP_DIALOG_PROGRESS
	{ // Pointer living CSkinProgress demonstration]

		if(poMessage != NULL)
		{ // WITH TEXT
			m_poSkinProgress = new CSkinProgress
				(
				poProgress,
				size,
				&poBitmap,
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
				size,
				&poBitmap
				,FALSE
				);
		}
		// end
	}
#endif //dCSP_DIALOG_PROGRESS
	if(m_poSkinProgress)
	{
		ShowWindow(SW_SHOW); bShow = TRUE;
	}
	return 0;
}

BOOL CProgreessDlg::StepProgress(int progress)
{
#ifdef dCSP_DIALOG_PROGRESS
	m_poSkinProgress->SetPos(progress);
	m_poSkinProgress->StepIt();
#endif // dCSP_DIALOG_PROGRESS
	return 0;
}
void CProgreessDlg::StopProgress()
{
	if(bShow)
	{
		if(m_poSkinProgress)
		{
			delete m_poSkinProgress; m_poSkinProgress=NULL;
		}
		ShowWindow(SW_HIDE); bShow = FALSE;
	}
}
BOOL CProgreessDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE:
			case VK_RETURN:
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CProgreessDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	StopProgress();
	CDialog::OnClose();
}
