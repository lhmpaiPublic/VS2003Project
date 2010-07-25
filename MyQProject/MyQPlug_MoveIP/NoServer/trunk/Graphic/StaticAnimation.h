#ifndef __STATICANIMATION_H__
#define __STATICANIMATION_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// CStaticAnimation

#define		ANIBUT_NON			0x01
#define		ANIBUT_LINK			0x02
#define		ANIBUT_LOADCLASS	0x04

class CMyQWidgetDlg;
class CStaticAnimation : public CStatic
{
	DECLARE_DYNAMIC(CStaticAnimation)

public:
	CStaticAnimation();
	virtual ~CStaticAnimation();

protected:
	DECLARE_MESSAGE_MAP()
	virtual void PreSubclassWindow();
	deque<CImage*> anyImage;
	CWnd* pPWnd;
public:
	CToolTipCtrl m_ToolTip;
	WORD butset;
	CString loading;
	BOOL binit;
	BOOL balwaysani;
	LONG Width;
	LONG Height;
	BYTE ecAni;
	BYTE aniloop;
	BYTE dwAnicount;
	DWORD animationsec;
	int delaytime;
	RECT mywinrc;
	BOOL init(void (CMyQWidgetDlg::*f)(CPoint p), CWnd* p,DWORD start, BYTE end,DWORD pos,DWORD tooltip,DWORD anisec=80,BOOL bani=FALSE);
	BOOL HTCClient(CPoint point);
	BOOL ButtonClicked(CPoint point);
	void stepLoop(BYTE et=0);
	void Draw();
	void Draw(CDC* pDC);
	void SetEc(BYTE& v, BYTE a);
	void get_delay(BYTE dt);
	void DeleteItemAll(void);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void SetToolTipText(int nId, BOOL bActivate);
	void SetToolTipText(CString* spText=NULL, BOOL bActivate=TRUE);
	void InitToolTip();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	void (CMyQWidgetDlg::*pfunc)(CPoint p);
public:
	WORD LinkFlag;
	DWORD Link;
	BOOL bHome;
	BOOL  bHomeLink;
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
};
#endif //__STATICANIMATION_H__

