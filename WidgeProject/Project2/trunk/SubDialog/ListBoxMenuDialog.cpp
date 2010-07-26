// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#define  LISTMAX_ITEM 8
#define  LISTBASESETTING_ITEM 2
CListBoxMenuDialog::CListBoxMenuDialog():
ButRepository(NULL),
loopcount(0),
uToolID(0),
framspeed(0.f),
framset(0.f),
startbut(0),
endbut(0),
startlist(0),
bAnimaiton(TRUE),
bCursor(FALSE)
{}
CListBoxMenuDialog::~CListBoxMenuDialog()
{
}
LRESULT CListBoxMenuDialog::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
{
	static HCURSOR hcur = LoadCursor ( _RESMODULE, MAKEINTRESOURCE(uCursorID));
	if ( NULL != hcur && bCursor)
	{
		SetCursor ( hcur );
		return TRUE;
	}
	else
	{
		SetMsgHandled(false);
		return FALSE;
	}
}
LRESULT CListBoxMenuDialog::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	//CenterWindow();
	CClientDC dc(m_hWnd);
	if(dc.GetDeviceCaps(RASTERCAPS) & RC_PALETTE)
	{
		for(int pal=0; pal<(int)Skin.size(); pal++)
		{
			CPaletteHandle palet;
			_CONGDI::MakePalettte(dc,Skin[pal],palet);
			palette.push_back(palet);
		}
	}
	for(int ubut=startbut;ubut<endbut; ubut++)
	{
		CSuperButton* but=new CSuperButton;
		CString substrbut;
		vecInt subbutdata;
		substrbut.LoadString(_RESMODULE, ubut);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrbut, subbutdata);

		but->init(ButRepository,subbutdata[0],subbutdata[1],subbutdata[2],subbutdata[3],subbutdata[4]);
		but->Create(m_hWnd, CRect(subbutdata[5], subbutdata[6], 0, 0),_T(""), WS_CHILD | WS_VISIBLE, 0, subbutdata[7]);
		but->ShowWindow(SW_SHOW);
		mbbut.push_back(but);
		but=NULL;
	}
	CString substrlist;
	vecInt sublistdata;
	substrlist.LoadString(_RESMODULE, startlist);
	_STRING::Tokenize((LPSTR)(LPCTSTR)substrlist, sublistdata);

	listbox.init(ButRepository,sublistdata[0],sublistdata[1],sublistdata[2]);
	listbox.SubclassWindow(GetDlgItem(IDC_DRAGLIST));
	listbox.MakeDragList();
	if(ListItems.size())
	{
		for(int itm=0; itm<(int)ListItems.size(); itm++)
		{
			listbox.AddString(_STRING::GetTokenString(ListItems[itm],0));
		}
	}
	else
	{
		int startitm = sublistdata[3];
		int enditm = sublistdata[4]+1;
		for(int itm =startitm; itm<enditm; itm++ )
		{
			CString strItem;
			vecString vecItem;
			strItem.LoadString(_RESMODULE, itm);
			_STRING::Tokenize((LPSTR)(LPCTSTR)strItem, vecItem);
			listbox.AddString(vecItem[0]);
			ListItems.push_back(strItem);
		}
	}
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, rgn[loopcount], 0, RGN_COPY);
	CRect box(0, 0, 0, 0);
	GetRgnBox(hBaseRgn, &box);
	listbox.Setcurrentitem(loopcount+LISTBASESETTING_ITEM,CSize(box.Width(),box.Height()));
	SetWindowRgn(hBaseRgn,true);
	DeleteObject(hBaseRgn);
	CSize skinsize;
	Skin[loopcount].GetSize(skinsize);
	SetWindowPos(NULL,WinPos.x-(skinsize.cx/2),WinPos.y-(skinsize.cy/2),skinsize.cx, skinsize.cy,SWP_SHOWWINDOW);
	return TRUE;
}

LRESULT CListBoxMenuDialog::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	for(int bt=0; bt<(int)mbbut.size(); bt++)
	{
		mbbut[bt]->UnsubclassWindow();
		SAFEDELETE(mbbut[bt]);
	}
	mbbut.clear();
	listbox.UnsubclassWindow();
	for(int pal=0; pal<(int)palette.size(); pal++)
	{
		palette[pal].DeleteObject();
	}
	return 0;
}

