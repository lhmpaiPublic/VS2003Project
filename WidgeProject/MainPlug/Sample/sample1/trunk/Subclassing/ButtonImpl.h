#ifndef __BUTTONIMPL_H__
#define __BUTTONIMPL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CButtonImpl : public CWindowImpl<CButtonImpl, CButton>, public COwnerDraw<CButtonImpl>
{
	//DECLARE_WND_SUPERCLASS(_T("cl"),_T("but"))
	BEGIN_MSG_MAP_EX(CButtonImpl)
		MSG_WM_SETCURSOR(OnSetCursor)
		MSG_WM_MOUSELEAVE(OnMouseLeave)
		MSG_WM_MOUSEHOVER(OnMouseHover)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CButtonImpl>, 1)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()

		LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg)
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
	void init()
	{
		m_bTracking=FALSE;m_bHover=FALSE;
		HMODULE hImage  = LoadLibrary(_T("MyQDll.dll"));
		if(hImage)
		{
			lod.ImageLoad(hImage,723,_T("IMAGE"));
			FreeLibrary(hImage); hImage=NULL;
		}
	}
	void DrawItem(LPDRAWITEMSTRUCT lpdis)
	{
		CDCHandle dc = lpdis->hDC;
		dc.SaveDC();
		CWindow wd = GetDlgItem(IDOK);
		HDC hdc = dc.m_hDC;
		RECT rc;
		GetWindowRect(&rc);
		lod.Draw(hdc,rc);
	}
	void OnMouseHover(WPARAM wParam, CPoint ptPos)
	{
		// TODO: Add your message handler code here and/or call default
		m_bHover=TRUE;
		Invalidate();
		_SFILE::logfile(_T("마우스후버"));
	}

	void OnMouseLeave()
	{
		m_bTracking = FALSE;
		m_bHover=FALSE;
		Invalidate();
		_SFILE::logfile(_T("마우스레벨"));
	}
	void OnMouseMove(UINT nFlags, CPoint point) 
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
	CImageLoad lod;
	BOOL m_bTracking;
	BOOL m_bHover;
};
#endif//#ifndef __BUTTONIMPL_H__