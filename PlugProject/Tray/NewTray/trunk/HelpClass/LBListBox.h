#if !defined(AFX_LBLISTBOX_H__8BDE564E_B50B_407C_B84A_EDA00EE8278C__INCLUDED_)
#define AFX_LBLISTBOX_H__8BDE564E_B50B_407C_B84A_EDA00EE8278C__INCLUDED_
#if _MSC_VER > 1000
#pragma once
#endif 

#define MAXSTRINGSIZE   256
#define LISTBOX_BACK_COLOR RGB(230,231,232)
#define LISTBOX_TEXT_COLOR RGB(0,0,0)
class CLBListItem
{
public:
	CLBListItem();
	virtual ~CLBListItem();
	
	TCHAR m_szString[MAXSTRINGSIZE];
	int nImageIndex;
};

class CLBListBox : public CListBox
{
public:
	CLBListBox();
	virtual ~CLBListBox();

	void InitList(CWnd* p,UINT mess, COLORREF colBack=RGB(255,255,255), COLORREF colText=RGB(0,0,0), 
		          COLORREF colSelBack=RGB(0,0,255), int x=32, int y=32);
	
	void AddIcon(UINT nIcon);
	void AddIcon(HINSTANCE hDLL, UINT nIcon);
	int AddString(CString strText, int nIcon=0);
	int DeleteString(UINT nIndex);

	void ChangeIcon(UINT nIndex, int nIcon);
	void ChangeString(UINT nIndex, CString strText);
	void SetGrid(BOOL bGrid);
	void SetLBListFont(CHAR* lfFaceName, LONG lfHeight,  LONG lfWidth);

	//{{AFX_VIRTUAL(CLBListBox)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual int VKeyToItem(UINT nKey, UINT nIndex);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

protected:
	CWnd* pP;
	HBRUSH m_bkBrush;
	CPoint mousey;
	CPoint mousex;
	COLORREF m_colBack;
	COLORREF m_colText;
	COLORREF m_colSel;
	
	CFont m_FontNormal, m_FontBold;
	CFont * m_pOldFont;

	CPtrList m_Item;
	CImageList m_IconList;

	int m_SelHeight;

	int m_nCurSel;
	int m_nOldSel;

	BOOL m_bGrid;
	CHAR m_lfFaceName[32];

	UINT messege;

	//{{AFX_MSG(CLBListBox)
	afx_msg void OnSelchange();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
#endif