void CListBoxMenuDialog::CloseDialog()
{
	_SFILE::CreateWriteFile("ListUrl.txt",ListItems);
	listbox.FontinfoSave();
	DestroyWindow();
}
void CListBoxMenuDialog::PreSubclassWindow(HWND hWnd)
{
}
void CListBoxMenuDialog::init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn, UINT _skin, int fm, UINT _cursor, UINT _butstart,UINT _butend,UINT _list)
{
	_SFILE::CreateReadFile("ListUrl.txt",ListItems);
	ButRepository=_butRepository;
	DlgRepository=_DlgRepository;
	framset=framspeed=1.f/fm;
	// dlg초기 좌표
	WinPos=_dlgpos;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//마스크 값
	rgn = _DlgRepository->GethRen(_rgn);
	//스킨 값
	Skin = _DlgRepository->GetSkin(_skin);
	//버튼을 생성할 UI 저장 윈도우 성생후 버튼 생성하기 위해서
	startbut=_butstart;
	endbut=_butend+1;
	//리스트 저장
	startlist=_list;
}
void CListBoxMenuDialog::SetMaskDraw(float et)
{
	if(bAnimaiton)
	{
		framspeed-=et;
		if(framspeed<0.f)
		{
			int backloop=loopcount;
			loopcount++;
			//int listcount = ListItem.GetCount();
			int listcount =(int) ListItems.size();
			if(loopcount>listcount-LISTBASESETTING_ITEM)
			{
				loopcount=listcount-LISTBASESETTING_ITEM; bAnimaiton=FALSE;
			}
			HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
			CombineRgn(hBaseRgn, rgn[loopcount], 0, RGN_COPY);
			CRect box(0, 0, 0, 0);
			GetRgnBox(hBaseRgn, &box);
			listbox.Setcurrentitem(listcount,CSize(box.Width(),box.Height()));
			SetWindowRgn(hBaseRgn,true);
			DeleteObject(hBaseRgn);
			framspeed=framset+framspeed;
			//CSize skinsize;
			//Skin[loopcount].GetSize(skinsize);
			//SetWindowPos(NULL,0,0,skinsize.cx, skinsize.cy,SWP_NOMOVE|SWP_SHOWWINDOW);
			RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
		}
	}
}
void CListBoxMenuDialog::SetAnimation(BOOL bAllani)
{
	bAnimaiton = TRUE; 
	if(bAllani) loopcount=0;
}
// WM_PAINT메세지 핸들러

void CListBoxMenuDialog::DoPaint(CDCHandle dc)
{
	// 팔레트를 선택
	HPALETTE hOldPalette=NULL;
	if(palette.size())
	{
		hOldPalette = dc.SelectPalette(palette[loopcount], FALSE);
		dc.RealizePalette();
	}
	if(((int)Skin.size()>loopcount&&loopcount>=0)&&!Skin[loopcount].IsNull())
	{
		// 메모리데바이스콘테키스트를 작성해 , 비트 맵을 선택
		CSize skinsize;
		Skin[loopcount].GetSize(skinsize);
		CDC dcMem;
		dcMem.CreateCompatibleDC(dc);
		HBITMAP hOldBitmap = dcMem.SelectBitmap(Skin[loopcount]);
		dc.BitBlt(0, 0, skinsize.cx, skinsize.cy, dcMem, 0, 0, SRCCOPY);
		// 원의 비트 맵을 선택
		dcMem.SelectBitmap(hOldBitmap);
	}
	// 원의 팔레트를 선택
	if(palette.size())
		dc.SelectPalette(hOldPalette, FALSE);
}

void CListBoxMenuDialog::Draw()
{
	CClientDC dc(m_hWnd);
	// 팔레트를 선택
	HPALETTE hOldPalette=NULL;
	if(palette.size())
	{
		hOldPalette = dc.SelectPalette(palette[loopcount], FALSE);
		dc.RealizePalette();
	}
	if(((int)Skin.size()>loopcount&&loopcount>=0)&&!Skin[loopcount].IsNull())
	{
		// 메모리데바이스콘테키스트를 작성해 , 비트 맵을 선택
		CSize skinsize;
		Skin[loopcount].GetSize(skinsize);
		CDC dcMem;
		dcMem.CreateCompatibleDC(dc);
		HBITMAP hOldBitmap = dcMem.SelectBitmap(Skin[loopcount]);
		dc.BitBlt(0, 0, skinsize.cx, skinsize.cy, dcMem, 0, 0, SRCCOPY);
		// 원의 비트 맵을 선택
		dcMem.SelectBitmap(hOldBitmap);
	}
	// 원의 팔레트를 선택
	if(palette.size())
		dc.SelectPalette(hOldPalette, FALSE);
}
void CListBoxMenuDialog::Show(int nCmdShow)
{
	if(nCmdShow==SW_HIDE)
	{
		_SFILE::CreateWriteFile("ListUrl.txt",ListItems);
		listbox.FontinfoSave();
	}
	ShowWindow(nCmdShow);
}
BOOL CListBoxMenuDialog::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
BOOL CListBoxMenuDialog::OnBeginDrag(int nCtlID, HWND hWndDragList, POINT ptCursor)
{
	// 커서 위치의 아이템의 좌측으로 삽입 마크를 묘화
	listbox.DrawInsert(listbox.LBItemFromPt(ptCursor));
	return TRUE;
}

