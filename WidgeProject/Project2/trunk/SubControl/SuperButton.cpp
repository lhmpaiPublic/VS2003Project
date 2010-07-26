
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
LRESULT CSuperButton::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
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

BOOL CSuperButton::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CSuperButton, CButton>::SubclassWindow(hWnd);
	return bRet;
}
void CSuperButton::init(ButRepoInterface* _ButRepository,UINT Skin, UINT Mask, UINT _cap, UINT _cursor, UINT _Tooltip)
{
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
	fontcolor=0;

	//버튼이미지 저장소 포인터
	ButRepository=_ButRepository;
	//스킨 이미지 아이디
	uSkinID=Skin;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//툴팁 아이디
	uToolID=_Tooltip;
	//캡션 스트링
	caption.LoadString(_RESMODULE,_cap);
	m_bTracking=FALSE;m_bHover=FALSE;
	//마스크 로딩
	m_hRgn = CreateRectRgn(0, 0, 31, 31);
	if (m_hRgn != 0) 
		CombineRgn(m_hRgn, ButRepository->GethRen(Mask), 0, RGN_COPY);
	//Rgn 영역
	CPoint point = CPoint(0, 0);
	CRect box(0, 0, 0, 0);
	GetRgnBox(m_hRgn, &box);
	rgnbox=box;
	OffsetRgn(m_hRgn, -box.left, -box.top);
	GetRgnBox(m_hRgn, &box);
	box.OffsetRect(point);
}
void CSuperButton::DrawItem(LPDRAWITEMSTRUCT lpdis)
{
	CDC dc = lpdis->hDC;
	dc.SaveDC();
	if(bNeedImage)
	{
		CRect rect;
		GetClientRect(&rect);
		DrawImageSetting(&dc,&rect);
		bNeedImage=FALSE;
	}
	DrawButton(&dc,lpdis->itemState);
}

void CSuperButton::OnMouseHover(WPARAM wParam, CPoint ptPos)
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}

void CSuperButton::OnMouseLeave()
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}
void CSuperButton::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!m_bTracking)
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE|TME_HOVER;
		tme.dwHoverTime = 1;
		m_bTracking = _TrackMouseEvent(&tme);
	}
}
void CSuperButton::DrawButton(CDC * pDC, UINT state)
{
	if(mybutbit.size()!=BUT_MAXNUM)
		return;
	if (state & ODS_DISABLED)
	{
		mgnum=3;
	}
	else 
	{
		if (state & ODS_SELECTED)
		{
			mgnum=2;
		}
		else
		{
			if (m_bHover)
				mgnum=1;
			else 
				mgnum=0;
		}	
	}
	// create memory DC
	pDC->SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);
	CBitmap pOldBitmap;

	// get region
	HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
	GetWindowRgn(hRgn);

	SIZE bmSize;
	mybutbit[mgnum].GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(mybutbit[mgnum]);

	// paint using region for clipping
	::SelectClipRgn(pDC ->m_hDC, hRgn);
	pDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	::SelectClipRgn(pDC -> m_hDC, NULL);
	// clean up
	DeleteObject(hRgn);
	pMemDC -> SelectBitmap(pOldBitmap);
	SAFEDELETE(pMemDC);
}
void CSuperButton::MakeButtonImage(CDC * pDC,const CBitmapHandle butimg,const CBitmapHandle butbackimg, HRGN hRgn)
{
	CDC * pMemDC = new CDC;
	HDC hdc = GetDC();
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);

	CBitmap pOldBitmap;
	SIZE bmSize;
	butimg.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(butimg);

	//최종 버튼 이미지 만들기
	::SelectClipRgn(pDC ->m_hDC, hRgn);
	pDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	::SelectClipRgn(pDC -> m_hDC, NULL);
	//비트맵으로 만들기 위해서 돌려야 함
	pMemDC -> SelectBitmap(pOldBitmap);

	//입체 색 넣기
	pOldBitmap = pMemDC -> SelectBitmap(butbackimg);
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, -2, -4);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	::SelectClipRgn(pDC ->m_hDC, hBaseRgn);
	pDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	::SelectClipRgn(pDC -> m_hDC, NULL);
	DeleteObject(hBaseRgn);
	pMemDC -> SelectBitmap(pOldBitmap);
	SAFEDELETE(pMemDC);

	//텍스트 쓰기
	CRect rgnRect;
	GetRgnBox(hRgn, &rgnRect);
	CString title;
	GetWindowText( title );
	DrawWhiteText(pDC,&rgnRect,title);
	title.ReleaseBuffer();

}
BOOL CSuperButton::DrawImageSetting(CDC* pDC, CRect* pRect)
{
	vecbmBut butbit;
	butbit=ButRepository->GetSkin(uSkinID);
	if(butbit.size())
	{
		CRect rect;
		GetClientRect(&rect);
		BITMAPINFOHEADER Header32Bit;
		::memset(&Header32Bit, 0, sizeof(Header32Bit));
		Header32Bit.biSize   = sizeof(BITMAPINFOHEADER);
		Header32Bit.biWidth   = rect.Width();
		Header32Bit.biHeight  = rect.Height();
		Header32Bit.biPlanes  = 1;
		Header32Bit.biBitCount  = 32;
		Header32Bit.biCompression = BI_RGB;

		HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
		GetWindowRgn(hRgn);
		CDC * pMemDC = new CDC;
		pMemDC -> CreateCompatibleDC(pDC->m_hDC);
		//
		butClear();
		for(int butset = 0; butset<BUT_MAXNUM; butset++)
		{
			CBitmapHandle hBt;
			CBitmap pOldBitmap;
			void *pBmpBits = NULL;
			if(hBt.CreateDIBSection(pMemDC->m_hDC,(BITMAPINFO*)&Header32Bit,DIB_RGB_COLORS,&pBmpBits,NULL,0))
			{
				pOldBitmap = pMemDC -> SelectBitmap(hBt);
				MakeButtonImage(pMemDC,butbit[butset],butbit[(int)butbit.size()-1],hRgn);
			}
			pMemDC -> SelectBitmap(pOldBitmap);
			mybutbit.push_back(hBt);
			int sz = mybutbit.size();
		}
		DeleteObject(hRgn);
		SAFEDELETE(pMemDC);
	}
	return FALSE;
}
void CSuperButton::SetSuperButFont(LOGFONT* _fontinfo,COLORREF* _fontcolor)
{
	BOOL b=FALSE;
	if(_fontinfo)
	{
		fontinfo.lfHeight   = _fontinfo->lfHeight;
		fontinfo.lfWeight   = _fontinfo->lfWeight;
		fontinfo.lfEscapement  = _fontinfo->lfEscapement;
		fontinfo.lfOrientation  = _fontinfo->lfOrientation ;
		fontinfo.lfWeight   = _fontinfo->lfWeight;
		fontinfo.lfItalic   = _fontinfo->lfItalic;
		fontinfo.lfUnderline  = _fontinfo->lfUnderline;
		fontinfo.lfStrikeOut  = _fontinfo->lfStrikeOut;
		fontinfo.lfCharSet   = _fontinfo->lfCharSet;
		fontinfo.lfOutPrecision = _fontinfo->lfOutPrecision;
		fontinfo.lfClipPrecision = _fontinfo->lfClipPrecision;
		fontinfo.lfQuality   = _fontinfo->lfQuality;
		fontinfo.lfPitchAndFamily = _fontinfo->lfPitchAndFamily;
		strcpy(fontinfo.lfFaceName, _fontinfo->lfFaceName);
		b=TRUE;
	}
	if(_fontcolor)
	{
		fontcolor=*_fontcolor;
		b=TRUE;
	}
	if(b)
		bNeedImage=TRUE;
}
void CSuperButton::DrawWhiteText(CDC* pDC, CRect* pRect, CString& text )
{
	CFont font;
	font.CreateFontIndirect(&fontinfo);
	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(fontcolor);
	HFONT hOldFont  = pDC->SelectFont (font);
	CRect textrc(pRect->left+30,pRect->top,pRect->right,pRect->bottom);
	pDC->DrawText (text, -1, textrc, DT_SINGLELINE | DT_LEFT |	DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}

BOOL CSuperButton::HitTest(CPoint point)
{
	BOOL result = false;
	// Obtain handle to window region.
	HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
	GetWindowRgn(hRgn);
	CRect rgnRect;
	GetRgnBox(hRgn, &rgnRect);
	result = PtInRect(&rgnRect, point) && PtInRegion(hRgn, point.x, point.y);
	// Clean up and exit.
	DeleteObject(hRgn);
	return result;
}
BOOL CSuperButton::PreTranslateMessage(MSG* pMsg)
{
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CWindow::IsDialogMessage(pMsg);
}

HWND CSuperButton::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	return CWindowImpl<CSuperButton, CButton>::UnsubclassWindow(bForce);
}

