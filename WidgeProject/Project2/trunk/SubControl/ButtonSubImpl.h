
#ifndef __BUTTONSUBIMPL_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __BUTTONSUBIMPL_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CButtonImpl : public CWindowImpl<CButtonImpl, CButton>, public COwnerDraw<CButtonImpl>,public CMessageFilter
{
	ButRepoInterface* ButRepository;
	//후버버튼 
	BOOL m_bTracking;
	BOOL m_bHover;
	//이미지 리소스 아이디
	UINT uSkinID;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	//만들어진 최종 이미지 저장(버튼 3개) 자신이 사용하여 그려질 이미지 최종 묶음
	vecbmBut mybutbit;
	CRgn m_hRgn;
	CPoint butPoint;	
	BOOL bNeedImage;
	int mgnum;
	CRect rgnbox;
	//풍선툴팁
	CToolTipCtrl m_ToolTip;
	//툴팁 텍스트
	UINT uToolID;
	//캡션 string
	CString caption;
	BEGIN_MSG_MAP_EX(CButtonImpl)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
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
	m_hRgn(0),
	bNeedImage(TRUE),
	uSkinID(0),
	uCursorID(0),
	uToolID(0)
	{
		mybutbit.clear();
		memset(&rgnbox,0,sizeof(rgnbox));
	}
	//소멸자
	~CButtonImpl(void)
	{
	}
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	void init(ButRepoInterface* _ButRepository,CPoint _pos, UINT Skin, UINT Mask, UINT _cap, UINT _cursor=0,UINT _Tooltip=0);
	void DrawItem(LPDRAWITEMSTRUCT lpdis);
	void OnMouseHover(WPARAM wParam, CPoint ptPos);
	void OnMouseLeave();
	void OnMouseMove(UINT nFlags, CPoint point);

	//버튼 그리기;
	void DrawButton(CDC * pDC, UINT state);
	//텍스트를 쓰는 함수
	void DrawWhiteText(CDC* pDC, CRect* pRect, CString& text );
	//서브클래싱 함수
	BOOL SubclassWindow(HWND hWnd);
	//
	HWND UnsubclassWindow(BOOL bForce = FALSE);
	//배경색을 그리지 않는다
	BOOL OnEraseBkgnd(CDCHandle dc);
	//버튼 영역을 확인
	BOOL HitTest(CPoint point);
	//버튼 이미지 만들기
	void MakeButtonImage(CDC * pDC,const CBitmapHandle butimg,const CBitmapHandle butbackimg, HRGN hRgn);
	//버튼을 미리 만들어 둔다
	BOOL DrawImageSetting(CDC* pDC, CRect* pRect);
	//툴팁
	void InitToolTip();
	void ActivateTooltip(BOOL bActivate);
	void SetToolTipText(BOOL bActivate);
};
#endif// __BUTTONSUBIMPL_B7A15A9D01DC403996FC45F7F92F52D3_H__
