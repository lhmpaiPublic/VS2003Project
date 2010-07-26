
#ifndef __SUPERDRAGELISTBOX_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUPERDRAGELISTBOX_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#define  MAX_ITEMNUM	8
class CSuperDrageListBox : public CWindowImpl<CSuperDrageListBox, CDragListBox>,
							public COwnerDraw<CSuperDrageListBox>,public CMessageFilter
{
	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;
	//폰트 세팅 정보
	vecString fontset;
	//후버버튼 
	BOOL m_bTracking;
	BOOL m_bHover;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	//이미지 저장소 객체
	ButRepoInterface* ButRepository;
	//이미지 리소스 아이디
	UINT uSkinID;
	//이미지 객체
	vecbmList myListbit;
	//마우스 위치 포인터 저장
	CPoint MousePoint;
	//선택된 아이템 아이디
	UINT SelectItemID;
	//아이템 높이
	UINT uitemHeight;
	//최대 아이템 수
	int maxitem;
	//현재 아이템수
	int curitem;
	//부모 영역 크기
	CSize parentsize;
	//풍선툴팁
	CToolTipCtrl m_ToolTip;
	//툴팁 텍스트
	UINT uToolID;
	BEGIN_MSG_MAP_EX(CSuperButton)
		MSG_WM_CREATE(OnCreate)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_SETCURSOR(OnSetCursor)
		MSG_WM_MOUSELEAVE(OnMouseLeave)
		MSG_WM_MOUSEHOVER(OnMouseHover)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		CHAIN_MSG_MAP_ALT(COwnerDraw<CSuperDrageListBox>, 1)
		DEFAULT_REFLECTION_HANDLER()
		END_MSG_MAP()
public:
	DECLARE_WND_CLASS_EX("CSuperDrageListBox",CS_DBLCLKS,NULL)

//	DECLARE_WND_SUPERCLASS(NULL/*_T("MyListDrop")*/, CListBox::GetWndClassName())
	//생성자
	CSuperDrageListBox(void):
	ButRepository(NULL),
	uSkinID(0),
	m_bTracking(FALSE),
	m_bHover(FALSE),
	uCursorID(0),
	MousePoint(0,0),
	SelectItemID((UINT)-1),
	uitemHeight(0),
	maxitem(MAX_ITEMNUM),
	curitem(0),
	parentsize(0,0)
	{
	}
	//소멸자
	~CSuperDrageListBox(void)
	{
	}
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//커서 모양 변경 함수
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	//초기 설정 함수
	void init(ButRepoInterface* _ButRepository,UINT Skin, UINT _cursor,UINT _uToolID);
	//후버 버튼 상태 확인
	void OnMouseHover(WPARAM wParam, CPoint ptPos);
	void OnMouseLeave();
	void OnMouseMove(UINT nFlags, CPoint point);
	// 서브클래스 함수
	BOOL SubclassWindow(HWND hWnd);
	HWND UnsubclassWindow(BOOL bForce = FALSE);
	//아이템 높이가 유동인 컨트롤에서 호출된다
	void MeasureItem(LPMEASUREITEMSTRUCT lpmis);
	//오너드로우 호출함수
	void DrawItem(LPDRAWITEMSTRUCT lpdis);
	//텍스트 그린다
	void DrawWhiteText(CDCHandle* pDC, CRect* pRect, CString text );
	//이미지 버튼을 스킨으로 입힌다
	void DrawList(CDCHandle* pDC, UINT state,CRect rec,UINT _Itemid);
	BOOL OnEraseBkgnd(CDCHandle dc);
	//위치 설정 함수
	void SetPos(CSize _size);
	//애니메이션 카운트 증가 함수
	void Setcurrentitem(UINT _curitem,CSize _parentsize);
	//툴팁
	void InitToolTip();
	void ActivateTooltip(BOOL bActivate);
	void SetToolTipText(BOOL bActivate);
	//폰트 설정
	CString SetListFont();
	//폰트 스트링을 만든다
	CString MakeFontString();
	//폰트 저장
	void FontinfoSave();
};
#endif// __SUPERDRAGELISTBOX_B7A15A9D01DC403996FC45F7F92F52D3_H__
