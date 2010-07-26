// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <dbt.h>
#include <atlstr.h>
#include "MainDlg.h"
#include "Explorer/ExplorerDlg.h"
#include ".\maindlg.h"


BOOL CMainDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message==WM_KEYDOWN)
	{
		_SFILE::logfile(_T("Keydown"));
	}
	else if(pMsg->message==WM_LBUTTONDOWN)
	{
		_SFILE::logfile(_T("Lbuttondown"));
	}
	return CWindow::IsDialogMessage(pMsg);
}
static int idleloop=0;
BOOL CMainDlg::OnIdle()
{
	return TRUE;
}

CMainDlg::CMainDlg():
m_bSilentMode(FALSE)
{
}
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	CRgn rg;
	// center the dialog on the screen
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

	CenterWindow();
	RegisterForDeviceNotifications(this->m_hWnd);

	CToolTipCtrl tooltip;
	tooltip.Create(m_hWnd, NULL, NULL, TTS_BALLOON);
	tooltip.Activate(TRUE);
	tooltip.SetTitle(1, _T("풍선 툴 팁"));
	// 버튼 컨트롤의 툴 팁 정보를 툴 팁 컨트롤에 추가
	CToolInfo tiBtn(TTF_SUBCLASS,GetDlgItem(IDOK), 0, NULL, _T("풍선 툴 팁의 샘플"));
	tooltip.AddTool(tiBtn);

	/*HMODULE hImage  = LoadLibrary(_T("MyQDll.dll"));
	if(hImage)
	{
		lod.ImageLoad(hImage,723,_T("IMAGE"));
		FreeLibrary(hImage); hImage=NULL;
	}*/
	subok.SubclassWindow(GetDlgItem(IDOK));
	subok.init();
	lod.ImagefileLoad(_T("Screensaver.jpg"));
	initscd.init();
	//DlgResize_Init() //리사이징 함수 다이얼로그
	_SFILE::logfile(_T("콘솔 출력"));
	return TRUE;
}

LRESULT CMainDlg::OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// unregister message filtering and idle updates
	CMessageLoop* pLoop = _Module.GetMessageLoop();
	ATLASSERT(pLoop != NULL);
	pLoop->RemoveMessageFilter(this);
	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add validation code 
	/*if(dlg)
	{
		dlg->DestroyWindow();
		delete dlg;
	}
	if(dlg2)
	{
		dlg2->DestroyWindow();
		delete dlg2;
	}*/
	CButton pChkBox = GetDlgItem(IDC_CHECK1);
	int ChkState = pChkBox.GetCheck();
	switch(ChkState)
	{
	case BST_UNCHECKED:  //체크해제
		break;
	case BST_CHECKED:   //체크
		{
		}break;
	case BST_INDETERMINATE:  // 회색으로 되어 있을 경우
		{

		}break;
	}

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
				//CString VPID = _AQDEFO::SCDeviceInfoAdd(pp->dbcc_name);
				_SCARD->TakeSCardInfo();
				_SCARD->LoadSCardInfo();
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) 
			{
				PDEV_BROADCAST_VOLUME pp = (PDEV_BROADCAST_VOLUME)(DWORD_PTR)lParam;
			}
		}break; 
	case DBT_DEVICEREMOVECOMPLETE:
		{
			if(pDBH->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) //요 파라메타에 따라 시리얼, 페러럴,네트웍장치등 
			{
				PDEV_BROADCAST_DEVICEINTERFACE pp = (PDEV_BROADCAST_DEVICEINTERFACE)(DWORD_PTR)lParam;
				_SCARD->TakeSCardInfo();
				_SCARD->LoadSCardInfo();
			}
			if(pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME) // 메모리 장치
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

void CMainDlg::DoPaint(CDCHandle dc)
{
	// 여기서 뭔가를 실제로 그려준다.
	RECT rc;
	//GetWindowRect(&rc);
	rc.bottom=500;
	rc.left = 0;
	rc.right = 500;
	rc.top = 0;
	lod.Draw(dc.m_hDC,rc);

/*	HDC hdc;
	CWindow wd = GetDlgItem(IDOK);
	hdc=wd.GetDC();
	lod.Draw(hdc);
	wd.ReleaseDC(hdc);hdc = NULL;

	wd = GetDlgItem(IDC_CHECK1);
	hdc=wd.GetDC();
	lod.Draw(hdc);
	wd.ReleaseDC(hdc);hdc = NULL;*/
}