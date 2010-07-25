#if !defined(AFX_MHOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_)
#define AFX_MHOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HoverButton.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CMHoverButton by Niek Albers
// Thanks to some people for the tooltip.
// A cool CBitmapButton derived class with 3 states,
// Up/Down/Hover.
class CMHoverButton : public CBitmapButton
{
	DECLARE_DYNAMIC(CMHoverButton);

	// Construction
public:
	CMHoverButton();
	void SetToolTipText(CString* spText, BOOL bActivate = TRUE);
	void SetToolTipText(int nId, BOOL bActivate = TRUE);

// Attributes
protected:
	void ActivateTooltip(BOOL bActivate = TRUE);
	BOOL m_bHover;						// indicates if mouse is over the button
	CSize m_ButtonSize;					// width and height of the button
	CImage myImg;
	BOOL m_bTracking;
	BOOL binit;
	CBaseDlg* myparent;
	UINT uLink;
	UINT TooltipWidth;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMHoverButton)
	protected:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	void Draw();
	BOOL LoadPNG(CBaseDlg* p, LPCSTR ImageString, UINT skin,UINT pos,UINT tootip,UINT link,BOOL bshow=TRUE);
	BOOL LoadPNG(CDialog* p, LPCSTR ImageString, UINT skin,UINT pos,UINT tootip,UINT link,BOOL bshow=TRUE);
	void Link(UINT link);
	void Hide(CWnd* p);
	virtual ~CMHoverButton();

	// Generated message map functions
protected:
	CToolTipCtrl m_ToolTip;
	void InitToolTip();
	//{{AFX_MSG(CMHoverButton)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg LRESULT OnMouseLeave(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnMouseHover(WPARAM wparam, LPARAM lparam) ;
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MHOVERBUTTON_H__16C6D980_BD45_11D3_BDA3_00104B133581__INCLUDED_)
