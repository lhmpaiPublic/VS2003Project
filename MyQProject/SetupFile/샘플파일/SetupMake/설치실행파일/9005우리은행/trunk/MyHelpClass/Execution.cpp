
#include "stdAfx.h"

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CExecution::CExecution(void)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CExecution::~CExecution(void)
{
}
//--------------------------------------------------------------
//|
//|프로그램 종료 검사한다
//|
//---------------------------------------------------------------
struct ExitParam{HANDLE hProcess; HANDLE hEvent;};
BOOL CExecution::ExitExe(HANDLE& hprocess)
{
	ExitParam pm;
	pm.hProcess=hprocess;
	pm.hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	DWORD ThreadId=NULL;HANDLE  hThread=NULL;
	hThread = CreateThread(NULL, 0,ThreadProc, (PVOID)&pm, 0, &ThreadId);
	WaitForSingleObject(pm.hEvent,INFINITE);
	CloseHandle(hprocess); hprocess=NULL;
	return TRUE;
}
DWORD WINAPI CExecution::ThreadProc(LPVOID param)
{
	ExitParam* pm=(ExitParam*)param;
	DWORD ec=0;
	HANDLE hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	do
	{
		WaitForSingleObject(hEvent,100);
		GetExitCodeProcess(pm->hProcess, &ec);
	}
	while ( ec == STILL_ACTIVE );
	CloseHandle(hEvent);
	SetEvent(pm->hEvent);
	return 0;
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CExecution::ActiveExe(LPCSTR ex,BOOL bExitCode)
{
	static STARTUPINFO   sInfo;
	DWORD state;
	ZeroMemory(&sInfo, sizeof(STARTUPINFO));
	sInfo.cb                  = sizeof(STARTUPINFO); 
	/*sInfo.lpReserved      = NULL; 
	sInfo.lpReserved2    = NULL; 
	sInfo.cbReserved2   = 0; 
	sInfo.lpDesktop       = NULL; 
	sInfo.lpTitle             = NULL; */
	/*sInfo.dwX                = 0; 
	sInfo.dwY                = 0; 
	sInfo.dwFillAttribute  = 0; */
	sInfo.dwFlags          = STARTF_USESHOWWINDOW|STARTF_USESTDHANDLES; 
	sInfo.wShowWindow = SW_SHOW; 
	char ph[MAX_PATH];
	memset(ph,0,sizeof(TCHAR)*MAX_PATH);
	if(!_tcsrchr(ex,'\\'))
	{
		GetModuleFileName(0,ph,sizeof(TCHAR)*MAX_PATH);
		char * ActiveName =strrchr(ph,'\\');
		ActiveName++;
		strcpy(ActiveName,ex);
	}
	else
	{
		memcpy(ph,ex,_tcslen(ex));		
	}
	if(_SFILE::FindFileAndFolder(ph))
	{
		PROCESS_INFORMATION ProcessInfo; 
		BOOL b=::CreateProcess(ph, NULL, NULL, NULL, FALSE, 0, NULL,NULL, &sInfo, &ProcessInfo);
		if(b) 
		{
			WaitForInputIdle(ProcessInfo.hProcess, INFINITE);
			if(bExitCode)
			{
				WaitForSingleObject(ProcessInfo.hProcess, INFINITE);
				GetExitCodeProcess(ProcessInfo.hProcess, &state);
				if(state!=STILL_ACTIVE)
				{
					if(ProcessInfo.hProcess)
						CloseHandle( ProcessInfo.hProcess );
					if(ProcessInfo.hThread)
						CloseHandle( ProcessInfo.hThread );
				}
			}
			return TRUE;
		}			
	}
	_SFILE::logfile("16014");
	return FALSE;
}
//--------------------------------------------------------------
//|
//|컴퓨터 리붓 명령
//|
//---------------------------------------------------------------
BOOL CExecution::RebootComputer()
{
	DWORD ThreadId=NULL;HANDLE  hThread=NULL;
	hThread = CreateThread(NULL, 0,RebootThreadProc, (PVOID)NULL, NULL, &ThreadId);
	WaitForSingleObject(hThread,INFINITE);
	CloseHandle(hThread); hThread=NULL;
	return TRUE;
}
DWORD WINAPI CExecution::RebootThreadProc(LPVOID param)
{
	HANDLE hThreadToken;
	ImpersonateSelf( SecurityImpersonation );
	OpenThreadToken( GetCurrentThread(), TOKEN_ALL_ACCESS, TRUE, &hThreadToken );

	TOKEN_PRIVILEGES tkp; 
	LookupPrivilegeValue( NULL, SE_SYSTEMTIME_NAME, &tkp.Privileges[0].Luid );
	tkp.PrivilegeCount = 1;
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	AdjustTokenPrivileges( hThreadToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0 );

	ExitWindowsEx( EWX_SHUTDOWN | EWX_FORCE, 
		SHTDN_REASON_MAJOR_OPERATINGSYSTEM |
		SHTDN_REASON_MINOR_UPGRADE |
		SHTDN_REASON_FLAG_PLANNED ); 
	return 0;
}