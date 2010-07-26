// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#define  BUTMAX_ITEM 8
#define  BUTBASESETTING_ITEM 2
CButtonMenuDialog::CButtonMenuDialog():
ButRepository(NULL),
loopcount(0),
framspeed(0.f),
framset(0.f),
startbut(0),
endbut(0),
suItm(0),
bAnimaiton(TRUE),
bCursor(FALSE)
{}
CButtonMenuDialog::~CButtonMenuDialog()
{
}
LRESULT CButtonMenuDialog::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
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
LRESULT CButtonMenuDialog::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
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
		mbbut.push_back(but);
		but=NULL;
	}
	CString subt;
	vecInt subtdata;
	subt.LoadString(_RESMODULE, suItm);
	_STRING::Tokenize((LPSTR)(LPCTSTR)subt, subtdata);
	int fir=subtdata[0]; int sco=subtdata[1]+1;
	for(int ubut=fir;ubut<sco; ubut++)
	{
		CSuperButton* but=new CSuperButton;
		CString substrbut;
		vecInt subbutdata;
		substrbut.LoadString(_RESMODULE, ubut);
		_STRING::Tokenize((LPSTR)(LPCTSTR)substrbut, subbutdata);

		but->init(ButRepository,subbutdata[0],subbutdata[1],subbutdata[2],subbutdata[3],subbutdata[4]);
		but->Create(m_hWnd, CRect(subbutdata[5], subbutdata[6], 0, 0),_T(""), WS_CHILD | WS_VISIBLE, 0, subbutdata[7]);
		but->SetSuperButFont(&fontinfo,&fontcolor);
		but->ShowWindow(SW_HIDE);
		sbbut.push_back(but);
		but=NULL;
	}
	if(butItems.size())
	{
		for(int itm=0; itm<(int)butItems.size(); itm++)
		{
			sbbut[itm]->SetWindowText (_STRING::GetTokenString(butItems[itm],0));
			sbbut[itm]->ShowWindow(SW_SHOW);
		}
	}
	else
	{
		int startitm = subtdata[2];
		int enditm = subtdata[3]+1;
		for(int itm =startitm ,bin=0; itm<enditm; itm++ ,bin++)
		{
			CString strItem;
			vecString vecItem;
			strItem.LoadString(_RESMODULE, itm);
			_STRING::Tokenize((LPSTR)(LPCTSTR)strItem, vecItem);
			sbbut[bin]->SetWindowText (vecItem[0]);
			sbbut[bin]->ShowWindow(SW_SHOW);
			butItems.push_back(strItem);
		}
	}
	subtdata.clear();
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, rgn[loopcount], 0, RGN_COPY);
	SetWindowRgn(hBaseRgn,true);
	DeleteObject(hBaseRgn);
	CSize skinsize;
	Skin[loopcount].GetSize(skinsize);
	SetWindowPos(NULL,WinPos.x-(skinsize.cx/2),WinPos.y-(skinsize.cy/2),skinsize.cx, skinsize.cy,SWP_SHOWWINDOW);
	return TRUE;
}

LRESULT CButtonMenuDialog::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	for(int bt=0; bt<(int)sbbut.size(); bt++)
	{
		sbbut[bt]->DestroyWindow();
		SAFEDELETE(sbbut[bt]);
	}
	sbbut.clear();
	for(int bt=0; bt<(int)mbbut.size(); bt++)
	{
		mbbut[bt]->DestroyWindow();
		SAFEDELETE(mbbut[bt]);
	}
	mbbut.clear();
	for(int pal=0; pal<(int)palette.size(); pal++)
	{
		palette[pal].DeleteObject();
	}
	return 0;
}

