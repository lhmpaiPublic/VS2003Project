// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"

CMySubDialog::CMySubDialog():
DlgRepository(NULL),
loopcount(0),
uToolID(0),
framspeed(0.f),
framset(0.f),
bAnimaiton(TRUE),
uCursorID(0),
LinkUrlExe(""),
LinkType(0),
LinkDlg(0)
{}
CMySubDialog::~CMySubDialog()
{
}
LRESULT CMySubDialog::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();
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
	ShowWindow(SW_HIDE);
	return TRUE;
}
LRESULT CMySubDialog::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
{
	static HCURSOR hcur = LoadCursor ( _RESMODULE, MAKEINTRESOURCE(uCursorID));
	if ( NULL != hcur )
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
LRESULT CMySubDialog::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	for(int pal=0; pal<(int)palette.size(); pal++)
	{
		palette[pal].DeleteObject();
	}
	return 0;
}

void CMySubDialog::CloseDialog()
{
	bAnimaiton=FALSE;
	DestroyWindow();
}
void CMySubDialog::PreSubclassWindow(HWND hWnd)
{
}
void CMySubDialog::init(DlgRepoInterface* _DlgRepository,CCircleMath* _cliclep, UINT _uSubItem, UINT _rgn, UINT _skin,int _ptindex, int fm, UINT _cursor, UINT _Tooltip)
{
	//형식
	CString strForm;
	vecString dataForm;
	strForm.LoadString(_RESMODULE, _uSubItem);
	_STRING::Tokenize((LPSTR)(LPCTSTR)strForm, dataForm);
	LinkType=atoi(dataForm[0]);
	if(LinkType&GDEFINE_DLGMEMBER)
        LinkDlg=atoi(dataForm[1]);
	else
        LinkUrlExe=dataForm[1];

	framset=framspeed=1.f/fm;
	//애니메이션 좌표 처음 인텍스(첫 세팅값)
	pointindex=_ptindex;
	//애니메이션 좌표 저장 값들 이동 좌표 저장되어 있음
	clirclepoint=_cliclep;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//툴팁 아이디
	uToolID=_Tooltip;
	// 초기화
	backWinPos.SetPoint(0,0);
	SkinSize.SetSize(0,0);
	//다이얼로그 애니메이션 첫 좌표
	WinPos=_cliclep->GetPoint(_ptindex);
	DlgRepository=_DlgRepository;
	//마스크 값
	rgn = DlgRepository->GethRen(_rgn);
	//스킨 값
	Skin = DlgRepository->GetSkin(_skin);
}
void CMySubDialog::SetMaskDraw(float et)
{
	if(bAnimaiton)
	{
		framspeed-=et;
		if(framspeed<0.f)
		{
			if(rgn.size())
			{
				int backloop=loopcount;
				loopcount++;
				int sz = rgn.size();
				if(loopcount>=(int)rgn.size())
				{
					loopcount=rgn.size()-1; bAnimaiton=FALSE;
				}
				if(backloop!=loopcount)
				{
					WinPos=clirclepoint->GetPoint(pointindex);
					CSize skinsize;
					Skin[loopcount].GetSize(skinsize);
					HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
					CombineRgn(hBaseRgn, rgn[loopcount], 0, RGN_COPY);
					SetWindowRgn(hBaseRgn,true);
					DeleteObject(hBaseRgn);
					MoveWindow(WinPos.x-(skinsize.cx/2),WinPos.y-(skinsize.cy/2),skinsize.cx, skinsize.cy);
				}
			}
			framspeed=framset+framspeed;
		}
	}
}
void CMySubDialog::SetAnimation(BOOL bAllani)
{
	bAnimaiton = TRUE; loopcount=-1;
}
// WM_PAINT메세지 핸들러

void CMySubDialog::DoPaint(CDCHandle dc)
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

void CMySubDialog::Draw()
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
BOOL CMySubDialog::OnEraseBkgnd(CDCHandle dc)
{
	Draw();
	return FALSE;
}
void CMySubDialog::OnLButtonDown(UINT nFlags, CPoint point)
{
	switch(LinkType)
	{
	case GDEFINE_DLGMEMBER: _SUBMANAGER->CallSubDlg(LinkDlg);
		break;
	case GDEFINE_URLLINK: _COMSHELL::ShellUrl(m_hWnd,LinkUrlExe,SW_SHOWNORMAL);
		break;
	case GDEFINE_EXEACTIVE: _COMSHELL::ShellExe(m_hWnd,LinkUrlExe,SW_SHOW);
		break;
	}
	
}