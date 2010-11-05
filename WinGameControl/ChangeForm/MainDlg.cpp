// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "MainDlg.h"

#define  MINTIME_CAMNAME  "m-table"
//#define  MINTIME_ONLINENAME  "AQ Online System"

BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN)
	{
		::SendMessage(hEx,WM_KEYDOWN,pMsg->wParam,0);
		return TRUE;
	}
	return CWindow::IsDialogMessage(pMsg);
}

BOOL CMainDlg::OnIdle()
{
	return FALSE;
}
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();

	// set icons
	HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
	SetIcon(hIconSmall, FALSE);
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);
	UIAddChildWindowContainer(m_hWnd);

	//============================================================================
	BOOL b = GetWindowHandle("",MINTIME_CAMNAME);
	if(b==FALSE)
	{
		MessageBox("m-table 컨트롤 대상을 찾지 못했다");
		SendMessage(WM_CLOSE);
		return FALSE;
	}
	CRect rc;
	GetWindowRect(&rc);
	int iX  = GetSystemMetrics(SM_CXSCREEN);
	int iY  = GetSystemMetrics(SM_CYSCREEN);
	SetWindowPos(NULL,(iX/2)-(rc.Width()/2),(iY/2)-(rc.Height()/2),rc.Width(), rc.Height(),SWP_SHOWWINDOW);
	return TRUE;
}
LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	pLoop->RemoveIdleHandler(this);

	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	CloseDialog(wID);
	return 0;
}

LRESULT CMainDlg::OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	CloseDialog(wID);
	return 0;
}

void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}


BOOL CMainDlg::GetWindowHandle(CString AqWinName, CString CamWinName)
{
	HWND tmpHwnd = FindWindow(NULL, NULL);
	while(tmpHwnd!=NULL)
	{
		if(::GetParent(tmpHwnd)==NULL) 
		{
			CWindow win = tmpHwnd;
			CString caption;
			win.GetWindowText(caption);
			//if(AqWinName.CompareNoCase(caption.Left(AqWinName.GetLength()))==0)
			//	hwin=tmpHwnd;
			if(CamWinName.CompareNoCase(caption.Left(CamWinName.GetLength()))==0)
				hEx=tmpHwnd;
		}
		tmpHwnd = ::GetWindow(tmpHwnd, GW_HWNDNEXT);
		if(hEx.IsWindow())
			return TRUE;
	}
	return FALSE;
}
void CMainDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch(nChar)
	{
	case VK_NUMPAD0:
		break;
	case VK_NUMPAD1:
		break;
	case VK_NUMPAD2:
		break;
	case VK_NUMPAD3:
		break;
	case VK_NUMPAD4:
		break;
	case VK_NUMPAD5:
		break;
	case VK_NUMPAD6:
		break;
	case VK_NUMPAD7:
		break;
	case VK_NUMPAD8:
		break;
	case VK_NUMPAD9:
		break;
	}
}