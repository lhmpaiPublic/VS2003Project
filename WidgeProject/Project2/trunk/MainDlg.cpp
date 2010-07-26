// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "MainDlg.h"

#define  MAINCLOSE_DELAYTIME  11
BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	BOOL b = IsDialogMessage(pMsg);
	if(pMsg->message==WM_KEYDOWN&&pMsg->wParam==VK_RETURN)
	{
		_SFILE::logfile("enter키");
	}
	return b;
}

//BOOL CMainDlg::OnIdle()
//{
//	return TRUE;
//}
//BOLD_FONTTYPE, ITALIC_FONTTYPE, PRINTER_FONTTYPE,
//
//REGULAR_FONTTYPE, SCREEN_FONTTYPE, SIMULATED_FONTTYPE

LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	//pLoop->AddIdleHandler(this);

	// set icons
	HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
	SetIcon(hIconSmall, FALSE);

	//리소스 dll를 로드한다
	ModuleDll.initModule(".\\ResDll\\ResModule.dll");
	//버튼 저장소 초기화 및 로딩
	ButRepository.init();
	//다이얼로그 저장소 초기화 및 로딩
	DlgRepository.init();
	//애니메이션 스래드 클래스
	thh.init(m_hWnd,&DlgRepository,&ButRepository);
	// 시계 애니메이션 스래드 클래스
	watch.InitWatchdraw(m_hWnd,&DlgRepository,&ButRepository,5301);
	watchthh.init();
	//스래드 호출 등록
	watchthh.SetMamber((WatchInterface*) &watch);

	ZeroMemory(&m_NotifyIconData, sizeof m_NotifyIconData);
//	UIAddChildWindowContainer(m_hWnd);

	// 다이얼로그 리사이즈 초기화
//	DlgResize_Init(true, true, WS_THICKFRAME | WS_MAXIMIZEBOX | WS_CLIPCHILDREN);
	if(!m_NotifyIconData.cbSize)
	{
		m_NotifyIconData.cbSize = NOTIFYICONDATAA_V1_SIZE;
		m_NotifyIconData.hWnd = m_hWnd;
		m_NotifyIconData.uID = 1;
		m_NotifyIconData.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
		m_NotifyIconData.uCallbackMessage = WM_SYSTEMTRAYICON;
		//m_NotifyIconData.hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));
		m_NotifyIconData.hIcon  = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);				
		CString sWindowText;
		GetWindowText(sWindowText);
		_tcscpy(m_NotifyIconData.szTip, sWindowText);
		if(!Shell_NotifyIcon(NIM_ADD, &m_NotifyIconData))
		{
		}
	}
	return TRUE;
}
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	if(m_NotifyIconData.cbSize)
	{
		Shell_NotifyIcon(NIM_DELETE, &m_NotifyIconData);
		ZeroMemory(&m_NotifyIconData, sizeof m_NotifyIconData);
	}

	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	//pLoop->RemoveIdleHandler(this);
	return 0;
}

void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
void CMainDlg::OnContextMenu(HWND hWnd, CPoint pt)
{
	// [Shift]+[F10]키가 밀렸을 경우는 좌표를 클라이언트 영역의 좌상으로 설정
	if(pt.x == -1 && pt.y == -1){
		pt.SetPoint(0, 0);
		ClientToScreen(&pt);
	}
	// 좌표가 클라이언트 영역내의 경우만 pop-up menu를 표시
	CRect rc;
	GetClientRect(&rc);
	ClientToScreen(&rc);
	if(rc.PtInRect(pt))
	{
		CMenu menuPopup;
		menuPopup.CreatePopupMenu();
		menuPopup.AppendMenu(MF_STRING, ID_MENUITEM_TOPMOST, _T("윈도우 최상위 설정"));
		menuPopup.AppendMenu(MF_SEPARATOR);
		menuPopup.AppendMenu(MF_STRING, ID_MENUITEM_NOTOPMOST, _T("윈도우 최상위 해제"));
		menuPopup.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_LEFTBUTTON, pt.x, pt.y, m_hWnd);
	}
	else
	{
		SetMsgHandled(false);
	}
}
void CMainDlg::OnMenuTopmost(UINT uNotifyCode, int nID, HWND hWndCtl)
{
	SetWindowPos(HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW);
}
void CMainDlg::OnMenuNoTopmost(UINT uNotifyCode, int nID, HWND hWndCtl)
{
	SetWindowPos(HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW);
}
void CMainDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent)
	{
	case 1:
		break;
	case 2: 
		break;
	case MAINCLOSE_DELAYTIME:
		{
			if(thh.GetDone()&&watchthh.GetDone())
			{
				PostMessage(WM_CLOSE);	KillTimer(MAINCLOSE_DELAYTIME);
			}
		}
		break;
	}
}
void CMainDlg::Close()
{
	thh.Release();
	watchthh.Release();
	CloseDialog(0);
}
void CMainDlg::OnClose()
{
	Close();
}
// WM_PAINT메세지 핸들러

