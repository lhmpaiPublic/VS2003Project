// HoverButton.cpp : implementation file
//

#include "stdAfx.h"
#include "HoverButton.h"
#include "../Memory/UDLLControl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  BUTTONTOOLTIP_MAXWIDTH   90
/////////////////////////////////////////////////////////////////////////////
// CHoverButton

CHoverButton::CHoverButton()
{
	m_bHover = FALSE;
	m_bTracking = FALSE;
	binit=FALSE;
	LinkFlag=0;
	Link=0;
}

CHoverButton::~CHoverButton()
{
	mybitmap.Detach();
}
IMPLEMENT_DYNAMIC(CHoverButton, CBitmapButton)

BEGIN_MESSAGE_MAP(CHoverButton, CBitmapButton)
	//{{AFX_MSG_MAP(CHoverButton)
	ON_WM_MOUSEMOVE()
	ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
	ON_MESSAGE(WM_MOUSEHOVER, OnMouseHover)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////
//	CHoverButton message handlers

void CHoverButton::OnMouseMove(UINT nFlags, CPoint point) 
{
	//	TODO: Add your message handler code here and/or call default

	if (!m_bTracking)
	{
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(tme);
		tme.hwndTrack = m_hWnd;
		tme.dwFlags = TME_LEAVE|TME_HOVER;
		tme.dwHoverTime = 1;
		m_bTracking = _TrackMouseEvent(&tme);
	}

	CBitmapButton::OnMouseMove(nFlags, point);
}

BOOL CHoverButton::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	InitToolTip();
	m_ToolTip.RelayEvent(pMsg);	
	return CButton::PreTranslateMessage(pMsg);
}

// Set the tooltip with a string resource
void CHoverButton::SetToolTipText(int nId, BOOL bActivate)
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
void CHoverButton::SetToolTipText(CString *spText, BOOL bActivate)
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

void CHoverButton::InitToolTip()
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
void CHoverButton::ActivateTooltip(BOOL bActivate)
{
	// If there is no tooltip then do nothing
	if (m_ToolTip.GetToolCount() == 0) return;

	// Activate tooltip
	m_ToolTip.Activate(bActivate);
} // End of EnableTooltip


void CHoverButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	// TODO: Add your code to draw the specified item

	CDC *mydc=CDC::FromHandle(lpDrawItemStruct->hDC);

	int old_mode = mydc->SetBkMode(TRANSPARENT);
	mydc->SetBkColor(RGB(255,0,0));
	CDC * pMemDC = new CDC;
	pMemDC -> CreateCompatibleDC(mydc);


	CBitmap * pOldBitmap;
	pOldBitmap = pMemDC -> SelectObject(&mybitmap);
	CPoint point(0,0);	
	if(lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		mydc->TransparentBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx*2,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
		//mydc->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx,0,SRCCOPY);
	}
	else
	{
		if(m_bHover)
		{
			mydc->TransparentBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
			//	mydc->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,m_ButtonSize.cx,0,SRCCOPY);
		}else
		{
			mydc->TransparentBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,0,0,m_ButtonSize.cx,m_ButtonSize.cy,RGB(100,100,100));
			//mydc->BitBlt(0,0,m_ButtonSize.cx,m_ButtonSize.cy,pMemDC,0,0,SRCCOPY);
		}	
	}

	// clean up
	pMemDC -> SelectObject(pOldBitmap);
	delete pMemDC;
	mydc->SetBkMode(old_mode);
}

