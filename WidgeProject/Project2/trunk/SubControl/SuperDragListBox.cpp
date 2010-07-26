
#include "stdAfx.h"
//--------------------------------------------------------------
//|
//|버튼 멤버 함수
//|
//---------------------------------------------------------------
LRESULT CSuperDrageListBox::OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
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
void CSuperDrageListBox::init(ButRepoInterface* _ButRepository,UINT Skin, UINT _cursor,UINT _uToolID)
{
	if(!_SFILE::CreateReadFile("ListFontColor.txt",fontset))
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
		fontcolor=255;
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
	//툴팁 ID 저장
	uToolID = _uToolID;
	//버튼이미지 저장소 포인터
	ButRepository=_ButRepository;
	//스킨 이미지 아이디
	uSkinID=Skin;
	myListbit=ButRepository->GetSkin(uSkinID);
	SIZE bmSize;
	myListbit[0].GetSize(bmSize);
	uitemHeight =bmSize.cy;
	//커서 이미지 아이디
	uCursorID=_cursor;
}
CString CSuperDrageListBox::MakeFontString()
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
CString CSuperDrageListBox::SetListFont()
{
	TCHAR str[MAX_PATH];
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

	fontset[0]=MakeFontString();
	return str;
}
void CSuperDrageListBox::FontinfoSave()
{
	_SFILE::CreateWriteFile("ListFontColor.txt",fontset);
}
void CSuperDrageListBox::OnMouseHover(WPARAM wParam, CPoint ptPos)
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	ActivateTooltip(TRUE);
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}

void CSuperDrageListBox::OnMouseLeave()
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	SelectItemID=LB_ERR;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}
void CSuperDrageListBox::OnMouseMove(UINT nFlags, CPoint point) 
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
	if(SelectItemID!=LB_ERR)
	{
		RECT sRect;
		GetItemRect(SelectItemID, &sRect);
		if(point.x >= sRect.left && point.x <= sRect.right && point.y >= sRect.top && point.y <= sRect.bottom)
		{
		}
		else
		{
			RECT itemrt;
			int nCount=GetCount();
			for(int i = 0; i < nCount; i++)
			{
				GetItemRect(i, &itemrt);
				if(point.x >= itemrt.left && point.x <= itemrt.right && point.y >= itemrt.top && point.y <= itemrt.bottom)
				{
					SelectItemID=i; 	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
				}
			}
		}
	}
	else
	{
		RECT itemrt;
		int nCount=GetCount();
		for(int i = 0; i < nCount; i++)
		{
			GetItemRect(i, &itemrt);
			if(point.x >= itemrt.left && point.x <= itemrt.right && point.y >= itemrt.top && point.y <= itemrt.bottom)
			{
				SelectItemID=i; RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
			}
		}
	}
}