void CMainDlg::DoPaint(CDCHandle dc)
{
	watch.DrawPaint(dc);
}
void CMainDlg::OnCommandCodeHandlerEX(UINT uNotifyCode, int nID, CWindow wndCtl)
{
	switch(nID)
	{
	case IDC_SUBBUTTON_4:
		{
			thh.Loopbrack();
			watchthh.Loopbrack();
			SetTimer(MAINCLOSE_DELAYTIME,10,NULL);
		}
		break;
	}
}
LRESULT CMainDlg::OnSysCommand(UINT nCommand, CPoint)
{
	switch(nCommand)
	{
	case SC_MINIMIZE:
		if(!m_NotifyIconData.cbSize)
		{
			m_NotifyIconData.cbSize = NOTIFYICONDATAA_V1_SIZE;
			m_NotifyIconData.hWnd = m_hWnd;
			m_NotifyIconData.uID = 1;
			m_NotifyIconData.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
			m_NotifyIconData.uCallbackMessage = WM_SYSTEMTRAYICON;
			//m_NotifyIconData.hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));
			m_NotifyIconData.hIcon  = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);				
			CString sWindowText;
			GetWindowText(sWindowText);
			_tcscpy(m_NotifyIconData.szTip, sWindowText);
			if(!Shell_NotifyIcon(NIM_ADD, &m_NotifyIconData))
			{
				SetMsgHandled(FALSE);
				return 0;
			}
		}
		ShowWindow(SW_HIDE);
		break;
	default:
		SetMsgHandled(FALSE);
	}
	return 0;
}
LRESULT CMainDlg::OnSystemTrayIcon(UINT, WPARAM wParam, LPARAM lParam)
{
	ATLASSERT(wParam == 1);
	switch(lParam)
	{
	case WM_LBUTTONDBLCLK:
		SendMessage(WM_COMMAND, SC_RESTORE);
		break;
	case WM_RBUTTONUP:
		{
			SetForegroundWindow(m_hWnd);
			CPoint Position;
			ATLVERIFY(GetCursorPos(&Position));
			CMenu menuPopup;
			menuPopup.CreatePopupMenu();
			menuPopup.AppendMenu(MF_STRING, ID_MENUITEM_TOPMOST, _T("윈도우 최상위 설정"));
			menuPopup.AppendMenu(MF_SEPARATOR);
			menuPopup.AppendMenu(MF_STRING, ID_MENUITEM_NOTOPMOST, _T("윈도우 최상위 해제"));
			menuPopup.TrackPopupMenu(TPM_LEFTALIGN | TPM_TOPALIGN | TPM_LEFTBUTTON, Position.x, Position.y, m_hWnd);
		}
		break;
	}
	return 0;
}
LRESULT CMainDlg::OnScRestore(UINT, INT, HWND)
{
	if(m_NotifyIconData.cbSize)
	{
		Shell_NotifyIcon(NIM_DELETE, &m_NotifyIconData);
		ZeroMemory(&m_NotifyIconData, sizeof m_NotifyIconData);
	}
	ShowWindow(SW_SHOW);
	BringWindowToTop();
	return 0;
}