// Load a bitmap from the resources in the button, the bitmap has to have 3 buttonsstates next to each other: Up/Down/Hover
BOOL CHoverButton::LoadBitmap(UINT bitmapid)
{
	mybitmap.Attach(::LoadImage(::AfxGetInstanceHandle(),MAKEINTRESOURCE(bitmapid), IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS));
	BITMAP	bitmapbits;
	mybitmap.GetBitmap(&bitmapbits);
	m_ButtonSize.cy=bitmapbits.bmHeight;
	m_ButtonSize.cx=bitmapbits.bmWidth/3;
	SetWindowPos( NULL, 0,0, m_ButtonSize.cx,m_ButtonSize.cy,SWP_NOMOVE   |SWP_NOOWNERZORDER   );
	return TRUE;
}
BOOL CHoverButton::LoadBitmap(HINSTANCE hdll, UINT bitmapid)
{
	mybitmap.Attach(::LoadImage(hdll,MAKEINTRESOURCE(bitmapid), IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS));
	BITMAP	bitmapbits;
	mybitmap.GetBitmap(&bitmapbits);
	m_ButtonSize.cy=bitmapbits.bmHeight;
	m_ButtonSize.cx=bitmapbits.bmWidth/3;
	SetWindowPos( NULL, 0,0, m_ButtonSize.cx,m_ButtonSize.cy,SWP_NOMOVE   |SWP_NOOWNERZORDER   );
	return TRUE;
}
BOOL CHoverButton::LoadPNG(CWnd* p,UINT png,DWORD pos,DWORD tootip)
{
	if(!CStaticGDI::hUse)
		return FALSE;
	if(binit)
	{
		mybitmap.Detach(); binit = FALSE;
	}
	CString str;
	vector<int> data;
	str.LoadString(CStaticGDI::hUse,pos);
	_SFILE::Tokenize((LPSTR)(LPCTSTR)str, data);
	RECT rcp;
	p->GetClientRect(&rcp);
	if(data.size())
	{
		if(data[0])
		{
			if(CStaticGDI::ImageLoad(CStaticGDI::hUse,png,"IMAGE",Img))
			{
				if(!Img.IsNull())
				{
					mybitmap.Attach(HBITMAP(Img));
				}

				m_ButtonSize.cy=Img.GetHeight();
				m_ButtonSize.cx=Img.GetWidth()/3;
				SetWindowPos(p,rcp.left+data[1],rcp.top+data[2],m_ButtonSize.cx,m_ButtonSize.cy, SWP_NOZORDER);
				binit=TRUE;
				if(tootip)
					SetToolTipText(tootip,TRUE);
				LinkFlag=data[3];
				Link=data[4];
				/*if(data[5])
				{
					if(CStaticGDI::bMemoryType==FALSE)
					{
						SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
					}
				}*/
			}
		}
		else
			SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
		data.clear();
	}
	else
		SetWindowPos(p,0,0,0,0, SWP_NOZORDER);
	return binit;
}
BOOL CHoverButton::LoadBitmap(CWnd* p,UINT bitmapid,DWORD pos,DWORD tootip)
{
	if(!CStaticGDI::hUse)
		return FALSE;
	if(binit)
	{
		mybitmap.Detach(); binit = FALSE;
	}
	CString str;
	vector<int> data;
	str.LoadString(CStaticGDI::hUse,pos);
	_SFILE::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		mybitmap.Attach(::LoadImage(CStaticGDI::hUse,MAKEINTRESOURCE(bitmapid), IMAGE_BITMAP,0,0,LR_LOADMAP3DCOLORS));
		BITMAP	bitmapbits;
		mybitmap.GetBitmap(&bitmapbits);
		m_ButtonSize.cy=bitmapbits.bmHeight;
		m_ButtonSize.cx=bitmapbits.bmWidth/3;
		RECT rcp;
		p->GetClientRect(&rcp);

		if(data[0])
			SetWindowPos(p,rcp.left+data[1],rcp.top+data[2],m_ButtonSize.cx,m_ButtonSize.cy, SWP_NOZORDER);
		LinkFlag=data[3];
		Link=data[4];
		binit=TRUE;
		if(tootip)
			SetToolTipText(tootip,TRUE);
		data.clear();
	}
	return binit;
}

LRESULT CHoverButton::OnMouseHover(WPARAM wparam, LPARAM lparam) 
{
	// TODO: Add your message handler code here and/or call default
	m_bHover=TRUE;
	Invalidate();
	return S_OK;
}

LRESULT CHoverButton::OnMouseLeave(WPARAM wparam, LPARAM lparam)
{
	m_bTracking = FALSE;
	m_bHover=FALSE;
	Invalidate();
	return 0;
}
BOOL CHoverButton::AssertExe(char root)
{
	CString str;
	vector<int> data;
	str.LoadString(CStaticGDI::hUse,Link);
	_SFILE::Tokenize((LPSTR)(LPCTSTR)str, data);
	if(data.size())
	{
		if(data[0])
		{
			if(AssertActiveExe(data[1],data[2]))
			{
				if(root)
					SetupExe(root,data[1],data[2]);
			}
		}
	}
	return TRUE;
}

BOOL CHoverButton::AssertActiveExe(UINT exe, UINT setup)
{
	CString strexe;
	strexe.LoadString(CStaticGDI::hUse,exe);
	if(_SFILE::FindFileAndFolder(strexe))
	{
		if(_MFILE::ActiveExe(strexe,FALSE)==FALSE)
		{
			MessageBox("실행 오류","외부파일 실행",MB_OK);
		}
	}
	else
	{
		return TRUE;
	}
	return FALSE;
}
void CHoverButton::SetupExe(char root, UINT exe, UINT setup)
{
	char HTSexe[64];
	CString strsetup;
	strsetup.LoadString(CStaticGDI::hUse,setup);
	sprintf(HTSexe,"%c:\\%s", root,strsetup);
	if(_SFILE::FindFileAndFolder(HTSexe))
	{
		if(_MFILE::ActiveExe(HTSexe,TRUE))
		{
			CString strexe;
			strexe.LoadString(CStaticGDI::hUse,exe);
			if(_SFILE::FindFileAndFolder(strexe))
			{
				if(_MFILE::ActiveExe(strexe,FALSE)==FALSE)
				{
					MessageBox("외부파일 실행 오류","외부파일 실행",MB_OK);
				}
			}
		}
	}
	else
	{
		MessageBox("설치 파일를 찾지 못했습니다","외부파일 설치",MB_OK);
	}
}