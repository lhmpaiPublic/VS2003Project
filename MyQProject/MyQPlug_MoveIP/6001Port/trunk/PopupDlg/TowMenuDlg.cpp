// TowMenuDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "TowMenuDlg.h"
#include "DlgControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
// CTowMenuDlg 대화 상자입니다.

#define WM_LIST_SELCHANGE   WM_USER+100

IMPLEMENT_DYNAMIC(CTowMenuDlg, CDialog)
CTowMenuDlg::CTowMenuDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTowMenuDlg::IDD, pParent),
	bEnableDlg(0),
	Width(0),
	Height(0),
	Listindex(LB_ERR),
	bDataLoad(0)
{
	memset(&Skinpos,0,sizeof(POINT));
	memset(&Winpos,0,sizeof(POINT));
}

CTowMenuDlg::~CTowMenuDlg()
{
}

void CTowMenuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDCLIST_MENUTOW, mListBox);
	DDX_Control(pDX, IDCTOW_BUT_0, mExit);
	DDX_Control(pDX, IDCTOW_BUT_INSERT, mButInsert);
	DDX_Control(pDX, IDCTOW_BUT_DELETE, mButDelete);
	DDX_Control(pDX, IDCTOW_BUT_GO, mButGo);
}


BEGIN_MESSAGE_MAP(CTowMenuDlg, CDialog)
	ON_BN_CLICKED(IDCTOW_BUT_INSERT, OnBnClickedButInsert)
	ON_BN_CLICKED(IDCTOW_BUT_0, OnBnClickedBut0)
	ON_BN_CLICKED(IDCTOW_BUT_DELETE, OnBnClickedButDelete)
	ON_BN_CLICKED(IDCTOW_BUT_GO, OnBnClickedButGo)
	ON_MESSAGE(WM_LIST_SELCHANGE, OnSelChangeListBox)
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_EN_SETFOCUS(IDCTOW_EDIT_URL, OnEnSetfocusEditUrl)
	ON_MESSAGE(WM_ENTERSIZEMOVE, OnEnterSizeMove)
	ON_MESSAGE(WM_EXITSIZEMOVE, OnExitSizeMove) 
END_MESSAGE_MAP()


// CTowMenuDlg 메시지 처리기입니다.

