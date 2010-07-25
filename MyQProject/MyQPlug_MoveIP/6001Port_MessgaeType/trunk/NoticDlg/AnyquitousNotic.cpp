// AnyquitousNotic.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AnyquitousNotic.h"
#include "../Explorer/\ExplorerDlg.h"

CString CAnyquitousNoticDlg::NoticFiles=NULL;
// CAnyquitousNoticDlg 대화 상자입니다.

#define  DELAYSHOW	1
IMPLEMENT_DYNAMIC(CAnyquitousNoticDlg, CDialog)
CAnyquitousNoticDlg::CAnyquitousNoticDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAnyquitousNoticDlg::IDD, pParent),
	pBrowser(NULL),
	bWindowCreate(FALSE),
	flag(0)
{
}

CAnyquitousNoticDlg::~CAnyquitousNoticDlg()
{
}

void CAnyquitousNoticDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAnyquitousNoticDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CAnyquitousNoticDlg 메시지 처리기입니다.

BOOL CAnyquitousNoticDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetWindowPos(NULL,0,0,0,0,SWP_NOZORDER);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CAnyquitousNoticDlg::OnBnClickedButton1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CButton *pChkBox = (CButton*)GetDlgItem(IDC_CHECK1);
	CString aticvecooper = CBIniFile::ini->GetActiveCooper();
	COleDateTime currentTime;
	CString currentDate; //문자열로 저장하기 위한 변수
	currentTime = COleDateTime::GetCurrentTime();
	currentDate=_STRING::DeleteChar(currentTime.Format("%Y/%m/%d"),'/'); // "yyyy/mm/dd" 이런 형식으로 문자열로 출력

	int ChkState = pChkBox->GetCheck();
	switch(ChkState)
	{
	case BST_UNCHECKED:  //체크해제
		break;
	case BST_CHECKED:   //체크
		{
			CBIniFile::ini->NoticChackDateSetting(aticvecooper, currentDate);
			((CButton*)GetDlgItem(IDC_CHECK1))->SetCheck(FALSE);
		}
		break;
	case BST_INDETERMINATE:  // 회색으로 되어 있을 경우
			break;
	}
	CloseNotic();
}
#define NOTICPOS_W 300
#define NOTICPOS_H 390

#define NOTICCHACK_W 175
#define NOTICCHACK_H 20

#define NOTICBUT_W 60
#define NOTICBUT_H 20

#define NOTICURL	_T("http://www.imyq.co.kr/code/%s.html")

#define NOVIEWCHECKCON	0x10
#define NOVIEWCON		0x20
#define NOVIEWSHOW		0x40
#define NOVIEWCOUNT		0x80

#define NOTICCOUNT		5

#define SERVERDATA	0x08
#define DATESET		0x04
#define IMGSIZE		0x02
#define URLSET		0x01
void CAnyquitousNoticDlg::ActiveNotic()
{
	BOOL bNoActive=TRUE;
	CString aticvecooper = CBIniFile::ini->GetActiveCooper();
	COleDateTime currentTime;
	CString currentDate; //문자열로 저장하기 위한 변수
	currentTime = COleDateTime::GetCurrentTime();
	currentDate=_STRING::DeleteChar(currentTime.Format("%Y/%m/%d"),'/'); // "yyyy/mm/dd" 이런 형식으로 문자열로 출력
	if(NoticFiles.GetLength())
	{
		flag = NoticFiles.GetAt(0);
	}
	RECT rc;
	if(flag&SERVERDATA)
	{
		if(flag&DATESET)
		{
			CString Renew = NoticFiles.Mid(1,8);
			CBIniFile::ini->NoticPeriodRenewSetting(aticvecooper,Renew);
			CString Period = NoticFiles.Mid(9,8);
			CBIniFile::ini->NoticPeriodPeriodSetting(aticvecooper,Period);
		}
		if(flag&IMGSIZE)
		{
			CString ImgSize = NoticFiles.Mid(17,6);
			rc.left = 0;rc.top=0;rc.right = atoi(ImgSize.Left(3)); rc.bottom = atoi(ImgSize.Right(3));
		}
		else
		{
			rc.left = 0;rc.top=0;rc.right = NOTICPOS_W; rc.bottom = NOTICPOS_H;
		}
	}
	else
	{
		rc.left = 0;rc.top=0;rc.right = NOTICPOS_W; rc.bottom = NOTICPOS_H;
	}
	if(CBIniFile::ini->GetNoticPeriodChack(aticvecooper,currentDate)||((flag&SERVERDATA)&&!(flag&DATESET)))
	{
		if(flag&NOVIEWCOUNT)
		{
			if(CBIniFile::ini->GetNoticChackCount(aticvecooper)>NOTICCOUNT)
				return;
		}
		if(CBIniFile::ini->GetNoticChackDate(aticvecooper,currentDate))
		{
			TCHAR url[MAX_PATH]={0,};
			if(flag&URLSET)
			{
				int siz = NoticFiles.GetLength()-23;
				CString sturl = NoticFiles.Mid(23,siz);
				memcpy(url, sturl,_tcsclen(_T(sturl)));
			}
			else
				wsprintf(url,NOTICURL,aticvecooper);
			pBrowser = new CWTLIExplorer();//(this->m_hWnd);
			if(pBrowser==NULL)
				return;
			if (::IsWindow(pBrowser->Create(m_hWnd, rc/*rcDefault*/, _T("about:blank"), WS_CHILD|WS_VISIBLE|WS_BORDER)))
			{
				CComVariant vNull;
				CComVariant vUrl(url);
				(*pBrowser)->Navigate2(&vUrl, &vNull, &vNull, &vNull, &vNull);
			}
			if(flag&NOVIEWCHECKCON)
				GetDlgItem(IDC_CHECK1)->SetWindowPos(this,0,0,0,0,SWP_NOZORDER);
			else
				GetDlgItem(IDC_CHECK1)->SetWindowPos(this,rc.left+5,rc.bottom+5,NOTICCHACK_W,NOTICCHACK_H,SWP_NOZORDER);
			GetDlgItem(IDC_BUTTON1)->SetWindowPos(this,rc.right-(NOTICBUT_W+5),rc.bottom+5,NOTICBUT_W,NOTICBUT_H,SWP_NOZORDER);
			if(flag&NOVIEWCON)
				SetWindowPos(NULL,0,0,rc.right,rc.bottom,SWP_NOZORDER);
			else
				SetWindowPos(NULL,0,0,rc.right,rc.bottom+30,SWP_NOZORDER);
			urlcount=5;
			SetTimer(DELAYSHOW,500,NULL);
		}
	}
}
void CAnyquitousNoticDlg::CloseNotic()
{
	if(pBrowser)
	{
		pBrowser->DestroyWindow();
		delete pBrowser;pBrowser=NULL;
	}
	SetWindowPos(NULL,0,0,0,0,SWP_NOZORDER);
	ShowWindow(SW_HIDE);
	NoticFiles="";
	flag=0;
}
void CAnyquitousNoticDlg::OnTimer(UINT nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case DELAYSHOW: 
		{
			if(flag&NOVIEWSHOW||(pBrowser->bLink<3))
			{
				ShowWindow(SW_HIDE);
				urlcount--;
				if(urlcount==0)
				{
					KillTimer(DELAYSHOW);
				}
			}
			else
			{
				ShowWindow(SW_SHOWNORMAL);
				KillTimer(DELAYSHOW);
			}
		}
		break;
	}
	CDialog::OnTimer(nIDEvent);
}
