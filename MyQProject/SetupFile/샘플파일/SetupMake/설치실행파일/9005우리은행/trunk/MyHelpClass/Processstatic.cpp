
#include "stdAfx.h"
#include <tlhelp32.h>

CString CProcessstatic::OSversion="";
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CProcessstatic::CProcessstatic(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CProcessstatic::~CProcessstatic(void)
{
}
//--------------------------------------------------------------
//|
//|프로세서를 죽인다
//|
//---------------------------------------------------------------
BOOL CProcessstatic::ProcessKill(CString strProcessName)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	if (Process32First(hProcessSnap, &pe32)) 
	{ 
		BOOL          bCurrent = FALSE; 
		MODULEENTRY32 me32       = {0}; 

		do 
		{ 
			bCurrent = KillProcessModule(pe32.th32ProcessID,strProcessName);
			if(bCurrent) 
			{ 
				if(bCurrent==2)
				{
					Sleep(1000); KillProcessModule(pe32.th32ProcessID,strProcessName);
				}
				CloseHandle (hProcessSnap); 
				return TRUE;
			} 
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return FALSE;
}
//--------------------------------------------------------------
//|
//|프로세스모듈을 찾는다(동일한 프로세스가 있으면 TRUE, 아니면 FALSE)
//|
//---------------------------------------------------------------
BOOL CProcessstatic::GetProcessModule(DWORD dwPID, CString sProcessName)
{
	HANDLE        hModuleSnap = NULL; 
	MODULEENTRY32 me32        = {0}; 
	hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwPID); 

	if (hModuleSnap == (HANDLE)-1) 
		return FALSE; 
	me32.dwSize = sizeof(MODULEENTRY32); 
	//해당 프로세스의 모듈리스트를 루프로 돌려서 프로세스이름과 동일하면 
	//true를 리턴한다.
	if(Module32First(hModuleSnap, &me32)) 
	{ 
		do 
		{ 
			if(me32.szModule == sProcessName)
			{ 
				CloseHandle (hModuleSnap); 
				return TRUE;
			} 
		} 
		while(Module32Next(hModuleSnap, &me32)); 
	} 
	CloseHandle (hModuleSnap); 
	return FALSE;
}
//--------------------------------------------------------------
//|
//|프로세스를 죽이는 TerminateProcess
//|
//---------------------------------------------------------------
BOOL CProcessstatic::KillProcessModule(DWORD dwPID, CString sProcessName)
{
	HANDLE        hModuleSnap = NULL; 
	MODULEENTRY32 me32        = {0}; 
	hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwPID); 

	if (hModuleSnap == (HANDLE)-1) 
		return (FALSE); 

	me32.dwSize = sizeof(MODULEENTRY32); 
	//해당 프로세스의 모듈리스트를 루프로 돌려서 프로세스이름과 동일하면 
	//true를 리턴한다.
	if(Module32First(hModuleSnap, &me32)) 
	{ 
		do 
		{ 
			if(me32.szModule == sProcessName)
			{
				HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwPID); 
				if(hProcess)
				{
					if(TerminateProcess(hProcess, 0))
					{
						_RUN::ExitExe(hProcess);
						CloseHandle (hModuleSnap); 			return TRUE;
					}					
				}
				CloseHandle (hModuleSnap); 		return 2;
			} 
		} 
		while(Module32Next(hModuleSnap, &me32)); 
	} 
	CloseHandle (hModuleSnap); 
	return FALSE;
}
//--------------------------------------------------------------
//|
//|프로세스가 있는가
//|
//---------------------------------------------------------------
bool CProcessstatic::ExistProcess(CString strProcessName)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	if (Process32First(hProcessSnap, &pe32)) 
	{ 
		BOOL          bCurrent = FALSE; 
		MODULEENTRY32 me32       = {0}; 

		do 
		{ 
			bCurrent =(BOOL) GetProcessModule(pe32.th32ProcessID,strProcessName);
			if(bCurrent) 
			{ 
				CloseHandle (hProcessSnap); 
				return true;
			} 
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return false;
}
//--------------------------------------------------------------
//|
//|실행중인 프로세스가핸들 리턴
//|
//---------------------------------------------------------------
HANDLE CProcessstatic::ProcessHandle(CString strProcessName)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	HANDLE hnd=NULL;
	if (Process32First(hProcessSnap, &pe32)) 
	{ 
		BOOL          bCurrent; 
		MODULEENTRY32 me32       = {0}; 

		do 
		{ 
			bCurrent = GetProcessModule(pe32.th32ProcessID,strProcessName);
			if(bCurrent) 
			{
				hnd=OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID);
				CloseHandle (hProcessSnap); 
				return hnd;
			} 
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return NULL;
}
//--------------------------------------------------------------
//|
//|프로세스 목록 중에 있으면 모두 죽인다
//|
//---------------------------------------------------------------
bool CProcessstatic::ExistKillProcess(std::deque<CString> dat)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	BOOL          bCurrent = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	if (Process32First(hProcessSnap, &pe32)) 
	{ 

		MODULEENTRY32 me32       = {0}; 

		do 
		{ 
			for(int i=0; i< (int)dat.size(); i++)
			{
				bCurrent = FALSE;
				bCurrent = KillProcessModule(pe32.th32ProcessID,dat[i]);
				if(bCurrent) 
				{ 
					if(bCurrent==2)
					{
						Sleep(1000); KillProcessModule(pe32.th32ProcessID,dat[i]);
					}
				} 
			}
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return false;
}
//--------------------------------------------------------------
//|
//|프로세스 목록이 하나라도 있으면 true, 아니면 false
//|
//---------------------------------------------------------------
bool CProcessstatic::FindProcess(std::deque<CString> dat)
{
	HANDLE         hProcessSnap = NULL; 
	BOOL           bRet      = FALSE; 
	BOOL          bCurrent = FALSE; 
	PROCESSENTRY32 pe32      = {0}; 
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); 

	if (hProcessSnap == (HANDLE)-1) 
		return false;

	pe32.dwSize = sizeof(PROCESSENTRY32); 
	//프로세스가 메모리상에 있으면 첫번째 프로세스를 얻는다
	if (Process32First(hProcessSnap, &pe32)) 
	{ 

		MODULEENTRY32 me32       = {0}; 

		do 
		{
			for(int i=0; i< (int)dat.size(); i++)
			{
				bCurrent = FALSE;
				bCurrent = (BOOL)GetProcessModule(pe32.th32ProcessID,dat[i]);
				if(bCurrent) 
				{ 
					CloseHandle (hProcessSnap); 
					return true;
				} 
			}
		} 
		while (Process32Next(hProcessSnap, &pe32)); //다음 프로세스의 정보를 구하여 있으면 루프를 돈다.
	} 
	CloseHandle (hProcessSnap); 
	return false;
}
//--------------------------------------------------------------
//|
//|자기자신보다 권한이 높은 곳에서 권한이 낮은 곳의 메시지를 받기 위해서 등록하는 함수
//|
//---------------------------------------------------------------
typedef BOOL (WINAPI *PFNCHANGEWINDOWMESSAGEFILTER)(UINT message,DWORD dwFlag);

BOOL CProcessstatic::AddMessageFilter(UINT* pMessages,int count)
{
	HMODULE hUser32 = NULL;
	PFNCHANGEWINDOWMESSAGEFILTER pfnChangeWindowMessageFilter = NULL;
	BOOL bRet = TRUE, bChangeFilter = FALSE;
	int i = 0;

	hUser32 = ::LoadLibrary("USER32.DLL");
	if(hUser32) {
		pfnChangeWindowMessageFilter = (PFNCHANGEWINDOWMESSAGEFILTER)GetProcAddress((HINSTANCE)hUser32,"ChangeWindowMessageFilter");
		if(pfnChangeWindowMessageFilter) {
			for(int i = 0; i<count; i++) {
				if(pMessages[i] == NULL) {
					break;                                        
				}
				bChangeFilter = pfnChangeWindowMessageFilter(pMessages[i],1);
				if(bChangeFilter == FALSE) {
					bRet = FALSE;
				}
			}
		}
	}
	return bRet;
}
//--------------------------------------------------------------
//|
//|프로그램이 실행되고 있는 운영체제가 VISTA인지 알아보는 함수
//|
//---------------------------------------------------------------
BOOL CProcessstatic::GetWidowsVersion(CString ver)
{
	if(OSversion.Compare(ver)==0)
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|윈도우 버전 세팅
//|
//---------------------------------------------------------------
BOOL CProcessstatic::WindowsVersion()
{
	OSVERSIONINFO osv;
	ZeroMemory(&osv,sizeof(OSVERSIONINFO));
	osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	if(GetVersionEx(&osv))
	{
		OSversion=osv.dwMajorVersion == 6 ? "VISTA":osv.dwMajorVersion == 5?"XP":"";
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|메모리 창 지우기
//|
//---------------------------------------------------------------
BOOL CProcessstatic::KillWndMemory(char root)
{
	BOOL b=FALSE;
	HWND d=NULL;
	char WinName[64];
	sprintf(WinName,"SmartMemory (%c:)", root);
	d = FindWindow(NULL, WinName);
	if(d)
	{
		SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0);b=TRUE;
	}
	else
	{
		sprintf(WinName,"이동식 디스크 (%c:)", root);
		d = FindWindow(NULL, WinName);
		if(d)
		{
			SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0); b=TRUE;
		}
		else
		{
			sprintf(WinName,"%c:\\", root);
			d = FindWindow(NULL, WinName);
			if(d)
			{
				SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0);b=TRUE;
			}
		}

	}
	return b;
}
//--------------------------------------------------------------
//|
//|시스템 창 지우기
//|
//---------------------------------------------------------------
BOOL CProcessstatic::KillSystemWindow(CString sysname)
{
	HWND d=NULL;
	char WinName[64];
	if(sysname.Compare("자동 실행")==0&&(_PROC::GetWidowsVersion("VISTA")))
	{
		d = FindWindow(NULL, WinName);
		if(d)
			SendNotifyMessage(d, WM_SYSCOMMAND, SC_CLOSE, 0);
	}
	else if(sysname.Compare("시스템 설정 변경")==0)
	{
		d = FindWindow(NULL, WinName);
		if(d)
		{
			CButton* pBut =(CButton*) CWnd::FindWindowEx(d,NULL,"Button","아니오(&N)");
			pBut->SendMessage(BM_CLICK,0,0); 
		}
	}
	return TRUE;
}