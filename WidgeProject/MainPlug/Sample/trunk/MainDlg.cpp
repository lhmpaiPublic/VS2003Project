// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "MainDlg.h"
#include <dbt.h>
#include <atlstr.h>
#include ".\maindlg.h"

BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	return CWindow::IsDialogMessage(pMsg);
}

BOOL CMainDlg::OnIdle()
{
	static int num = 0;
	HDC dc = GetDC();
	CString str;
	str.Format(L"넘버:%d\n",num); 
	TextOut(dc,20,20,str,5);
	num++;
	return FALSE;
}
CMainDlg::CMainDlg():
m_bSilentMode(FALSE)
{
}
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();
	RegisterForDeviceNotifications(this->m_hWnd);
	// set icons
	HICON hIcon = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = (HICON)::LoadImage(_Module.GetResourceInstance(), MAKEINTRESOURCE(IDR_MAINFRAME), 
		IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
	SetIcon(hIconSmall, FALSE);

#ifdef _DEBUG
	m_bSilentMode=TRUE;
	ShowWindow(SW_HIDE);
#endif
	// register object for message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->AddMessageFilter(this);
	pLoop->AddIdleHandler(this);
	UIAddChildWindowContainer(m_hWnd);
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
//--------------------------------------------------------------
//|
//|장치가 들어오면 작동되는 함수
//|
//---------------------------------------------------------------
//BOOL CMainDlg::OnDeviceChange( UINT nEventType, DWORD dwData )
LRESULT CMainDlg::OnDeviceChange(UINT /*uMsg*/, WPARAM wParam, LPARAM lParam, BOOL& /*bHandled*/)
{
	PDEV_BROADCAST_HDR pDBH = NULL; 
	pDBH = (PDEV_BROADCAST_HDR)(DWORD_PTR)lParam ; //lParam입니다.
	switch(wParam) 
	{ 
	case DBT_DEVICEARRIVAL:
		{
			if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				PDEV_BROADCAST_DEVICEINTERFACE pp = (PDEV_BROADCAST_DEVICEINTERFACE)(DWORD_PTR)lParam;
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				PDEV_BROADCAST_VOLUME pp = (PDEV_BROADCAST_VOLUME)(DWORD_PTR)lParam;
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				PDEV_BROADCAST_DEVICEINTERFACE pp = (PDEV_BROADCAST_DEVICEINTERFACE)(DWORD_PTR)lParam;
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				PDEV_BROADCAST_VOLUME pp = (PDEV_BROADCAST_VOLUME)(DWORD_PTR)lParam;
			}
		}
		break; 
	}	
	return TRUE;
}

void CMainDlg::CloseDialog(int nVal)
{
	DestroyWindow();
	::PostQuitMessage(nVal);
}
void CMainDlg::OnWindowPosChanging(LPWINDOWPOS lpwndpos)
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if(m_bSilentMode)
		lpwndpos->flags&=~SWP_SHOWWINDOW;
	else
		lpwndpos->flags |= SWP_SHOWWINDOW;
}

//--------------------------------------------------------------
//|
//|스마트카드 OnDeviceChange 메시지 받기 위해 등록하는 부분
//|
//---------------------------------------------------------------
void CMainDlg::RegisterForDeviceNotifications(HWND hWnd)
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
}
LRESULT CMainDlg::OnTimer(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return 0;
}
