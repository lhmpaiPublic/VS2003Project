
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
LRESULT CButtonImpl::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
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
BOOL CButtonImpl::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CButtonImpl, CButton>::SubclassWindow(hWnd);
	SetWindowRgn(m_hRgn, true);
	SetWindowPos(NULL, butPoint.x,butPoint.y, rgnbox.Width(),rgnbox.Height(),SWP_NOMOVE|SWP_NOOWNERZORDER);
	//프리트랜스 메시지
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	//툴팁 텍스트 세팅
	SetToolTipText(TRUE);
	if(caption.GetLength())
		SetWindowText(caption);
	return bRet;
}
BOOL CButtonImpl::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
void CButtonImpl::init(ButRepoInterface* _ButRepository, CPoint _pos, UINT Skin, UINT Mask, UINT _cap, UINT _cursor, UINT _Tooltip)
{
	//버튼이미지 저장소 포인터
	ButRepository=_ButRepository;
	//스킨 이미지 아이디
	uSkinID=Skin;
	//커서 이미지 아이디
	uCursorID=_cursor;
	//툴팁 아이디
	uToolID=_Tooltip;
	//버튼 위치 세팅
	butPoint=_pos;
	//캡션 스트링
	caption.LoadString(_RESMODULE,_cap);
	m_bTracking=FALSE;m_bHover=FALSE;
	//마스크 로딩
	m_hRgn = CreateRectRgn(0, 0, 31, 31);
	if (m_hRgn != 0) 
		CombineRgn(m_hRgn, ButRepository->GethRen(Mask), 0, RGN_COPY);
	//Rgn 영역
	CRect box(0, 0, 0, 0);
	CPoint point = CPoint(0, 0);
	GetRgnBox(m_hRgn, &box);
	rgnbox=box;
	OffsetRgn(m_hRgn, -box.left, -box.top);
	GetRgnBox(m_hRgn, &box);
	box.OffsetRect(point);
}
void CButtonImpl::DrawItem(LPDRAWITEMSTRUCT lpdis)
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

void CButtonImpl::OnMouseHover(WPARAM wParam, CPoint ptPos)
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}

void CButtonImpl::OnMouseLeave()
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}
void CButtonImpl::OnMouseMove(UINT nFlags, CPoint point) 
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
void CButtonImpl::DrawButton(CDC * pDC, UINT state)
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
			mgnum=2;
		else
		{
			if (m_bHover)
				mgnum=1;
			else 
				mgnum=0;
		}	
	}
	// create memory DC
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
void CButtonImpl::MakeButtonImage(CDC * pDC,const CBitmapHandle butimg,const CBitmapHandle butbackimg, HRGN hRgn)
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
BOOL CButtonImpl::DrawImageSetting(CDC* pDC, CRect* pRect)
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
		}
		SAFEDELETE(pMemDC);
		DeleteObject(hRgn);
	}
	return FALSE;
}
void CButtonImpl::DrawWhiteText(CDC* pDC, CRect* pRect, CString& text )
{
	CFont font;
	int nHeight = 14;

	font.CreateFont (nHeight, 0, 0, 0, FW_BOLD,
		FALSE, 0, 0, DEFAULT_CHARSET, OUT_CHARACTER_PRECIS,
		CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH |
		FF_DONTCARE, "굴림체");

	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB (0, 0, 0));

	HFONT hOldFont  = pDC->SelectFont (font);
	pDC->DrawText (text, -1, pRect, DT_SINGLELINE | DT_CENTER |	DT_VCENTER);

	pDC->SelectFont (hOldFont);
	pDC->SetBkMode(nOldMode);
}

BOOL CButtonImpl::HitTest(CPoint point)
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
BOOL CButtonImpl::PreTranslateMessage(MSG* pMsg)
{
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CWindow::IsDialogMessage(pMsg);
}
HWND CButtonImpl::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	return CWindowImpl<CButtonImpl, CButton>::UnsubclassWindow(bForce);
}
#define  BUTTONTOOLTIP_MAXWIDTH   90
void CButtonImpl::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		m_ToolTip.Create(m_hWnd,NULL,NULL,TTS_BALLOON|WS_POPUP|WS_EX_TOOLWINDOW);
		m_ToolTip.SetMaxTipWidth(BUTTONTOOLTIP_MAXWIDTH);
		m_ToolTip.Activate(FALSE);
	}
}
void CButtonImpl::ActivateTooltip(BOOL bActivate)
{
	if (m_ToolTip.GetToolCount() == 0) return;
	m_ToolTip.Activate(bActivate);
} 
// Set the tooltip with a CString
void CButtonImpl::SetToolTipText( BOOL bActivate)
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