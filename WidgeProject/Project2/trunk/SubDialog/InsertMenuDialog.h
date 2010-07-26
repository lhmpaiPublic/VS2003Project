// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CInsertMenuDialog : public CDialogSubclassImpl<CInsertMenuDialog>,
		public CDoubleBufferImpl<CInsertMenuDialog>,public SubDlgInterface
{
	CInsertGdi Gdi;
	CString ShortName;
	CString Url;
public:
	enum { IDD = IDD_INSERTDLG };

	BEGIN_MSG_MAP(CButtonMenuDialog)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_ERASEBKGND(OnEraseBkgnd)
		MSG_WM_MOUSEMOVE(OnMouseMove)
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
	CInsertMenuDialog();
	~CInsertMenuDialog();
	void init(DlgRepoInterface* _DlgRepository,ButRepoInterface* _butRepository, CPoint _winpos, UINT mak);
	virtual void PreSubclassWindow(HWND hWnd);
	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//그리기
	void DoPaint(CDCHandle dc);
	BOOL OnEraseBkgnd(CDCHandle dc);
	CString GetShortName();
	CString GetUrl();
	//버튼 클릭 이벤트
	void OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl);
	//마우스 무브 이벤트
	void OnMouseMove(UINT nFlags, CPoint point);
	//종료
	void InsertDlgClose(int nID);
};
