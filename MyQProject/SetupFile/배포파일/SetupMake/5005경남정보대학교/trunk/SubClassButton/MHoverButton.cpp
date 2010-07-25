// HoverButton.cpp : implementation file
//

#include "stdAfx.h"
#include "MHoverButton.h"
#include ".\mhoverbutton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  BUTTONTOOLTIP_MAXWIDTH   90
/////////////////////////////////////////////////////////////////////////////
// CMHoverButton

CMHoverButton::CMHoverButton()
{
	m_bHover = FALSE;
	m_bTracking = FALSE;
	binit=FALSE;
	uLink=0;
}

CMHoverButton::~CMHoverButton()
{
}
IMPLEMENT_DYNAMIC(CMHoverButton, CBitmapButton)

BEGIN_MESSAGE_MAP(CMHoverButton, CBitmapButton)
	//{{AFX_MSG_MAP(CMHoverButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	//}}AFX_MSG_MAP
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////
 //	CMHoverButton message handlers
		
void CMHoverButton::OnMouseMove(UINT nFlags, CPoint point) 
{
	//	TODO: Add your message handler code here and/or call default

	BOOL b=FALSE;
	if (!m_bTracking)
	{
		b=TRUE;
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE|TME_HOVER;
		tme.dwHoverTime = 1;
		m_bTracking = _TrackMouseEvent(&tme);
	}
	//_SFILE::logfile("%s",b?"처음":"움직임");
	CBitmapButton::OnMouseMove(nFlags, point);
}

BOOL CMHoverButton::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CButton::PreTranslateMessage(pMsg);
}

// Set the tooltip with a string resource
void CMHoverButton::SetToolTipText(int nId, BOOL bActivate)
{
	if(!CStaticGDI::hUse)
		return;
	CString sText;

	// load string resource
	sText.LoadString(CStaticGDI::hUse,nId);
	// If string resource is not empty
	if (sText.IsEmpty() == FALSE) SetToolTipText(&sText, bActivate);
}

// Set the tooltip with a CString
void CMHoverButton::SetToolTipText(CString *spText, BOOL bActivate)
{
	// We cannot accept NULL pointer
	if (spText == NULL) return;

	// Initialize ToolTip
	InitToolTip();

	// If there is no tooltip defined then add it
	if (m_ToolTip.GetToolCount() == 0)
	{
		CRect rectBtn; 
		GetClientRect(rectBtn);
		m_ToolTip.AddTool(this, (LPCTSTR)*spText, rectBtn, 1);
	}

	// Set text for tooltip
	m_ToolTip.UpdateTipText((LPCTSTR)*spText, this, 1);
	m_ToolTip.Activate(bActivate);
}

void CMHoverButton::InitToolTip()
{
	if (m_ToolTip.m_hWnd == NULL)
	{
		// Create ToolTip control
		m_ToolTip.Create(this,TTS_BALLOON|WS_POPUP|WS_EX_TOOLWINDOW);
		// Create inactive
		m_ToolTip.SetMaxTipWidth(BUTTONTOOLTIP_MAXWIDTH);
		m_ToolTip.Activate(FALSE);
	}
} // End of InitToolTip

// Activate the tooltip
void CMHoverButton::ActivateTooltip(BOOL bActivate)
{
	// If there is no tooltip then do nothing
	if (m_ToolTip.GetToolCount() == 0) return;

	// Activate tooltip
	m_ToolTip.Activate(bActivate);
} // End of EnableTooltip

