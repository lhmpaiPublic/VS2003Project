// BuffCanvas.h: interface for the CBuffCanvas class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BUFFCANVAS_H__0CF53F0D_ED8A_428F_AB32_F97F21AE56BA__INCLUDED_)
#define AFX_BUFFCANVAS_H__0CF53F0D_ED8A_428F_AB32_F97F21AE56BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// includes
#include <math.h>

class CBuffCanvas
{
public:
	// methods
	CBuffCanvas(CWnd* pWnd, CRect bounds, COLORREF bkColor, bool isTransparent);
	virtual ~CBuffCanvas();
	void Draw(CDC* screen);
	CDC* GetDC();
	void Rotate(int degrees);
	void Rotate(int degrees, CPoint origin);

protected:
	bool m_bShowBackground;
	COLORREF m_colorTransparent;
	CBitmap* PrepareMask(CDC* pDC, CBitmap* bitMask);
	// attributes
	CBitmap m_bmOffScreen;
	CDC* m_pDC;
	CPaintDC* m_pCanvas;
	CRect m_bounds;
	CWnd* m_pWnd;

	// methods
	int Round(double num);

};

#endif // !defined(AFX_BUFFCANVAS_H__0CF53F0D_ED8A_428F_AB32_F97F21AE56BA__INCLUDED_)
