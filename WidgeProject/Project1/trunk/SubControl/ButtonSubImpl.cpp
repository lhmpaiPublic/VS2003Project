
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
LRESULT CButtonImpl::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
{
	static HCURSOR hcur = LoadCursor ( _Module.GetResourceInstance(), MAKEINTRESOURCE(IDC_HYPERLINK));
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
	CWindowImpl<CButtonImpl, CButton>::SubclassWindow(hWnd);
	SetWindowRgn(m_hRgn, true);
	SetWindowPos(NULL, 0,0, rgnbox.Width(),rgnbox.Height(),SWP_NOMOVE|SWP_NOOWNERZORDER);
	return TRUE;
}
void CButtonImpl::init(CButtonRepository* _Repository,UINT Skin, UINT Mask)
{
	Repository=_Repository;
	uSkinID=Skin;
	CPoint point = CPoint(15, 15);
	m_bTracking=FALSE;m_bHover=FALSE;
	//마스크 로딩
	m_hRgn = CreateRectRgn(0, 0, 31, 31);
	if (m_hRgn != 0) 
		CombineRgn(m_hRgn, Repository->GethRen(Mask), 0, RGN_COPY);
	//Rgn 영역
	CRect box(0, 0, 0, 0);
	GetRgnBox(m_hRgn, &box);
	rgnbox=box;
	OffsetRgn(m_hRgn, -box.left, -box.top);
	GetRgnBox(m_hRgn, &box);

	// update position of region center for caption output
	m_CenterPoint = CPoint(box.left + box.Width() /2 , box.top + box.Height() /2);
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
	RedrawWindow();
}

void CButtonImpl::OnMouseLeave()
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	RedrawWindow();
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
	if(mybutbit.size()!=3)
		return;
	if (state & ODS_DISABLED)
	{
		mgnum=0;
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
	delete pMemDC;
}
void CButtonImpl::MakeButtonImage(CDC * pDC,CBitmapHandle butimg,CBitmapHandle butbackimg, HRGN hRgn)
{
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);

	CBitmap pOldBitmap;
	SIZE bmSize;
	butimg.GetSize(bmSize);
	pOldBitmap = pMemDC -> SelectBitmap(butimg);

	//입체 색 넣기
	CDC * pOfDC = new CDC;
	pOfDC -> CreateCompatibleDC(pMemDC->m_hDC);
	CBitmap pOldOfBitmap;
	pOldOfBitmap = pOfDC -> SelectBitmap(butbackimg);
	HRGN hBaseRgn = CreateRectRgn(0, 0, 0, 0);
	CombineRgn(hBaseRgn, hRgn, 0, RGN_COPY);
	OffsetRgn(hBaseRgn, -2, -4);
	CombineRgn(hBaseRgn, hRgn, hBaseRgn, RGN_DIFF);
	::SelectClipRgn(pMemDC ->m_hDC, hBaseRgn);
	pMemDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pOfDC->m_hDC,0,0,SRCCOPY);
	::SelectClipRgn(pMemDC -> m_hDC, NULL);
	pOfDC -> SelectBitmap(pOldOfBitmap);
	delete pOfDC;

	//최종 버튼 이미지 만들기
	::SelectClipRgn(pDC ->m_hDC, hRgn);
	pDC -> BitBlt(0,0,bmSize.cx, bmSize.cy,pMemDC->m_hDC,0,0,SRCCOPY);
	::SelectClipRgn(pDC -> m_hDC, NULL);
	//비트맵으로 만들기 위해서 돌려야 함
	pMemDC -> SelectBitmap(pOldBitmap);
	delete pMemDC;

	//텍스트 쓰기
	CRect rgnRect;
	GetRgnBox(hRgn, &rgnRect);
	CString title;
	GetWindowText( title );
	DrawWhiteText(pDC,&rgnRect,title);
	title.ReleaseBuffer();

}
#define  MAKE_MAXBUT	3
BOOL CButtonImpl::DrawImageSetting(CDC* pDC, CRect* pRect)
{
	vecBut butbit;
	butbit=Repository->GetSkin(uSkinID);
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
		for(int butset = 0; butset<MAKE_MAXBUT; butset++)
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
		delete pMemDC;
	}
	return FALSE;
}
void CButtonImpl::DrawWhiteText(CDC* pDC, CRect* pRect, CString& text )
{
	CFont font;
	int nHeight = 12;

	font.CreateFont (nHeight, 0, 0, 0, FW_BOLD,
		FALSE, 0, 0, DEFAULT_CHARSET, OUT_CHARACTER_PRECIS,
		CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH |
		FF_DONTCARE, "굴림체");

	int nOldMode = pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB (0, 0, 0));

	HFONT hOldFont  = pDC->SelectFont (font);
	pDC->DrawText (text, -1, pRect, DT_SINGLELINE | DT_CENTER |
		DT_VCENTER);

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

	// First check if point is in region bounding rect.
	// Then check if point is in the region in adition to being in the bouding rect.
	result = PtInRect(&rgnRect, point) && PtInRegion(hRgn, point.x, point.y);

	// Clean up and exit.
	DeleteObject(hRgn);
	return result;
}