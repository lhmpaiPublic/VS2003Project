// AQWidget.cpp : main source file for AQWidget.exe
//

#include "stdafx.h"
#include "MainDlg.h"
#include <atliface.h>
CAppModule _Module;

class cCustomMessageLoop : public CMessageLoop
{
public:
	virtual BOOL OnIdle(int nIdleCount)
	{
		CMessageLoop::OnIdle(nIdleCount);
		// 리턴값이 중요하다! CMessageLoop::OnIdle 함수는 기본적으로 FALSE를 반환한다.
		return TRUE; 
	}
};
int Run(LPTSTR /*lpstrCmdLine*/ = NULL, int nCmdShow = SW_SHOWDEFAULT)
{
	HWND h = FindWindow(_T("AnyWidgetMain"),NULL);
	if(h)
	{
		_SFILE::logfile(_T("중복 실행"));
	}
	WNDCLASS wc;
	::GetClassInfo(_Module.GetModuleInstance(),_T("#32770"),&wc);
	wc.lpszClassName=_T("AnyWidgetMain");
	::RegisterClass(&wc);
	cCustomMessageLoop theLoop;
	_Module.AddMessageLoop(&theLoop);
	CMainDlg dlgMain;
	if(dlgMain.Create(NULL) == NULL)
	{
		ATLTRACE(_T("Main dialog creation failed!\n"));
		return 0;
	}

	dlgMain.ShowWindow(nCmdShow);
	int nRet = theLoop.Run();
	_Module.RemoveMessageLoop();
	return nRet;
}
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPTSTR lpstrCmdLine, int nCmdShow)
{
	HRESULT hRes = ::CoInitialize(NULL);
// If you are running on NT 4.0 or higher you can use the following call instead to 
// make the EXE free threaded. This means that calls come in on a random RPC thread.
//	HRESULT hRes = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
	ATLASSERT(SUCCEEDED(hRes));

	// this resolves ATL window thunking problem when Microsoft Layer for Unicode (MSLU) is used
	::DefWindowProc(NULL, 0, 0, 0L);

	AtlInitCommonControls(ICC_BAR_CLASSES);	// add flags to support other controls

#ifdef _DEBUG
	if (!AllocConsole())
	{
		ATLTRACE(_T("Failed to create the console!"));
		return 0;
	}
#endif
	GUID guid;
	//hRes = _Module.Init(NULL, hInstance);
	hRes = _Module.Init(NULL, hInstance, &guid);
	ATLASSERT(SUCCEEDED(hRes));

	int nRet = Run(lpstrCmdLine, nCmdShow);
	_Module.Term();
	::CoUninitialize();

	return nRet;
}