int CSuperDrageListBox::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	return 0;
}
BOOL CSuperDrageListBox::SubclassWindow(HWND hWnd)
{
	ATLASSERT(::IsWindow(hWnd));
	BOOL bRet = CWindowImpl<CSuperDrageListBox, CDragListBox>::SubclassWindow(hWnd);
	//프리트랜스 메시지
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	//툴팁 텍스트 세팅
	SetToolTipText(TRUE);
	return bRet;
}
void CSuperDrageListBox::MeasureItem(LPMEASUREITEMSTRUCT lpmis)
{
	lpmis->itemHeight = uitemHeight; 
}
void CSuperDrageListBox::DrawItem(LPDRAWITEMSTRUCT lpdis)
{ 
	CDCHandle dc = lpdis->hDC;
	dc.SaveDC();
	CRect rect = lpdis->rcItem;
	if (lpdis->itemID != (UINT) -1)
	{
		TCHAR sz[128] = {0};
		CListBox::GetText(lpdis->itemID,sz);
		DrawList(&dc,lpdis->itemState,rect,lpdis->itemID);
		DrawWhiteText(&dc,&rect,sz);
	}
	SetMsgHandled(FALSE);
}
#define  LISTBOXITEMOFFSET 5
#define  LISTBOXBOTTOMOFFSET 30
void CSuperDrageListBox::DrawList(CDCHandle* pDC, UINT state,CRect rect,UINT _Itemid)
{
	if(myListbit.size()!=BUT_MAXNUM)
		return;
	int mgnum=0;

	if (state & ODS_SELECTED)
	{
		mgnum=2; 
	}
	else
	{
		if(_Itemid==SelectItemID)
		{
			mgnum = 1;
		}
		else
			mgnum=0;
	}
	// create memory DC
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(pDC->m_hDC);
	CBitmap pOldBitmap;
	SIZE bmSize;
	myListbit[mgnum].GetSize(bmSize);
	SetItemHeight(_Itemid,bmSize.cy);
	pOldBitmap = pMemDC -> SelectBitmap(myListbit[mgnum]);
	pDC -> BitBlt(rect.left,rect.top,rect.Width(), rect.Height(),pMemDC->m_hDC,0,0,SRCCOPY);
	pMemDC -> SelectBitmap(pOldBitmap);
	SAFEDELETE(pMemDC);
	SetPos(bmSize);
}
void CSuperDrageListBox::SetPos(CSize _size)
{
	int xpos = parentsize.cx/2-_size.cx/2;
	int ypos = parentsize.cy - (_size.cy*curitem)-LISTBOXBOTTOMOFFSET;
	SetWindowPos(NULL,xpos,ypos, _size.cx+LISTBOXITEMOFFSET,(_size.cy*curitem)+LISTBOXITEMOFFSET,/*SWP_NOMOVE|*/SWP_NOOWNERZORDER);
}
void CSuperDrageListBox::DrawWhiteText(CDCHandle* pDC, CRect* pRect, CString text )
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
BOOL CSuperDrageListBox::OnEraseBkgnd(CDCHandle dc)
{
	return TRUE;
}
void CSuperDrageListBox::Setcurrentitem(UINT _curitem,CSize _parentsize)
{
	if(curitem>MAX_ITEMNUM)
		curitem=MAX_ITEMNUM;
	curitem=_curitem; parentsize=_parentsize;
	RedrawWindow(NULL,NULL,RDW_INVALIDATE|RDW_UPDATENOW);
}
HWND CSuperDrageListBox::UnsubclassWindow(BOOL bForce /*= FALSE*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	return CWindowImpl<CSuperDrageListBox, CDragListBox>::UnsubclassWindow(bForce);
}
#define  BUTTONTOOLTIP_MAXWIDTH   90
void CSuperDrageListBox::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		m_ToolTip.Create(m_hWnd,NULL,NULL,TTS_BALLOON|WS_POPUP|WS_EX_TOOLWINDOW);
		m_ToolTip.SetMaxTipWidth(BUTTONTOOLTIP_MAXWIDTH);
		m_ToolTip.Activate(FALSE);
	}
}
void CSuperDrageListBox::ActivateTooltip(BOOL bActivate)
{
	if (m_ToolTip.GetToolCount() == 0) return;
	m_ToolTip.Activate(bActivate);
} 
// Set the tooltip with a CString
void CSuperDrageListBox::SetToolTipText( BOOL bActivate)
{
	CString spText;
	spText.LoadString(_RESMODULE,uToolID);
	if (spText.GetLength()==0) return;
	InitToolTip();
	if (m_ToolTip.GetToolCount() == 0)
	{
		CRect rgnRect;
		GetClientRect(&rgnRect);
		m_ToolTip.AddTool(m_hWnd, (LPCTSTR)spText, rgnRect, 1);
	}
	m_ToolTip.UpdateTipText((LPCTSTR)spText, m_hWnd, 1);
	m_ToolTip.Activate(bActivate);
}
BOOL CSuperDrageListBox::PreTranslateMessage(MSG* pMsg)
{
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CWindow::IsDialogMessage(pMsg);
}