void CButtonMenuDialog::CloseDialog()
{
	_SFILE::CreateWriteFile("ButUrl.txt",butItems);
	_SFILE::CreateWriteFile("ButFontColor.txt",fontset);
	DestroyWindow();
}
void CButtonMenuDialog::PreSubclassWindow(HWND hWnd)
{
}
void CButtonMenuDialog::init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn, UINT _skin, int fm, UINT _cursor, UINT _start,UINT _end,UINT _suItm)
{
	_SFILE::CreateReadFile("ButUrl.txt",butItems);
	if(!_SFILE::CreateReadFile("ButFontColor.txt",fontset))
	{
		//폰트 설정
		fontinfo.lfHeight   = 12;
		fontinfo.lfWeight   = 0;
		fontinfo.lfEscapement  = 0;
		fontinfo.lfOrientation  = 0;
		fontinfo.lfWeight   = FW_BOLD;
		fontinfo.lfItalic   = FALSE;
		fontinfo.lfUnderline  = FALSE;
		fontinfo.lfStrikeOut  = FALSE;
		fontinfo.lfCharSet   = DEFAULT_CHARSET;
		fontinfo.lfOutPrecision = OUT_CHARACTER_PRECIS;
		fontinfo.lfClipPrecision = CLIP_CHARACTER_PRECIS;
		fontinfo.lfQuality   = DEFAULT_QUALITY;
		fontinfo.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
		strcpy(fontinfo.lfFaceName, _T("굴림체"));
		//폰트 칼라
		fontcolor=0;
		fontset.push_back(MakeFontString());
	}
	else
	{
		vecString vecItem;
		_STRING::Tokenize((LPSTR)(LPCTSTR)fontset[0], vecItem);
		//폰트 설정
		fontinfo.lfHeight   = atoi(vecItem[0]);
		fontinfo.lfWeight   = atoi(vecItem[1]);
		fontinfo.lfEscapement  = atoi(vecItem[2]);
		fontinfo.lfOrientation  = atoi(vecItem[3]);
		fontinfo.lfWeight   = atoi(vecItem[4]);
		fontinfo.lfItalic   = atoi(vecItem[5]);
		fontinfo.lfUnderline  = atoi(vecItem[6]);
		fontinfo.lfStrikeOut  = atoi(vecItem[7]);
		fontinfo.lfCharSet   = atoi(vecItem[8]);
		fontinfo.lfOutPrecision = atoi(vecItem[9]);
		fontinfo.lfClipPrecision = atoi(vecItem[10]);
		fontinfo.lfQuality   = atoi(vecItem[11]);
		fontinfo.lfPitchAndFamily = atoi(vecItem[12]);
		strcpy(fontinfo.lfFaceName, vecItem[13]);
		//폰트 칼라
		fontcolor=atoi(vecItem[14]);

	}
	ButRepository=_butRepository;
	DlgRepository=_DlgRepository;
	framset=framspeed=1.f/fm;
	// 초기 세팅 좌표
	WinPos=_dlgpos;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//마스크 값
	rgn = _DlgRepository->GethRen(_rgn);
	//스킨 값
	Skin = _DlgRepository->GetSkin(_skin);
	//버튼을 생성할 UI 저장 윈도우 성생후 버튼 생성하기 위해서
	startbut=_start;
	endbut=_end+1;
	//삭제버튼, 추가버튼 초기 데이터 설정
	suItm=_suItm;
}
CString CButtonMenuDialog::MakeFontString()
{
	TCHAR str[MAX_PATH];
	_stprintf(str,_T("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%s,%d"),
		fontinfo.lfHeight,
		fontinfo.lfWeight,
		fontinfo.lfEscapement,
		fontinfo.lfOrientation ,
		fontinfo.lfWeight,
		fontinfo.lfItalic,
		fontinfo.lfUnderline ,
		fontinfo.lfStrikeOut,
		fontinfo.lfCharSet,
		fontinfo.lfOutPrecision,
		fontinfo.lfClipPrecision,
		fontinfo.lfQuality,
		fontinfo.lfPitchAndFamily,
		fontinfo.lfFaceName,
		fontcolor);
	return str;
}
void CButtonMenuDialog::SetMaskDraw(float et)
{
	if(bAnimaiton)
	{
		framspeed-=et;
		if(framspeed<0.f)
		{
			int backloop=loopcount;
			loopcount++;
			int listcount =(int) butItems.size();
			if(loopcount>listcount-2)
			{
				loopcount=listcount-2; bAnimaiton=FALSE;
			}
			HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
			CombineRgn(hBaseRgn, rgn[loopcount], 0, RGN_COPY);
			SetWindowRgn(hBaseRgn,true);
			DeleteObject(hBaseRgn);
			RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
			framspeed=framset+framspeed;
		}
	}
}
void CButtonMenuDialog::Show(int nCmdShow)
{
	if(nCmdShow==SW_HIDE)
	{
		_SFILE::CreateWriteFile("ButUrl.txt",butItems);
		_SFILE::CreateWriteFile("ButFontColor.txt",fontset);
	}
	ShowWindow(nCmdShow);
}
void CButtonMenuDialog::SetAnimation(BOOL bAllani)
{
	bAnimaiton = TRUE; 
	if(bAllani) loopcount=0;
}
// WM_PAINT메세지 핸들러