void CListBoxMenuDialog::OnMouseMove(UINT nFlags, CPoint point) 
{
	if(point.y<30)
	{
		bCursor=TRUE;
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	}
	else
		bCursor=FALSE;
}
void CListBoxMenuDialog::OnLButtonDown(UINT nFlags, CPoint point)
{
}
void CListBoxMenuDialog::OnLButtonUp(UINT nFlags, CPoint point)
{
}
void CListBoxMenuDialog::OnCancelDrag(int nCtlID, HWND hWndDragList, POINT ptCursor)
{
	// 삽입 마크를 소거
	listbox.DrawInsert(-1);
}

int CListBoxMenuDialog::OnDragging(int nCtlID, HWND hWndDragList, POINT ptCursor)
{
	// 커서 위치의 아이템의 좌측으로 삽입 마크를 묘화
	listbox.DrawInsert(listbox.LBItemFromPt(ptCursor));
	return 0;
}

void CListBoxMenuDialog::OnDropped(int nCtlID, HWND hWndDragList, POINT ptCursor)
{
	//// 삽입 마크를 소거
	listbox.DrawInsert(-1);
	int nSrcIndex = listbox.GetCurSel();              // 이동원의 인덱스
	int nDestIndex = listbox.LBItemFromPt(ptCursor);  // 이동처의 인덱스
	if( nDestIndex == nSrcIndex||nDestIndex<LISTBASESETTING_ITEM||nSrcIndex<LISTBASESETTING_ITEM)
		return;
	listbox.SetCurSel(-1);
	CString strText;
	listbox.GetText(nSrcIndex,(LPSTR)(LPCTSTR)strText);
	listbox.DeleteString(nSrcIndex);
	CString bupSrc = ListItems[nSrcIndex];
	ListItems.erase(ListItems.begin() + nSrcIndex); 
	listbox.InsertString(nDestIndex, strText);
	ListItems.insert(ListItems.begin() + nDestIndex,bupSrc); 
}
void CListBoxMenuDialog::ItemInsert()
{
	int count = listbox.GetCount();
	if(count<LISTMAX_ITEM)
	{
		CRect rc;
		GetWindowRect(&rc);
		CInsertMenuDialog insertdlg;
		insertdlg.init(DlgRepository,ButRepository,CPoint(rc.left,rc.top),IDS_DLGSETTINGSUBMENUGENAA_1);
		insertdlg.DoModal();
		listbox.AddString(insertdlg.GetShortName());
		ListItems.push_back(insertdlg.GetShortName()+","+insertdlg.GetUrl());
		listbox.SetCurSel(-1);
		SetAnimation(FALSE);
	}
}
void CListBoxMenuDialog::ItemDelete()
{
	int nSrcIndex = listbox.GetCurSel();              // 이동원의 인덱스
	listbox.SetCurSel(-1);
	if(nSrcIndex<LISTBASESETTING_ITEM) return;
	CString strText;
	listbox.GetText(nSrcIndex,(LPSTR)(LPCTSTR)strText);
	listbox.DeleteString(nSrcIndex);
	ListItems.erase(ListItems.begin() + nSrcIndex); 
	SetAnimation(FALSE);
}

void CListBoxMenuDialog::SetListFont()
{
	listbox.SetListFont();
}
HRESULT CListBoxMenuDialog::OnListBaoxEvent(WORD wNotifyCode, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	if(wNotifyCode==BN_PUSHED)
	{
		int nSrcIndex = listbox.GetCurSel();  
		//CString strText;
		//listbox.GetText(nSrcIndex,(LPSTR)(LPCTSTR)strText);
		CString  str = _STRING::GetTokenString(ListItems[nSrcIndex],1);
		_COMSHELL::ShellUrl(m_hWnd,str,SW_SHOWNORMAL);
		listbox.SetCurSel(-1);
	}
	return 0;
}
void CListBoxMenuDialog::OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_SUBBUTTON_1:ItemInsert();
		break;
	case IDC_SUBBUTTON_2:ItemDelete();
		break;
	case IDC_SUBBUTTON_4:Show(SW_HIDE);
		break;
	case IDC_SUBBUTTON_5: SetListFont();
		break;
	}
}
