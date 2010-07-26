
#ifndef __BUTTONSUBIMPL_H__
#define __BUTTONSUBIMPL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CButtonImpl : public CWindowImpl<CButtonImpl, CButton>, public COwnerDraw<CButtonImpl>
{
	BOOL m_bTracking;
	BOOL m_bHover;
	vecBut butbit;
	_BitRgn rgn;
	HRGN m_hRgn;
	CPoint m_CenterPoint;	
	int mgnum;
	BEGIN_MSG_MAP_EX(CButtonImpl)
		MSG_WM_SETCURSOR(OnSetCursor)
		MSG_WM_MOUSELEAVE(OnMouseLeave)
		MSG_WM_MOUSEHOVER(OnMouseHover)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CButtonImpl>, 1)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
public:
	//생성자
	CButtonImpl(void):
	mgnum(0),
	m_hRgn(0)
	{
		butbit.clear();memset(&m_CenterPoint,0,sizeof(m_CenterPoint));
	}
	//소멸자
	~CButtonImpl(void)
	{
		for(int but = 0; but<(int) butbit.size(); but++)
		{
			butbit[but].DeleteObject();
		}
		butbit.clear();
	}
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	void init();
	void DrawItem(LPDRAWITEMSTRUCT lpdis);
	void OnMouseHover(WPARAM wParam, CPoint ptPos);
	void OnMouseLeave();
	void OnMouseMove(UINT nFlags, CPoint point);

	//버튼 그리기;
	void DrawButton(CDC * pDC, UINT state);
	void DrawWhiteText(CDC* pDC, CRect* pRect, CString& text );
	BOOL SubclassWindow(HWND hWnd)
	{
		CWindowImpl<CButtonImpl, CButton>::SubclassWindow(hWnd);
		SetWindowRgn(m_hRgn, true);
		return TRUE;
	}
	void FrameRgn3D(HDC hDC, const HRGN hRgn);
};
#endif// __BUTTONSUBIMPL_H__
