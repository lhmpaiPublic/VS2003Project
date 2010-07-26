
#ifndef __BUTTONSUBIMPL_H__
#define __BUTTONSUBIMPL_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CButtonImpl : public CWindowImpl<CButtonImpl, CButton>, public COwnerDraw<CButtonImpl>
{
	CButtonRepository* Repository;
	//후버버튼 
	BOOL m_bTracking;
	BOOL m_bHover;
	//이미지 리소스 아이디
	UINT uSkinID;
	//만들어진 최종 이미지 저장(버튼 3개) 자신이 사용하여 그려질 이미지 최종 묶음
	vecBut mybutbit;
	HRGN m_hRgn;
	CPoint m_CenterPoint;	
	BOOL bNeedImage;
	int mgnum;
	CRect rgnbox;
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
	m_hRgn(0),
	bNeedImage(TRUE),
	uSkinID(0)
	{
	//	butbit.clear();
		memset(&m_CenterPoint,0,sizeof(m_CenterPoint));
		mybutbit.clear();
		memset(&rgnbox,0,sizeof(rgnbox));
	}
	//소멸자
	~CButtonImpl(void)
	{
		for(int but = 0; but<(int) mybutbit.size(); but++)
		{
			mybutbit[but].DeleteObject();
		}
		mybutbit.clear();

		DeleteObject(m_hRgn);
	}
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	void init(CButtonRepository* _Repository,UINT Skin, UINT Mask);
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
	//버튼 영역을 확인
	BOOL HitTest(CPoint point);
	//버튼 이미지 만들기
	void MakeButtonImage(CDC * pDC,CBitmapHandle butimg,CBitmapHandle butbackimg, HRGN hRgn);
	//버튼을 미리 만들어 둔다
	BOOL DrawImageSetting(CDC* pDC, CRect* pRect);
};
#endif// __BUTTONSUBIMPL_H__