#define  BUTTONTOOLTIP_MAXWIDTH   90
void CSuperButton::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		m_ToolTip.Create(m_hWnd,NULL,NULL,TTS_BALLOON|WS_POPUP|WS_EX_TOOLWINDOW);
		m_ToolTip.SetMaxTipWidth(BUTTONTOOLTIP_MAXWIDTH);
		m_ToolTip.Activate(FALSE);
	}
}
void CSuperButton::ActivateTooltip(BOOL bActivate)
{
	if (m_ToolTip.GetToolCount() == 0) return;
	m_ToolTip.Activate(bActivate);
} 
// Set the tooltip with a CString
void CSuperButton::SetToolTipText( BOOL bActivate)
{
	CString spText;
	spText.LoadString(_RESMODULE,uToolID);
	if (spText.GetLength()==0) return;
	InitToolTip();
	if (m_ToolTip.GetToolCount() == 0)
	{
		HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
		GetWindowRgn(hRgn);
		CRect rgnRect;
		GetRgnBox(hRgn, &rgnRect);
		m_ToolTip.AddTool(m_hWnd, (LPCTSTR)spText, rgnRect, 1);
	}
	m_ToolTip.UpdateTipText((LPCTSTR)spText, m_hWnd, 1);
	m_ToolTip.Activate(bActivate);
}
int CSuperButton::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	ModifyStyle(0, BS_OWNERDRAW | BS_PUSHBUTTON);	
	SetWindowRgn(m_hRgn, true);
	SetWindowPos(NULL, 0,0, rgnbox.Width(),rgnbox.Height(),SWP_NOMOVE|SWP_NOOWNERZORDER);
	//프리트랜스 메시지
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	//툴팁 텍스트 세팅
	SetToolTipText(TRUE);
	if(caption.GetLength())
		SetWindowText(caption);
	return 0;
}
BOOL CSuperButton::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
LRESULT CSuperButton::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	//버튼 미리 만들어 둔 이미지 삭제
	butClear();
	return 0;
}
void CSuperButton::butClear()
{
	for (int but=0; but<(int)mybutbit.size(); but++)
	{
		DeleteObject(mybutbit[but]);
	}
	mybutbit.clear();
}