void CButtonMenuDialog::DoPaint(CDCHandle dc)
{
	// 팔레트를 선택
	HPALETTE hOldPalette=NULL;
	if(palette.size())
	{
		hOldPalette = dc.SelectPalette(palette[loopcount], FALSE);
		dc.RealizePalette();
	}
	if((loopcount>=0&&(int)Skin.size()>loopcount)&&!Skin[loopcount].IsNull())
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

void CButtonMenuDialog::Draw()
{
	CClientDC dc(m_hWnd);
	// 팔레트를 선택
	HPALETTE hOldPalette=NULL;
	if(palette.size())
	{
		hOldPalette = dc.SelectPalette(palette[loopcount], FALSE);
		dc.RealizePalette();
	}
	if((loopcount>=0&&(int)Skin.size()>loopcount)&&!Skin[loopcount].IsNull())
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
BOOL CButtonMenuDialog::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
void CButtonMenuDialog::OnMouseMove(UINT nFlags, CPoint point) 
{
	if(point.y<30)
	{
		bCursor=TRUE;
		PostMessage(WM_NCLBUTTONDOWN,HTCAPTION,MAKEWPARAM(point.x, point.y));
	}
	else
		bCursor=FALSE;
}
void CButtonMenuDialog::OnLButtonDown(UINT nFlags, CPoint point)
{
}
void CButtonMenuDialog::OnLButtonUp(UINT nFlags, CPoint point)
{
}
void CButtonMenuDialog::OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_BUTTON_1:
	case IDC_BUTTON_2:
	case IDC_BUTTON_3:
	case IDC_BUTTON_4:
	case IDC_BUTTON_5:
	case IDC_BUTTON_6:
	case IDC_BUTTON_7:
	case IDC_BUTTON_8:LinkUrl(nID);
		break;
	case IDC_SUBBUTTON_1:insertItem();
		break;
	case IDC_SUBBUTTON_2: deleteItem();
		break;
	case IDC_SUBBUTTON_4: Show(SW_HIDE);
		break;
	case IDC_SUBBUTTON_5: SetMenuFont();
		break;
	}
}

void CButtonMenuDialog::LinkUrl(UINT nID)
{
	if(nID>=IDC_BUTTON_1&&nID<=IDC_BUTTON_8)
	{
		CString  str = _STRING::GetTokenString(butItems[nID-IDC_BUTTON_1],1);
		_COMSHELL::ShellUrl(m_hWnd,str,SW_SHOWNORMAL);
	}
}
void CButtonMenuDialog::insertItem()
{
	int itmcount = (int)butItems.size();
	if(itmcount<BUTMAX_ITEM)
	{
		CRect rc;
		GetWindowRect(&rc);
		CInsertMenuDialog insertdlg;
		insertdlg.init(DlgRepository,ButRepository,CPoint(rc.left,rc.top),IDS_DLGSETTINGSUBMENUGENAA_1);
		insertdlg.DoModal();
		int bin = itmcount;
		sbbut[bin]->SetWindowText (insertdlg.GetShortName());
		sbbut[bin]->ShowWindow(SW_SHOW);
		butItems.push_back(insertdlg.GetShortName()+","+insertdlg.GetUrl());
		SetAnimation(FALSE);
	}
}
void CButtonMenuDialog::deleteItem()
{
	int itmcount = (int)butItems.size();
	if(itmcount>BUTBASESETTING_ITEM)
	{
		int bin = itmcount-1;
		sbbut[bin]->SetWindowText ("");
		sbbut[bin]->ShowWindow(SW_HIDE);
		butItems.erase(butItems.begin() + bin); 
		SetAnimation(FALSE);
	}
}
void CButtonMenuDialog::SetMenuFont()
{
	CFontDialog dlgFont;
	dlgFont.m_cf.nFontType=BOLD_FONTTYPE|ITALIC_FONTTYPE;
	dlgFont.m_cf.rgbColors=fontcolor;
	dlgFont.m_cf.Flags|=CF_NOVERTFONTS|CF_SCRIPTSONLY|CF_NOSCRIPTSEL|CF_FIXEDPITCHONLY
		|CF_LIMITSIZE|CF_NOVECTORFONTS|CF_TTONLY|CF_INITTOLOGFONTSTRUCT;
	dlgFont.m_cf.nSizeMax=16;
	dlgFont.m_cf.nSizeMin=12;
	dlgFont.m_cf.lpLogFont=&fontinfo;
	dlgFont.DoModal();
	fontcolor=dlgFont.m_cf.rgbColors;
	for(int bt=0; bt<(int)sbbut.size(); bt++)
	{
		sbbut[bt]->SetSuperButFont(&fontinfo,&fontcolor);
	}
	fontset[0]=MakeFontString();
	SetAnimation(TRUE);
}