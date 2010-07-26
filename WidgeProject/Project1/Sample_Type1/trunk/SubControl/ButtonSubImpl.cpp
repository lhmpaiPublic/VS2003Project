
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
LRESULT CButtonImpl::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
{
	static HCURSOR hcur = LoadCursor ( NULL, IDC_SIZEALL );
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
void CButtonImpl::init()
{
	CPoint point = CPoint(15, 15);
	m_bTracking=FALSE;m_bHover=FALSE;
	HRGN hRgn = CreateRectRgn(0, 0, 92, 31);
	m_hRgn = CreateRectRgn(0, 0, 31, 31);
	CRect box(0, 0, 0, 0);
	if (m_hRgn != 0) 
		CombineRgn(m_hRgn, hRgn, 0, RGN_COPY);
	DeleteObject(hRgn);
	GetRgnBox(m_hRgn, &box);
	OffsetRgn(m_hRgn, -box.left, -box.top);
	GetRgnBox(m_hRgn, &box);

	// update position of region center for caption output
	m_CenterPoint = CPoint(box.left + box.Width() /2 , box.top + box.Height() /2);
	box.OffsetRect(point);

	//_CONGDI::ImageLoadRgn(m_hWnd,_Module.GetResourceInstance(),IDR_BUTTONMK1,"BUTTONMK",rgn);
	_CONGDI::ImageLoadButton(m_hWnd,_Module.GetResourceInstance(),IDR_BUTTON1,"BUTTON",butbit);
}
void CButtonImpl::DrawItem(LPDRAWITEMSTRUCT lpdis)
{
	//SetWindowRgn(rgn.hRgn,TRUE);			// Construct your buttons region. This wont reflect in your view. But you can sense it by clicking the region area.
	CDC dc = lpdis->hDC;
	dc.SaveDC();

	butbit[0].CreateCompatibleBitmap();
	CBitmapHandle;
	HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
	GetWindowRgn(hRgn);
	CRect rect;
	GetClientRect(rect);
	// fill rect a with transparent color and fill rgn
	HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 0));
	dc.FillSolidRect(&rect, RGB(0, 0, 0));
	FillRgn(dc.m_hDC, hRgn, hBrush);
	DeleteObject(hBrush);

	CString title;
	GetWindowText( title );
	DrawWhiteText(&dc,&rect,title);
	title.ReleaseBuffer();

	FrameRgn3D(dc.m_hDC,hRgn);
	DeleteObject(hRgn);
}
void CButtonImpl::OnMouseHover(WPARAM wParam, CPoint ptPos)
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	mgnum=1;
	Invalidate();
	_SFILE::logfile(_T("마우스후버"));
}

void CButtonImpl::OnMouseLeave()
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	mgnum=0;
	Invalidate();
	_SFILE::logfile(_T("마우스레벨"));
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
		_SFILE::logfile(_T("마우스버튼"));
	}
}
void CButtonImpl::DrawButton(CDC * pDC, UINT state)
{
	// create memory DC
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);
	CBitmap pOldBitmap;

	// get region
	//	HRGN hRgn = CreateRectRgn(0, 0, 0, 0);
	//	GetWindowRgn(hRgn);

	// select bitmap to paint depending upon button state
	if (state & ODS_DISABLED)
		_SFILE::logfile("Disabled");
	//pOldBitmap = pMemDC -> SelectObject(m_pDisabled);
	else {
		if (state & ODS_SELECTED)
			mgnum=2;
	}	
	SIZE bmSize;
	butbit[mgnum].GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(butbit[mgnum]);
	// paint using region for clipping
	//	::SelectClipRgn(pDC ->m_hDC, hRgn);
	pDC -> TransparentBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,bmSize.cx, bmSize.cy,RGB(100,100,100));
	//	::SelectClipRgn(pDC -> m_hDC, NULL);
	// clean up
	//	DeleteObject(hRgn);
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;
}
/*
void CButtonImpl::DrawWhiteText(CDC* pDC, CRect* pRect, CString& text )
{
CFont font;
int nHeight = 12;

font.CreateFont (nHeight, 0, 0, 0, FW_BOLD,
FALSE, 0, 0, DEFAULT_CHARSET, OUT_CHARACTER_PRECIS,
CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH |
FF_DONTCARE, "굴림체");

pDC->SetBkMode(TRANSPARENT);
pDC->SetTextColor(RGB (0, 0, 0));

HFONT hOldFont  = pDC->SelectFont (font);
pDC->DrawText (text, -1, pRect, DT_SINGLELINE | DT_CENTER |
DT_VCENTER);

pDC->SelectFont (hOldFont);
}*/
void CButtonImpl::DrawWhiteText(CDC* pDC, CRect* pRect, CString& text )
{
	CPoint p=CPoint((pRect->right-pRect->left)/2-10,(pRect->bottom-pRect->top)/2);
	CFont font;
	int nHeight = 12;

	font.CreateFont (nHeight, 0, 0, 0, FW_BOLD,
		FALSE, 0, 0, DEFAULT_CHARSET, OUT_CHARACTER_PRECIS,
		CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH |
		FF_DONTCARE, "굴림체");

	pDC->SetBkMode(TRANSPARENT);
	//pDC->SetTextColor(RGB (0, 0, 0));

	HFONT hOldFont  = pDC->SelectFont (font);
	//pDC->DrawText (text, -1, pRect, DT_SINGLELINE | DT_CENTER |
	//DT_VCENTER);
	pDC->SetTextColor( GetSysColor(COLOR_3DFACE));
	//pDC->DrawText ()
	pDC->TextOut( p.x + 5, p.y + 5, text, text.GetLength());
	pDC->SetTextColor( GetSysColor(COLOR_3DSHADOW));
	pDC->TextOut( p.x, p.y, text, text.GetLength());

	pDC->SelectFont (hOldFont);
	font.DeleteObject();
}
void CButtonImpl::FrameRgn3D(HDC hDC, const HRGN hRgn)
{
	// we need two differenr regions to keep base region and border region
	HBRUSH hBrush;
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);

	COLORREF ltOuter, ltInner, rbOuter, rbInner;	// colors of inner and outer shadow for top-left and right-bottom corners

	// decide on color scheme
	ltOuter = GetSysColor(COLOR_3DLIGHT);
	ltInner = GetSysColor(COLOR_3DHILIGHT);
	rbOuter = GetSysColor(COLOR_3DDKSHADOW);
	rbInner = GetSysColor(COLOR_3DSHADOW);


	// offset highlight and shadow regions
	// substract them from the base region 

	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, 2, 2);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	hBrush = CreateSolidBrush(ltInner);
	FillRgn(hDC, hBaseRgn, hBrush);
	DeleteObject(hBrush);

	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, -2, -2);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	hBrush = CreateSolidBrush(rbInner);
	FillRgn(hDC, hBaseRgn, hBrush);
	DeleteObject(hBrush);

	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, 1, 1);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	hBrush = CreateSolidBrush(ltOuter);
	FillRgn(hDC, hBaseRgn, hBrush);
	DeleteObject(hBrush);

	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, -1, -1);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	hBrush = CreateSolidBrush(rbOuter);
	FillRgn(hDC, hBaseRgn, hBrush);
	DeleteObject(hBrush);

	// clean up regions
	DeleteObject(hBaseRgn);
}