// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMySubDialog : public CDialogSubclassImpl<CMySubDialog>,
				public CDoubleBufferImpl<CMySubDialog>,	public MainDlgInterface
{
	//이미지 저장소 포인터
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
	CPoint backWinPos;
	//스킨 사이즈(사이즈에 따라서 폼 사이즈 조정)
	CSize  SkinSize;
	//좌표 저장소 포인터
	CCircleMath* clirclepoint;
	//좌표 인덱스
	int pointindex;
	//툴팁 아이디 저장
	UINT uToolID;
	//프레임 스피드
	float framspeed;
	float framset;
	//애니메이션
	BOOL bAnimaiton;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	//형식
	DWORD LinkType;
	UINT  LinkDlg;
	CString LinkUrlExe;
public:
	enum { IDD = IDD_MAINMENU };

	BEGIN_MSG_MAP(CMySubDialog)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_SETCURSOR(OnSetCursor)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MESSAGE_HANDLER(WM_PAINT, OnPaint) // 메시지맵은 정의하되, 실제 함수는 선언하지 않아야한다.
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
public:
	//---------인터페이스 재정의 부------------------//
	virtual void CloseDialog();
	virtual void SetMaskDraw(float et);
	virtual	void SetAnimation(BOOL bAllani);
	virtual	void Draw();
	//------------------------------------------------//
	CMySubDialog();
	~CMySubDialog();
	void init(DlgRepoInterface* _DlgRepository,CCircleMath* _cliclep ,UINT _uSubItem, UINT _rgn, UINT _skin,int _ptindex,int fm, UINT _cursor,UINT _Tooltip);
	virtual void PreSubclassWindow(HWND hWnd);
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnSetCursor(HWND hwndCtrl, UINT uHitTest, UINT uMouseMsg);
	//그리기
	void DoPaint(CDCHandle dc);
	BOOL OnEraseBkgnd(CDCHandle dc);
	void OnLButtonDown(UINT nFlags, CPoint point);
};
