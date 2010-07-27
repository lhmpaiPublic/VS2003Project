#include "stdafx.h"
#include "LBListBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CLBListItem::CLBListItem()
{
}

CLBListItem::~CLBListItem()
{
}

CLBListBox::CLBListBox()
{
	m_SelHeight = 32;
	m_bGrid = FALSE;
	m_nOldSel = m_nCurSel= -1;

	m_colBack = RGB(255,255,255);	// Default Background
	m_colText = RGB(0,0,0);
	m_colSel  = RGB(0,0,255);

	m_IconList.Create(32, 32, ILC_COLOR24|ILC_MASK, 1, 0);
}

CLBListBox::~CLBListBox()
{
	POSITION pos = m_Item.GetHeadPosition();
	while(pos)
	{
		CLBListItem * pItem = (CLBListItem *)m_Item.GetNext(pos);
		delete pItem;
	}

	m_Item.RemoveAll();
}

BEGIN_MESSAGE_MAP(CLBListBox, CListBox)
	//{{AFX_MSG_MAP(CLBListBox)
	ON_CONTROL_REFLECT(LBN_SELCHANGE, OnSelchange)
	ON_WM_MOUSEMOVE()
	ON_WM_CREATE()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

void CLBListBox::InitList(COLORREF colBack, COLORREF colText, COLORREF colSelBack, int x, int y)
{
	m_SelHeight = y + 8;
	m_colBack = colBack;
	m_colText = colText;
	m_colSel = colSelBack;
	if(x != 32) 
	{
		m_IconList.DeleteImageList();
		m_IconList.Create(x, y, ILC_COLOR24|ILC_MASK, 1, 0);
	}
}

void CLBListBox::AddIcon(UINT nIcon)
{
	HICON d=AfxGetApp()->LoadIcon(nIcon);
	m_IconList.Add(d);	
}
void CLBListBox::AddIcon(HINSTANCE hDLL, UINT nIcon)
{
	HICON d = LoadIcon(hDLL,MAKEINTRESOURCE(nIcon));
	m_IconList.Add(d);	
}

void CLBListBox::SetGrid(BOOL bGrid)
{
	m_bGrid = bGrid;
}

int CLBListBox::AddString(CString strText, int nIcon)
{
	int nIndex = CListBox::AddString(strText);

	CLBListItem * pItem = new CLBListItem();
	lstrcpy(pItem->m_szString, strText);
	pItem->nImageIndex = nIcon;
	m_Item.AddTail(pItem);

	CListBox::SetItemDataPtr(nIndex, pItem);
	SetItemHeight(nIndex, m_SelHeight);
	return nIndex;
}

int CLBListBox::DeleteString(UINT nIndex)
{
	if(LB_ERR == nIndex) return -1;
	CLBListItem * pItem = (CLBListItem *)CListBox::GetItemDataPtr(nIndex);
	POSITION pos = m_Item.Find(pItem);
	if(pos)
	{
		delete pItem;
		m_Item.RemoveAt(pos);
	}	
	return CListBox::DeleteString(nIndex);
}

void CLBListBox::ChangeIcon(UINT nIndex, int nIcon)
{
	if(LB_ERR == nIndex) return;
	if(nIcon < m_IconList.GetImageCount())
	{
		CLBListItem * pItem = (CLBListItem *)CListBox::GetItemDataPtr(nIndex);
		pItem->nImageIndex = nIcon;
		
		CRect rect;					
		GetItemRect(nIndex, rect);
		InvalidateRect(rect,TRUE);
	}
}

void CLBListBox::ChangeString(UINT nIndex, CString strText)
{
	if(LB_ERR == nIndex) return;	
	CLBListItem * pItem = (CLBListItem *)CListBox::GetItemDataPtr(nIndex);
	lstrcpy(pItem->m_szString, strText);

	CRect rect;					
	GetItemRect(nIndex, rect);
	InvalidateRect(rect,TRUE);
}

void CLBListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	
	RECT rcText = lpDrawItemStruct->rcItem;
	rcText.left += m_SelHeight;

	POINT pt;
	pt.x = lpDrawItemStruct->rcItem.left + 2;
	pt.y = lpDrawItemStruct->rcItem.top + 2;

	pDC->SetBkMode(TRANSPARENT);
	
	CLBListItem * pItem = (CLBListItem *)CListBox::GetItemDataPtr(lpDrawItemStruct->itemID);
	if(NULL == pItem) return;

	// Draw All Items OR Item Deselected 
	if ((lpDrawItemStruct->itemAction & ODA_DRAWENTIRE) ||
	    ((!(lpDrawItemStruct->itemState & ODS_SELECTED) && (lpDrawItemStruct->itemAction & ODA_SELECT)))
	   )
	{    
		pDC->FillSolidRect(&lpDrawItemStruct->rcItem, m_colBack); 
		if(m_bGrid) pDC->DrawEdge(&lpDrawItemStruct->rcItem,EDGE_SUNKEN,BF_BOTTOM);
		
		m_IconList.Draw(pDC, pItem->nImageIndex, pt, ILD_NORMAL);

		pDC->SetTextColor(RGB(0,0,0));			         // unselected text color
		pDC->DrawText(pItem->m_szString, lstrlen(pItem->m_szString),
					  &rcText, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
	}

	// Draw Selected Item
	if ((lpDrawItemStruct->itemState & ODS_SELECTED) &&
		(lpDrawItemStruct->itemAction & (ODA_SELECT | ODA_DRAWENTIRE)))
	{	
		CPen Pen(PS_SOLID,1,RGB(0,0,0));				 
		CPen * pOldPen = pDC->SelectObject(&Pen);
		pDC->Rectangle(&lpDrawItemStruct->rcItem);
		pDC->SelectObject(pOldPen);

		pDC->FillSolidRect(&lpDrawItemStruct->rcItem, m_colSel);   

		m_IconList.Draw(pDC, pItem->nImageIndex, pt, ILD_NORMAL);

		pDC->SetTextColor(m_colText);			        // selected text color
		
		m_pOldFont = pDC->SelectObject(&m_FontBold);
		pDC->DrawText(pItem->m_szString, lstrlen(pItem->m_szString),
					  &rcText, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
		pDC->SelectObject(m_pOldFont);
	}
}

int CLBListBox::VKeyToItem(UINT nKey, UINT nIndex) 
{
	// TODO: Add your code to handle a particular virtual key
	// return -1 = default action
	// return -2 = no further action
	// return index = perform default action for keystroke on
	//                item specified by index

	if((nKey == VK_UP) && (nIndex > 0)) 
		m_nCurSel = nIndex-1;
	
	// On key down, move the caret down one item.
	else if((nKey == VK_DOWN) && ((nIndex+1) < (UINT)GetCount())) 
		m_nCurSel = nIndex+1;

	return -1;
}

void CLBListBox::PreSubclassWindow() 
{
	/*CFont * pFont = GetDC()->GetCurrentFont();
	LOGFONT logFont;
	pFont->GetLogFont(&logFont);
	m_FontNormal.CreateFontIndirect(&logFont);
	logFont.lfWeight = FW_BOLD;
	m_FontBold.CreateFontIndirect(&logFont);*/
	
	CListBox::PreSubclassWindow();
}

void CLBListBox::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	int height;
	CRect itemrt;

	GetItemRect(0, itemrt);
	height = itemrt.bottom;

	if(point.x >= 0 && point.x <= itemrt.right && point.y >= itemrt.top && point.y <= height)
	{
		if(0 != GetCurSel())
		{
			SetCurSel(0);
		}
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height && point.y <= height*2)
	{
		if(1 != GetCurSel())
		{
			SetCurSel(1);
		}
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*2 && point.y <= height*3)
	{
		if(2 != GetCurSel())
		{
			SetCurSel(2);
		}
		
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*3 && point.y <= height*4)
	{
		if(3 != GetCurSel())
		{
			SetCurSel(3);
		}
		
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*4 && point.y <= height*5)
	{
		if(4 != GetCurSel())
		{
			SetCurSel(4);
		}
		
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*5 && point.y <= height*6)
	{
		if(5 != GetCurSel())
		{
			SetCurSel(5);
		}
		
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*6 && point.y <= height*7)
	{
		if(6 != GetCurSel())
		{
			SetCurSel(6);
		}
	}
	else if(point.x >= 0 && point.x <= itemrt.right && point.y >= height*7 && point.y <= height*8)
	{
		if(7 != GetCurSel())
		{
			SetCurSel(7);
		}
	}
	CListBox::OnMouseMove(nFlags, point);
}

int CLBListBox::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CListBox::OnCreate(lpCreateStruct) == -1)
		return -1;	
	// TODO: Add your specialized creation code here
	
	return 0;
}

void CLBListBox::OnSelchange() 
{
	m_nCurSel = CListBox::GetCurSel();

	if(m_nOldSel != m_nCurSel && m_nCurSel != LB_ERR)
	{		
		m_nOldSel = m_nCurSel;

		GetParent()->SendMessage(WM_LIST_SELCHANGE, m_nCurSel, 0);
	}
}

void CLBListBox::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	m_nCurSel = CListBox::GetCurSel();

	if(m_nOldSel == m_nCurSel)
	{		
		//m_nOldSel = m_nCurSel;

		GetParent()->SendMessage(WM_LIST_SELCHANGE, m_nCurSel, 0);
		//ShowWindow(SW_HIDE);
	}
	
	CListBox::OnLButtonUp(nFlags, point);
}

HBRUSH CLBListBox::CtlColor(CDC* pDC, UINT nCtlColor) 
{
	// TODO: Change any attributes of the DC here
	m_bkBrush = (HBRUSH)::GetSysColorBrush(COLOR_WINDOW);
	pDC->SetBkColor(LISTBOX_BACK_COLOR);
    pDC->SetTextColor(LISTBOX_TEXT_COLOR);
    // TODO: Return a non-NULL brush if the parent's handler should not be called
    //return NULL;
    return (HBRUSH)m_bkBrush;
}
void CLBListBox::SetLBListFont(CHAR* lfFaceName, LONG lfHeight,  LONG lfWidth) 
{
	CFont * pFont = GetDC()->GetCurrentFont();
	LOGFONT logFont;
	pFont->GetLogFont(&logFont);
	strcpy(logFont.lfFaceName,lfFaceName);
	logFont.lfWidth=lfWidth;
	logFont.lfHeight=lfHeight;
	m_FontNormal.CreateFontIndirect(&logFont);
	SetFont(&m_FontNormal);

	logFont.lfWeight = FW_BOLD;
	m_FontBold.CreateFontIndirect(&logFont);
}