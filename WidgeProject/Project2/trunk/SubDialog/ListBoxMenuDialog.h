// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CListBoxMenuDialog : public CDialogSubclassImpl<CListBoxMenuDialog>,
	public CDoubleBufferImpl<CListBoxMenuDialog>,
	public CDragListNotifyImpl<CListBoxMenuDialog>,public SubDlgInterface
{
	//버튼 이미지 저장소 포인터
	ButRepoInterface* ButRepository;
	//Dlg 이미지 저장소 포인터
	DlgRepoInterface* DlgRepository;
	//마스크 값
	vecDlgRgn rgn;
	//스킨 값
	vecDlgSkin Skin;
	//팔레트 저장
	vecDlgpalette palette;
	int loopcount;
	//윈도우 위치 좌표
	CPoint WinPos;
	//스킨 사이즈(사이즈에 따라서 폼 사이즈 조정)
	CSize  SkinSize;
	//툴팁 아이디 저장
	UINT uToolID;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	BOOL bCursor;
	//프레임 스피드
	float framspeed;
	float framset;
	//애니메이션 구현
	BOOL bAnimaiton;

	////추가
	vector<CSuperButton*> mbbut;
	//리스트박스
	CSuperDrageListBox listbox;
	//버튼 생성 
	int startbut;
	int endbut;
	//리스트 생성
	int startlist;
	//리스트 아이템 저장(URL 정보 저장)
	vecString ListItems;
public:
	enum { IDD = IDD_LISTDIALOG };

	BEGIN_MSG_MAP(CListBoxMenuDialog)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_SETCURSOR(OnSetCursor)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_LBUTTONUP(OnLButtonUp)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnCommandCodeHandlerEX)
		COMMAND_ID_HANDLER(IDC_DRAGLIST, OnListBaoxEvent)
		MESSAGE_HANDLER(WM_PAINT, OnPaint) // 메시지맵은 정의하되, 실제 함수는 선언하지 않아야한다.
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		CHAIN_MSG_MAP(CDragListNotifyImpl<CListBoxMenuDialog>)  // base class에 체인 드래그리스트박스 체인
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
public:
	//---------인터페이스 재정의 부------------------//
	virtual void Show(int nCmdShow);
	virtual void CloseDialog();
	virtual void SetMaskDraw(float et);
	virtual void Draw();
	virtual void SetAnimation(BOOL bAllani);
	//------------------------------------------------//
	CListBoxMenuDialog();
	~CListBoxMenuDialog();
	void init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn, UINT _skin, int fm, UINT _cursor, UINT _butstart,UINT _butend,UINT _list);
	virtual void PreSubclassWindow(HWND hWnd);
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnLButtonUp(UINT nFlags, CPoint point);
	//그리기
	void DoPaint(CDCHandle dc);
	BOOL OnEraseBkgnd(CDCHandle dc);
	//드래그드롭 리스트 박스 구현 함수
	BOOL OnBeginDrag(int nCtlID, HWND hWndDragList, POINT ptCursor);
	void OnCancelDrag(int nCtlID, HWND hWndDragList, POINT ptCursor);
	int OnDragging(int nCtlID, HWND hWndDragList, POINT ptCursor);
	void OnDropped(int nCtlID, HWND hWndDragList, POINT ptCursor);

	//버튼 호출 함수들
	//추가
	void ItemInsert();
	// 삭제
	void ItemDelete();
	//폰트설정
	void SetListFont();

	//리스트박스 이벤트
	LRESULT OnListBaoxEvent(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	//버튼이벤트
	void OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl);
};
