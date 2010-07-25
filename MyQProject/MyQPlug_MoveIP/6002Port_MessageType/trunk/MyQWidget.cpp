// MyQWidget.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "stdafx.h"
#include "MyQWidget.h"
#include "MyQWidgetDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMyQWidgetApp

BEGIN_MESSAGE_MAP(CMyQWidgetApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()


// CMyQWidgetApp 생성
CMyQWidgetApp::CMyQWidgetApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}


// 유일한 CMyQWidgetApp 개체입니다.

CMyQWidgetApp theApp;


// CMyQWidgetApp 초기화

BOOL CMyQWidgetApp::InitInstance()
{
	HWND tohwnd=FindWindow("MyQ", NULL);
	if(tohwnd)
	{
		return FALSE;
	}
	WNDCLASS wc;
	::GetClassInfo(AfxGetInstanceHandle(),_T("#32770"),&wc);
	wc.lpszClassName=_T("MyQ");
	AfxRegisterClass(&wc);

	if (!InitATL())
		return FALSE;
	// 응용 프로그램 매니페스트가 ComCtl32.dll 버전 6 이상을 사용하여 비주얼 스타일을
	// 사용하도록 지정하는 경우, Windows XP 상에서 반드시 InitCommonControls()가 필요합니다. 
	// InitCommonControls()를 사용하지 않으면 창을 만들 수 없습니다.
	InitCommonControls();
	CWinApp::InitInstance();
	AfxEnableControlContainer();

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("MyQWidget"));

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	CMyQWidgetDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)                                                                                                                                                                              
	{
		// TODO: 여기에 대화 상자가 확인을 눌러 없어지는 경우 처리할
		// 코드를 배치합니다.
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: 여기에 대화 상자가 취소를 눌러 없어지는 경우 처리할
		// 코드를 배치합니다.
	}
	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고
	// 응용 프로그램을 끝낼 수 있도록 FALSE를 반환합니다.
	return FALSE;
}
CMyQWidgetModule _Module;

BEGIN_OBJECT_MAP(ObjectMap)
END_OBJECT_MAP()
LONG CMyQWidgetModule::Unlock()
{
	AfxOleUnlockApp();
	return 0;
}

LONG CMyQWidgetModule::Lock()
{
	AfxOleLockApp();
	return 1;
}
LPCTSTR CMyQWidgetModule::FindOneOf(LPCTSTR p1, LPCTSTR p2)
{
	while (*p1 != NULL)
	{
		LPCTSTR p = p2;
		while (*p != NULL)
		{
			if (*p1 == *p)
				return CharNext(p1);
			p = CharNext(p);
		}
		p1++;
	}
	return NULL;
}

BOOL CMyQWidgetApp::InitATL()
{
	m_bATLInited = TRUE;

	//#if _WIN32_WINNT >= 0x0400
	//	HRESULT hRes = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	//#else
	HRESULT hRes = CoInitialize(NULL);
	//#endif

	if (FAILED(hRes))
	{
		m_bATLInited = FALSE;
		return FALSE;
	}
	GUID guid;
	_Module.Init(ObjectMap, AfxGetInstanceHandle(), &guid);
	_Module.dwThreadID = GetCurrentThreadId();

	LPTSTR lpCmdLine = GetCommandLine(); //this line necessary for _ATL_MIN_CRT
	TCHAR szTokens[] = _T("-/");

	BOOL bRun = TRUE;
	LPCTSTR lpszToken = _Module.FindOneOf(lpCmdLine, szTokens);
	while (lpszToken != NULL)
	{
		if (lstrcmpi(lpszToken, _T("UnregServer"))==0)
		{
			_Module.UpdateRegistryFromResource(IDR_REGISTRY, FALSE);
			_Module.UnregisterServer(TRUE); //TRUE means typelib is unreg'd
			bRun = FALSE;
			break;
		}
		if (lstrcmpi(lpszToken, _T("RegServer"))==0)
		{
			_Module.UpdateRegistryFromResource(IDR_REGISTRY, TRUE);
			_Module.RegisterServer(TRUE);
			bRun = FALSE;
			break;
		}
		lpszToken = _Module.FindOneOf(lpszToken, szTokens);
	}

	if (!bRun)
	{
		m_bATLInited = FALSE;
		_Module.Term();
		CoUninitialize();
		return FALSE;
	}

	hRes = _Module.RegisterClassObjects(CLSCTX_LOCAL_SERVER, 
		REGCLS_MULTIPLEUSE);
	if (FAILED(hRes))
	{
		m_bATLInited = FALSE;
		CoUninitialize();
		return FALSE;
	}	

	return TRUE;

}
int CMyQWidgetApp::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	if (m_bATLInited)
	{
		_Module.RevokeClassObjects();
		_Module.Term();
		CoUninitialize();
	}
	CString tstr=_SFILE::ProgramPathMake("AnyMyQWidget\\MyQ.ini");
	if(_SFILE::FindProgramFile(tstr))
	{
		CBIniFile ini(tstr);
		ini.ini_Activecooperupdate("");
	}
	return CWinApp::ExitInstance();
}