BOOL bL=FALSE;
void CMHoverButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your code to draw the specified item
	
	CDC *mydc=CDC::FromHandle(lpDrawItemStruct->hDC);
	int old_mode = mydc->SetBkMode(TRANSPARENT);
	mydc->SetBkColor(RGB(255,0,0));
	if(lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		//_SFILE::logfile("누름");
		bL=TRUE;
		myImg.TransparentBlt(mydc->m_hDC, 0,0,m_ButtonSize.cx,m_ButtonSize.cy,m_ButtonSize.cx*2,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
		//myImg.Draw(mydc->m_hDC, 0,0,m_ButtonSize.cx,m_ButtonSize.cy,m_ButtonSize.cx*2,0,m_ButtonSize.cx,m_ButtonSize.cy);
		if(uLink)
			myparent->Link(uLink);
	}
	else
	{
		if(m_bHover)
		{
			//_SFILE::logfile("%s",bL?"눌렀다띰":"진입");
			bL=FALSE;
			myImg.TransparentBlt(mydc->m_hDC,0,0,m_ButtonSize.cx,m_ButtonSize.cy,m_ButtonSize.cx,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
			//myImg.Draw(mydc->m_hDC,0,0,m_ButtonSize.cx,m_ButtonSize.cy,m_ButtonSize.cx,0,m_ButtonSize.cx,m_ButtonSize.cy);
		}else
		{
			myImg.TransparentBlt(mydc->m_hDC, 0,0,m_ButtonSize.cx,m_ButtonSize.cy,0,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
			//myImg.Draw(mydc->m_hDC, 0,0,m_ButtonSize.cx,m_ButtonSize.cy,0,0,m_ButtonSize.cx,m_ButtonSize.cy);
		}	
	}
	mydc->SetBkMode(old_mode);
	ReleaseDC(mydc);
}
BOOL CMHoverButton::LoadPNG(CBaseDlg* p,UINT skin,UINT mask,UINT pos,UINT tootip,UINT link,BOOL bshow)
{
	BOOL b=FALSE;
	if(!CStaticGDI::hUse)
		return FALSE;
	if(pos)
	{
		vector<short> data;
		CString str;
		str.LoadString(CStaticGDI::hUse,pos);
		_STRING::Tokenize((LPSTR)(LPCTSTR)str, data);
		if(data.size())
		{
			if(data[0])
			{
				if(p)
				{
					myparent=p;
				}
				if(mask)
				{
					_GRAPHICGDI::ImageLoad(mask,"IMAGE",myMask);
					int WW= myMask.GetHeight();
					int YY= myMask.GetWidth();
					_GRAPHICGDI::SettingMask(m_hWnd,&myMask);
				}
				if(skin)
				{
					if(_GRAPHICGDI::ImageLoad(skin,"IMAGE",myImg))
					{
						m_ButtonSize.cy=myImg.GetHeight();
						m_ButtonSize.cx=myImg.GetWidth()/3;
						b=TRUE;
					}
				}
				if(tootip)
				{
					SetToolTipText(tootip,TRUE);
				}
				if(link)
				{
					uLink=link;
				}
				SetWindowPos(p,data[1],data[2],m_ButtonSize.cx,m_ButtonSize.cy, SWP_NOZORDER);
				ShowWindow(SW_HIDE);
				return b;
			}
		}
	}
	SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
	return b;
}
LRESULT CMHoverButton::OnMouseHover(WPARAM wparam, LPARAM lparam) 
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	_GRAPHICGDI::SettingMask(m_hWnd,&myMask);
	Invalidate();
	return S_OK;
}

LRESULT CMHoverButton::OnMouseLeave(WPARAM wparam, LPARAM lparam)
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	_GRAPHICGDI::SettingMask(m_hWnd,&myMask);
	Invalidate();
	return 0;
}


HBRUSH CMHoverButton::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CBitmapButton::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}
void CMHoverButton::Draw()
{
	CDC *mydc=GetDC();
	int old_mode = mydc->SetBkMode(TRANSPARENT);
	mydc->SetBkColor(RGB(255,0,0));
	myImg.TransparentBlt(mydc->m_hDC, 0,0,m_ButtonSize.cx,m_ButtonSize.cy,0,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
	mydc->SetBkMode(old_mode);
	ReleaseDC(mydc);
}