BOOL CTowMenuDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
BOOL CTowMenuDlg::SettingMask(DWORD mask)
{
	CImage Image;
	CBitmap mpMask;
	if(CStaticGDI::ImageLoad(CStaticGDI::hUse,mask,"IMAGE",Image))
	{
		if(!Image.IsNull())
		{
			mpMask.Attach(HBITMAP(Image));
			COLORREF TansColor1=RGB(254,254,254);
			COLORREF TansColor2=RGB(1,1,1);
			CStaticGDI::SetShapeBitmap(m_hWnd,mpMask,TansColor1,TansColor2,TRUE);
			mpMask.Detach();
			Image.Destroy();
			return TRUE;
		}
	}
	return FALSE;
}
void CTowMenuDlg::initListLoadOne(void (CDlgControl::*f)(DWORD, RECT*),POINT pos)
{
	if(bDataLoad==FALSE)
	{
		pfunc=f;
		CString str;
		vector<int> data;
		str.LoadString(CStaticGDI::hUse,IDS_TWOMENUDLGPOS_0);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				if(data[0])
				{
					Skinpos.x=data[1];Skinpos.y=data[2];
					Winpos.x=data[3];Winpos.y=data[4];
					SettingMask(IDR_TWOMENUDLG_MASK);
					if(CStaticGDI::ImageLoad(CStaticGDI::hUse,IDR_TWOMENUDLG_SKIN,"IMAGE",SkinImage))
					{
						Width=SkinImage.GetWidth();
						Height=SkinImage.GetHeight();
					}
					mExit.LoadPNG(this,IDR_TWOMENUDLG_X,IDS_TWOMENUDLGPOS_X,0);
					mButInsert.LoadPNG(this,IDR_TWOMENUDLG_INSERT,IDS_TWOMENUDLGPOS_IN,0);
					mButDelete.LoadPNG(this,IDR_TWOMENUDLG_DELETE,IDS_TWOMENUDLGPOS_DE,0);
					mButGo.LoadPNG(this,IDR_TWOMENUDLG_GO,IDS_TWOMENUDLGPOS_GO,0);
					EditSetting(IDCTOW_EDIT_URLNAME,IDS_TWOMENUDLGPOS_NAME);
					ListSetting();
				}
				data.clear();
			}
		}
	
		bDataLoad=TRUE;
		bEnableDlg=FALSE;
	}
	if(bEnableDlg==FALSE)
	{
		int sel=mListBox.GetCount()-1; 
		if(sel!= LB_ERR)
		{	
			mListBox.SetCurSel(0);
			SendMessage(WM_LIST_SELCHANGE, 0, 0);
		}
		SetWindowPos(NULL,pos.x-Winpos.x, pos.y+Winpos.y,0,0,SWP_NOZORDER|SWP_NOSIZE);
		ShowWindow(SW_SHOW);
		bEnableDlg=TRUE;
	}
}
//--------------------------------------------------------------
//|
//|서브 메뉴 컨트롤 부분
//|
//---------------------------------------------------------------
LRESULT CTowMenuDlg::OnSelChangeListBox(WPARAM wParam, LPARAM lParam)
{
	Listindex=(int)wParam;
	if(UrlList[Listindex].GetLength())
	{
		vector<CString> token;
		_STRING::Tokenize((LPSTR)(LPCTSTR)UrlList[Listindex],token);
		SetDlgItemText(IDCTOW_EDIT_URLNAME,token[0]);
		SetDlgItemText(IDCTOW_EDIT_URL,token[1]);
	}
	return S_OK;
}
//--------------------------------------------------------------
//|
//|List Setting
//|
//---------------------------------------------------------------
void CTowMenuDlg::ListSetting()
{
	CString FontStyle="돋움";
	mListBox.InitList(this,WM_LIST_SELCHANGE,LISTBOX_BACK_COLOR, RGB(0,255,0), RGB(20,67,120), 24, 24);
	LONG h=14;
	LONG w=0;
	mListBox.SetLBListFont((LPSTR)(LPCTSTR)FontStyle, h, w);
	mListBox.SetGrid(TRUE); 
	//아이콘 하나 추가한다
	mListBox.AddIcon(CStaticGDI::hUse,IDI_TOWDLG_1);
	int nCount=mListBox.GetCount();
	for(int i=0;i<nCount;i++)
	{
		mListBox.DeleteString(0);
	}
	_SFILE::FileArchiveLoad("Shortcut.txt",UrlList);
	CString str1;
	for(int j = 0; j <(int) UrlList.size(); j++)
	{
		vector<CString> token;
		_STRING::Tokenize((LPSTR)(LPCTSTR)UrlList[j],token);
		mListBox.AddString(token[0]);
	}
	CString str;
	vector<int> data;
	str.LoadString(CStaticGDI::hUse,IDS_TWOMENUDLGPOS_LIST);
	_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
	RECT rcp;
	GetClientRect(&rcp);
	mListBox.SetWindowPos(this,rcp.left+data[1],rcp.top+data[2],data[3],data[4], SWP_NOZORDER);
}
//**----------------------------------------------------------
//** 창닫기
//**----------------------------------------------------------
void CTowMenuDlg::DlgClose()
{
		ShowWindow(SW_HIDE);
		bEnableDlg=FALSE;
}
//**----------------------------------------------------------
//** 결과값이 외부에서 사용될때
//**----------------------------------------------------------
void CTowMenuDlg::Clicked(DWORD flag,RECT* r)
{
	if(CDlgControl::pDlgCon)
		(CDlgControl::pDlgCon->*pfunc)(flag, r);
}
//**----------------------------------------------------------
//** 인터넷 바로가기  X 버튼
//**----------------------------------------------------------
void CTowMenuDlg::OnBnClickedBut0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	DlgClose();
}
BOOL CTowMenuDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch(pMsg->wParam)
			{
			case VK_ESCAPE: DlgClose();
				return TRUE;
			case VK_RETURN:
				return TRUE;
			}
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
//--------------------------------------------------------------
//|
//|Edit 컨트롤 위치 설정함수
//|
//---------------------------------------------------------------
void CTowMenuDlg::EditSetting(DWORD Id, DWORD pos)
{
	CWnd* p=NULL;
	for(int i = 0; i < TWOMENU_EDITMAXNUM; i++)
	{
		p=GetDlgItem(Id+i);
		if(p)
		{
			CStaticGDI::EditSettingPos(this,p, pos+i);
		}
		if(i==0)
			p->SetFocus();
	}
}
//--------------------------------------------------------------
//|
//|추가 버튼
//|
//---------------------------------------------------------------
void CTowMenuDlg::OnBnClickedButInsert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(UrlList.size()<TWO_URLLISTMAX)
	{

		CString str1, url, urlName;
		GetDlgItemText(IDCTOW_EDIT_URL,url);
		GetDlgItemText(IDCTOW_EDIT_URLNAME,urlName);
		if(urlName.GetLength())
		{
			str1=urlName+","+url;
			UrlList.push_back(str1);
			mListBox.AddString(urlName);
			int sel=mListBox.GetCount()-1; 
			if(sel!= LB_ERR)
			{	
				mListBox.SetCurSel(sel);
				SendMessage(WM_LIST_SELCHANGE, sel, 0);
			}
			_SFILE::FileArchiveStore("Shortcut.txt",UrlList);
		}
		else
			MessageBox("단축네임을 적용하세요","MYQ");
	}
	else
		MessageBox("8개이상은 추가할 수 없습니다","MYQ");
}
//--------------------------------------------------------------
//|
//|삭제 버튼
//|
//---------------------------------------------------------------
void CTowMenuDlg::OnBnClickedButDelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(Listindex!=LB_ERR)
	{
		mListBox.DeleteString(Listindex);
		_STRING::DeleteVector(UrlList,Listindex);
		Listindex=LB_ERR;
		SetDlgItemText(IDCTOW_EDIT_URL,"");
		SetDlgItemText(IDCTOW_EDIT_URLNAME,"");
		int sel=mListBox.GetCount()-1; 
		if(sel!= LB_ERR)
		{	
			mListBox.SetCurSel(sel);
			SendMessage(WM_LIST_SELCHANGE, sel, 0);
		}
		_SFILE::FileArchiveStore("Shortcut.txt",UrlList);
	}
	else
		MessageBox("선택된 아이템이 없습니다","MYQ");
}
//--------------------------------------------------------------
//|
//|접속 버튼
//|
//---------------------------------------------------------------
void CTowMenuDlg::OnBnClickedButGo()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString Url;
	GetDlgItemText(IDCTOW_EDIT_URL,Url);
	if(Url.GetLength())
	{
		ShellExecute(AfxGetApp()->GetMainWnd()->m_hWnd, _T("open"), _T("iexplore.exe"), _T(Url), NULL, SW_SHOWNORMAL);
	}
}
//--------------------------------------------------------------
//|
//|url edit 창에 포커스가 설정될때 
//|
//---------------------------------------------------------------
void CTowMenuDlg::OnEnSetfocusEditUrl()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	Listindex=LB_ERR;
	SetDlgItemText(IDCTOW_EDIT_URL,"");
	SetDlgItemText(IDCTOW_EDIT_URLNAME,"");
}
void CTowMenuDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	RECT rc;
	GetClientRect(&rc);
	if(rc.top+30>point.y)
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	CDialog::OnMouseMove(nFlags, point);
}

void CTowMenuDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(!SkinImage.IsNull())
	{
		SkinImage.BitBlt(dc.m_hDC,Skinpos.x,Skinpos.y,Width, Height,0,0,SRCCOPY);
	}
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.
}

HBRUSH CTowMenuDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	//if(nCtlColor==CTLCOLOR_EDIT||nCtlColor==CTLCOLOR_LISTBOX)
	//{
		return hbr;
	//}
	pDC->SetBkMode(TRANSPARENT); 
	return (HBRUSH)GetStockObject(NULL_BRUSH); 
}
HRESULT CTowMenuDlg::OnEnterSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) ^ WS_EX_LAYERED);
	::SetLayeredWindowAttributes( m_hWnd, 0, 128, LWA_ALPHA);
	return S_OK;
}


HRESULT CTowMenuDlg::OnExitSizeMove(WPARAM wParam, LPARAM lParam)
{
	::SetLayeredWindowAttributes( m_hWnd, 0, 255, LWA_ALPHA);
	::SetWindowLong(m_hWnd, GWL_EXSTYLE, GetWindowLong(m_hWnd, GWL_EXSTYLE) &~WS_EX_LAYERED);
	return S_OK;
}