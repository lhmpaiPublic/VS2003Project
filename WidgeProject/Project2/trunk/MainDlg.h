// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#pragma once

class CMainDlg : public CDialogImpl<CMainDlg>,public CMessageFilter, // public CUpdateUI<CMainDlg>,
		//public CIdleHandler,//, public CDialogResize<CMainDlg>
		public CDoubleBufferImpl<CMainDlg>
{
	int TimeoutLoop;
	//커서 아이콘 아이디 저장
	UINT uCursorID;
	NOTIFYICONDATA m_NotifyIconData;
public:
	enum { IDD = IDD_MAINDLG };

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//virtual BOOL OnIdle();

//	BEGIN_UPDATE_UI_MAP(CMainDlg)
//	END_UPDATE_UI_MAP()

	// 다이얼로그 리사이즈 맵
	//BEGIN_DLGRESIZE_MAP(CMainDlg)
	//	DLGRESIZE_CONTROL(IDC_LIST_DRAG, DLSZ_SIZE_X|DLSZ_SIZE_Y)
	//	DLGRESIZE_CONTROL(IDOK, DLSZ_MOVE_X)
	//END_DLGRESIZE_MAP()

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		MSG_WM_TIMER(OnTimer)
		MSG_WM_CLOSE(OnClose)
		MSG_WM_CONTEXTMENU(OnContextMenu)
		MESSAGE_HANDLER(WM_PAINT, OnPaint) // 메시지맵은 정의하되, 실제 함수는 선언하지 않아야한다.
		MESSAGE_HANDLER(WM_DESTROY, OnDestroy)
		COMMAND_ID_HANDLER_EX(ID_MENUITEM_TOPMOST,OnMenuTopmost)
		COMMAND_ID_HANDLER_EX(ID_MENUITEM_NOTOPMOST,OnMenuNoTopmost)
		MSG_WM_SYSCOMMAND(OnSysCommand)
		MESSAGE_HANDLER_EX(WM_SYSTEMTRAYICON, OnSystemTrayIcon)
		COMMAND_ID_HANDLER_EX(SC_RESTORE, OnScRestore)
		COMMAND_CODE_HANDLER_EX(BN_CLICKED, OnCommandCodeHandlerEX)
		//CHAIN_MSG_MAP(CDialogResize<CMainDlg>)    // CDialogResize클래스에의 체인
		REFLECT_NOTIFICATIONS()
	END_MSG_MAP()
	enum
	{
		WM_FIRST = WM_APP,
		WM_SYSTEMTRAYICON,
	};
public:
	//다이얼로그 이미지 저장소 클래스
	CDialogRepository DlgRepository;
	//스래드 생성 클래스(주 애니메이션 스래드)
	CAniThread thh;
	//스래드 생성 클래스(시계 애니메이션 스래드)
	CWatchThread watchthh;
	//이미지 Dll 로드 저장 클래스
	CInitResModule ModuleDll;
	//버튼 이미지 저장소
	CButtonRepository ButRepository;
	//시계 그리기 클래스
	CWatchDraw watch;
// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	//그리기
	void DoPaint(CDCHandle dc);
	void CloseDialog(int nVal);
	//팝업 컨텍스트 메뉴
	void OnContextMenu(HWND hWnd, CPoint pt);
	//윈도우 톱 설정 해제
	void OnMenuTopmost(UINT uNotifyCode, int nID, HWND hWndCtl);
	void OnMenuNoTopmost(UINT uNotifyCode, int nID, HWND hWndCtl);
	//버튼이 클릭 되었을 때
	void OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl);
	 void OnTimer(UINT_PTR nIDEvent);
	 void OnClose();
	 LRESULT OnSysCommand(UINT nCommand, CPoint);
	 LRESULT OnSystemTrayIcon(UINT, WPARAM wParam, LPARAM lParam);
	 LRESULT OnScRestore(UINT, INT, HWND);
	 void Close();
};
