// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CButtonMenuDialog : public CDialogSubclassImpl<CButtonMenuDialog>,
						public CDoubleBufferImpl<CButtonMenuDialog>, public SubDlgInterface
{
	//이미지 저장소 포인터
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
	//프레임 스피드
	float framspeed;
	float framset;
	//애니메이션 구현
	BOOL bAnimaiton;
	//서브아이템
	UINT suItm;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	BOOL bCursor;
	vector<CSuperButton*> mbbut;
	//삭제 추가 버튼
	vector<CSuperButton*> sbbut;
	//버튼 생성 
	int startbut;
	int endbut;
	//URL 정보 저장
	vecString butItems;

	//폰트 설정
	LOGFONT fontinfo;
	//폰트 칼라
	COLORREF fontcolor;
	//폰트 세팅 정보
	vecString fontset;
public:
	enum { IDD = IDD_BUTTONDIALOG };

	BEGIN_MSG_MAP(CButtonMenuDialog)
		MSG_WM_SETCURSOR(OnSetCursor)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_LBUTTONUP(OnLButtonUp)
		MESSAGE_HANDLER(WM_PAINT, OnPaint) // 메시지맵은 정의하되, 실제 함수는 선언하지 않아야한다.
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnCommandCodeHandlerEX)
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
	CButtonMenuDialog();
	~CButtonMenuDialog();
	void init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _dlgpos, UINT _rgn, UINT _skin, int fm, UINT _cursor, UINT _start,UINT _end,UINT _suItm);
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
	void OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl);
	//URL 연결 함수
	void LinkUrl(UINT nID);
	//아이템 추가 함수
	void insertItem();
	//아아템 삭제 함수
	void deleteItem();
	//메뉴 아이템 버튼의 폰트 설정 변경
	void SetMenuFont();
	//
	CString MakeFontString();
};
