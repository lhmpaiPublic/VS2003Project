
#include "stdAfx.h"
//#include <ShlObj.h>
#include <Dbt.h>
//#include <Shlwapi.h>
//#include <WtsApi32.h>
//#include <TlHelp32.h>
#include <UserEnv.h>
//#include <direct.h>
#include <algorithm>
using namespace std;


///GUID 링크
#include <initguid.h>
//#pragma comment(lib, "rpcrt4.lib")  

DEFINE_GUID(  USB_GUID, 0x36FC9E60, 0xC465, 0x11CF, 0x80, 0x56,0x44, 0x45,0x53,0x54,0x00,0x00);
//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CStaticMyFile::CStaticMyFile(void)
{

}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CStaticMyFile::~CStaticMyFile(void)
{
}
//--------------------------------------------------------------
//|
//| WindowFromProcessID 함수의 콜백
//|
//---------------------------------------------------------------
BOOL CALLBACK CStaticMyFile::EnumWindowsProc(HWND hWindow, PIDANDHWND *lParam)
{
	char sClass[513] = { 0, };
	char sCaption[1025] = { 0, };

	DWORD pId;

	GetClassName( hWindow, sClass, 512 );
	if( strcmp( sClass, lParam->clsname.c_str() ) == 0 ) //class이름이 같은지 확인
	{
		GetWindowThreadProcessId(hWindow,&pId);
		if(pId==lParam->pID)                            // 같은 process인지 확인
		{
			lParam->hWindow = hWindow;
			return FALSE;
		}
	}

	return true;

}
//--------------------------------------------------------------
//|
//| 클래스네임과 프로세서 id로 프로세서를 찾아서 CWnd* 형을 넘겨준다
//|
//---------------------------------------------------------------
CWnd* CStaticMyFile::WindowFromProcessID(DWORD pID,string sClsname)
{
	PIDANDHWND Param;
	Param.pID     = pID;
	Param.hWindow = 0;
	Param.clsname=sClsname;
	EnumWindows((WNDENUMPROC)EnumWindowsProc, (LPARAM)&Param);
	return CWnd::FromHandle(Param.hWindow);

}


#include <tlhelp32.h>
//--------------------------------------------------------------
//|
//|프로세서를 죽인다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::ProcessKill(CString strProcessName)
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
BOOL CStaticMyFile::GetProcessModule(DWORD dwPID, CString sProcessName)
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
BOOL CStaticMyFile::KillProcessModule(DWORD dwPID, CString sProcessName)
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
						ExitExe(hProcess);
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
//|프로그램 실행시 자동 실행할수 있도록 레지스트리 등록한다
//|
//---------------------------------------------------------------
void CStaticMyFile::CreateRegRun(LPCTSTR regValueName, const char* pBuffer)
{
	HKEY hkey;
	RegOpenKeyEx(HKEY_LOCAL_MACHINE,_T("Software\\Microsoft\\Windows\\CurrentVersion\\Run"),0,KEY_ALL_ACCESS,&hkey);
	RegSetValueEx(hkey, regValueName, 0, REG_SZ, (const unsigned char*)pBuffer, (DWORD)strlen(pBuffer));
	RegCloseKey(hkey);
}
//--------------------------------------------------------------
//|
//|레지스트리 저장소를 만들거나 연다
//|
//---------------------------------------------------------------
HKEY CStaticMyFile::CreateWriteKey(HKEY KeyOp, LPCTSTR subkey, BYTE opt)
{

	HKEY key;
	DWORD dwDisp;
	DWORD sam;
	switch(opt)
	{
	case 0: sam=REG_OPTION_RESERVED;	break;
	case 1:sam=REG_OPTION_NON_VOLATILE;		break;
	case 2:sam=REG_OPTION_VOLATILE;		break;
	case 3:sam=REG_OPTION_CREATE_LINK;		break;
	case 4: sam=REG_OPTION_BACKUP_RESTORE;	break;
	case 5:sam=REG_OPTION_OPEN_LINK;		break;
	case 6:sam=REG_LEGAL_OPTION;		break;
	}
	if(KeyOp)
		RegCreateKeyEx( KeyOp, subkey, 0, NULL,	sam, KEY_WRITE, NULL,	&key, &dwDisp );
	return key;
}
//--------------------------------------------------------------
//|
//|열린 리지스트리에 쓴다
//|
//---------------------------------------------------------------
void CStaticMyFile::SetHkeyWriteStringData(HKEY Key, LPCTSTR valuename, LPBYTE lpData, BYTE keyclose)
{
	if(Key)
	{
		RegSetValueEx(Key, valuename, 0, REG_SZ, (LPBYTE)lpData, (DWORD)strlen(valuename)+1);
	}
	if(keyclose) RegCloseKey(Key);
	return;
}
//--------------------------------------------------------------
//|
//|위 두함수를 합친함수 이다 사용방법은 잘...
//|
//---------------------------------------------------------------
HKEY CStaticMyFile::CreateKeyWriteString(HKEY& Key, LPCTSTR valuename, LPBYTE lpData, BYTE keyclose, HKEY KeyOp, LPCTSTR subkey,BYTE opt)
{
	HKEY createkey=Key;
	DWORD dwDisp;
	DWORD sam;
	
	if(KeyOp)
	{
		RegCloseKey(createkey); createkey=NULL;;
		switch(opt)
		{
		case 0: sam=REG_OPTION_RESERVED;	break;
		case 1:sam=REG_OPTION_NON_VOLATILE;		break;
		case 2:sam=REG_OPTION_VOLATILE;		break;
		case 3:sam=REG_OPTION_CREATE_LINK;		break;
		case 4: sam=REG_OPTION_BACKUP_RESTORE;	break;
		case 5:sam=REG_OPTION_OPEN_LINK;		break;
		case 6:sam=REG_LEGAL_OPTION;		break;
		}
		RegCreateKeyEx( KeyOp, subkey, 0, NULL,	sam, KEY_WRITE, NULL, &createkey, &dwDisp );
	}
	if(createkey)
	{
		RegSetValueEx(createkey, valuename, 0, REG_SZ, (LPBYTE)lpData, (DWORD)strlen(valuename)+1);
	}
	if(keyclose){	RegCloseKey(createkey); createkey=NULL;}
	Key=createkey;
	return createkey;
}
//--------------------------------------------------------------
//|
//|레지스트리에 등록된 스트링값을 가지고 온다
//|
//---------------------------------------------------------------
CString CStaticMyFile::GetHkeyReadStringData(HKEY LKey, LPCTSTR subkey, LPCTSTR valuename)
{
	TCHAR keydata[256];
	CString returnvalue;
	DWORD dwType = REG_SZ;
	DWORD dwSize=sizeof(keydata);
	HKEY hKey;
	LONG lResult = RegOpenKeyEx(LKey,subkey, 0 , KEY_READ , &hKey);
	if (lResult == ERROR_SUCCESS )
		RegQueryValueEx(hKey , valuename, NULL , &dwType, (LPBYTE)keydata, &dwSize);

	returnvalue.Format(_T("%s"), keydata);
	RegCloseKey(hKey);
	return returnvalue;
}
//--------------------------------------------------------------
//|
//|프로세스가 있는가
//|
//---------------------------------------------------------------
bool CStaticMyFile::ExistProcess(CString strProcessName)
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
HANDLE CStaticMyFile::ProcessHandle(CString strProcessName)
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
bool CStaticMyFile::ExistKillProcess(std::deque<CString> dat)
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
bool CStaticMyFile::FindProcess(std::deque<CString> dat)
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
//|User 권한으로 실행 하는 함수.. 구현중
//|
//---------------------------------------------------------------
// Winlogon.exe 실행파일의 세션을 검색하여 같은 세션에서 실행시킴, 2000 ~ Vista
BOOL CStaticMyFile::LaunchAppIntoDifferentSessionAll(tstring strPath)
{
	if( strPath.empty() )
		return FALSE;

	tstring strSearch;
	OSVERSIONINFO osi;
	ZeroMemory(&osi,sizeof(OSVERSIONINFO));
	osi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osi); 
	// 변수 선언
	BOOL bResult = FALSE;
	DWORD dwSessionId = 0; // 세션 ID
	DWORD dwWinlogonPID = 0; // Winlogon PID 
	typedef DWORD (*pfnWTSGetActiveConsoleSessionId)(void);
	HMODULE hModule = NULL;
	pfnWTSGetActiveConsoleSessionId fnWTSGetActiveConsoleSessionId = NULL; 
	if( osi.dwMajorVersion == 6 )
	{
		_SFILE::logfile(_T("Vista, 라이브러리 로딩 시도"));
		hModule = ::LoadLibrary(_T("Kernel32.dll"));
		if( hModule != NULL )
		{
			OutputDebugString(_T("Vista, 함수 로딩 시도"));
			fnWTSGetActiveConsoleSessionId = (pfnWTSGetActiveConsoleSessionId) GetProcAddress(hModule, "WTSGetActiveConsoleSessionId");
			if( fnWTSGetActiveConsoleSessionId == NULL )
				_SFILE::logfile(_T("WTSGetActiveConsoleSessionId 함수 로딩 실패")); 
			dwSessionId = fnWTSGetActiveConsoleSessionId();
		}
	}

	// 같은 세션으로 실행할 프로세스 찾기(Winlogon.exe)
	BOOL IsExistsWinlogon = FALSE;
	PROCESSENTRY32 pe32;
	pe32.dwSize = sizeof(PROCESSENTRY32);

	HANDLE hSnap = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if( hSnap == INVALID_HANDLE_VALUE )
	{
		bResult = FALSE;
		goto CleanUP;
	} 
	if( !Process32First(hSnap, &pe32) )
	{
		bResult = FALSE;
		goto CleanUP;
	} 
	if( osi.dwMajorVersion == 6 )
		strSearch = _T("winlogon.exe");
	else if( osi.dwMajorVersion == 5 )
		strSearch = _T("explorer.exe"); 
	do
	{
		if( lstrcmpi(pe32.szExeFile, strSearch.c_str()) == 0 )
		{
			OutputDebugString(_T("WinLogon 프로세스 검색"));
			DWORD dwWLSessionID = 0;
			BOOL bRet = ProcessIdToSessionId(pe32.th32ProcessID, &dwWLSessionID); 
			if(  bRet && (osi.dwMajorVersion == 6) && (dwSessionId == dwWLSessionID) )
			{
				// 비스타
				_SFILE::logfile(_T("Vista"));
				dwWinlogonPID = pe32.th32ProcessID;
				IsExistsWinlogon = TRUE;
				break;
			}
			else if( bRet && (osi.dwMajorVersion == 5) )
			{
				// 2000 ~ XP
				_SFILE::logfile(_T("2000/XP"));
				dwSessionId = dwWLSessionID;
				dwWinlogonPID = pe32.th32ProcessID;
				IsExistsWinlogon = TRUE;
				break;
			}
		}
	} while ( Process32Next(hSnap, &pe32) ); 
	if( IsExistsWinlogon == FALSE )
	{
		_SFILE::logfile(_T("Winlogon.exe 검색 실패"));
		bResult = FALSE;
		goto CleanUP;
	} 
	// WINLOGON 프로세스 열고 토큰 복사하여 특정 세션 지정
	HANDLE hProcess = ::OpenProcess(MAXIMUM_ALLOWED, FALSE, dwWinlogonPID);
	HANDLE hToken = NULL;
	HANDLE hTokenDup = NULL;
	if( hProcess == NULL )
		goto CleanUP;
	if( !::OpenProcessToken(hProcess,TOKEN_ADJUST_PRIVILEGES|TOKEN_QUERY|TOKEN_DUPLICATE|TOKEN_ASSIGN_PRIMARY|TOKEN_ADJUST_SESSIONID|TOKEN_READ|TOKEN_WRITE, &hToken))
	{
		_SFILE::logfile(_T("OpenProcessToken Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	LUID luid;
	if( !LookupPrivilegeValue(NULL,SE_DEBUG_NAME, &luid) )
	{
		_SFILE::logfile(_T("LookupPrivilegeValue Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	TOKEN_PRIVILEGES tp;
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	if( !DuplicateTokenEx(hToken, MAXIMUM_ALLOWED, NULL, SecurityIdentification, TokenPrimary, &hTokenDup) )
	{
		_SFILE::logfile(_T("DuplicateTokenEx Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	SetTokenInformation(hTokenDup, TokenSessionId, (LPVOID)&dwSessionId, sizeof(DWORD));
	if( !AdjustTokenPrivileges(hTokenDup, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), (PTOKEN_PRIVILEGES)NULL,NULL) )
	{
		_SFILE::logfile(_T("AdjustTokenPrivileges Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	if( GetLastError() == ERROR_NOT_ALL_ASSIGNED )
	{
		_SFILE::logfile(_T("AdjustTokenPrivileges Assign Failed"));
		bResult = FALSE;
		goto CleanUP;
	} 
	// CreateProcessAsUser 준비

	SECURITY_ATTRIBUTES sa;
    HANDLE hReadPipe, hWritePipe;

    sa.nLength = sizeof( SECURITY_ATTRIBUTES );
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = true;
    // create I/O pipe
    CreatePipe( &hReadPipe, &hWritePipe, &sa, ONEKBYTE_BUF );
	SetHandleInformation(hWritePipe, HANDLE_FLAG_INHERIT,
             HANDLE_FLAG_INHERIT);
	STARTUPINFO si;
	ZeroMemory(&si, sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);
	si.lpDesktop = _T("WinSta0\\Default");
	si.dwFlags          = STARTF_USESHOWWINDOW|STARTF_USESTDHANDLES; 
	si.hStdOutput = hWritePipe;  // standard output (stdout) redirection
    si.hStdError = hWritePipe;   // standard error (stderr) redirection
	si.wShowWindow = SW_SHOW; 
	PROCESS_INFORMATION pi;
	ZeroMemory(&pi, sizeof(PROCESS_INFORMATION));
	DWORD dwCreationFlags = CREATE_NEW_PROCESS_GROUP | CREATE_NEW_CONSOLE;
	LPVOID pEnv = NULL;
	if( CreateEnvironmentBlock(&pEnv, hTokenDup, TRUE) )
		dwCreationFlags |= CREATE_UNICODE_ENVIRONMENT;
	else
		pEnv = NULL; 
	LPTSTR lpszPath = _tcsdup(strPath.c_str());
	if( lpszPath == NULL )
	{
		_SFILE::logfile(_T("Path String Assign Failed"));
		bResult = FALSE;
		goto CleanUP;
	} 
	_SFILE::logfile(lpszPath); 
	bResult = ::CreateProcessAsUser(
		hTokenDup,
		lpszPath,
		NULL,
		&sa,
		&sa, 
		FALSE,
		dwCreationFlags,
		pEnv,
		NULL,
		&si,
		&pi); 
	free(lpszPath); 
	if( !bResult )
		_SFILE::logfile(_T("CreateProcessAsUser Failed"));

	if( (bResult) && (pi.hProcess != INVALID_HANDLE_VALUE) )
		CloseHandle(pi.hProcess);
	if( (bResult) && (pi.hThread != INVALID_HANDLE_VALUE) )
		CloseHandle(pi.hThread); 
CleanUP:
	if( hModule )
		FreeLibrary(hModule);
	if( hSnap != INVALID_HANDLE_VALUE )
		CloseHandle(hSnap);
	if( hProcess != NULL )
		CloseHandle(hProcess);
	if( hToken )
		CloseHandle(hToken);
	if( hTokenDup )
		CloseHandle(hTokenDup); 
	return bResult;
} 
//--------------------------------------------------------------
//|
//|권한 부여 구현중
//|
//---------------------------------------------------------------
/*
#define SE_CREATE_TOKEN_NAME              TEXT("SeCreateTokenPrivilege")
#define SE_ASSIGNPRIMARYTOKEN_NAME        TEXT("SeAssignPrimaryTokenPrivilege")
#define SE_LOCK_MEMORY_NAME               TEXT("SeLockMemoryPrivilege")
#define SE_INCREASE_QUOTA_NAME            TEXT("SeIncreaseQuotaPrivilege")
#define SE_UNSOLICITED_INPUT_NAME         TEXT("SeUnsolicitedInputPrivilege")
#define SE_MACHINE_ACCOUNT_NAME           TEXT("SeMachineAccountPrivilege")
#define SE_TCB_NAME                       TEXT("SeTcbPrivilege")
#define SE_SECURITY_NAME                  TEXT("SeSecurityPrivilege")
#define SE_TAKE_OWNERSHIP_NAME            TEXT("SeTakeOwnershipPrivilege")
#define SE_LOAD_DRIVER_NAME               TEXT("SeLoadDriverPrivilege")
#define SE_SYSTEM_PROFILE_NAME            TEXT("SeSystemProfilePrivilege")
#define SE_SYSTEMTIME_NAME                TEXT("SeSystemtimePrivilege")
#define SE_PROF_SINGLE_PROCESS_NAME       TEXT("SeProfileSingleProcessPrivilege")
#define SE_INC_BASE_PRIORITY_NAME         TEXT("SeIncreaseBasePriorityPrivilege")
#define SE_CREATE_PAGEFILE_NAME           TEXT("SeCreatePagefilePrivilege")
#define SE_CREATE_PERMANENT_NAME          TEXT("SeCreatePermanentPrivilege")
#define SE_BACKUP_NAME                    TEXT("SeBackupPrivilege")
#define SE_RESTORE_NAME                   TEXT("SeRestorePrivilege")
#define SE_SHUTDOWN_NAME                  TEXT("SeShutdownPrivilege")
#define SE_DEBUG_NAME                     TEXT("SeDebugPrivilege")
#define SE_AUDIT_NAME                     TEXT("SeAuditPrivilege")
#define SE_SYSTEM_ENVIRONMENT_NAME        TEXT("SeSystemEnvironmentPrivilege")
#define SE_CHANGE_NOTIFY_NAME             TEXT("SeChangeNotifyPrivilege")
#define SE_REMOTE_SHUTDOWN_NAME           TEXT("SeRemoteShutdownPrivilege")
#define SE_UNDOCK_NAME                    TEXT("SeUndockPrivilege")
#define SE_SYNC_AGENT_NAME                TEXT("SeSyncAgentPrivilege")
#define SE_ENABLE_DELEGATION_NAME         TEXT("SeEnableDelegationPrivilege")
#define SE_MANAGE_VOLUME_NAME             TEXT("SeManageVolumePrivilege")
*/
BOOL CStaticMyFile::EnablePrivilege(LPCTSTR szPrivilege)
{
	BOOL bResult = FALSE;
	HANDLE hToken = NULL;
	TOKEN_PRIVILEGES tpOld, tpCurrent; 
	if( !OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY | TOKEN_ADJUST_PRIVILEGES, &hToken) )
		return bResult; 
	tpCurrent.PrivilegeCount = 1;
	tpCurrent.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED; 
	if( ::LookupPrivilegeValue(NULL, szPrivilege, &tpCurrent.Privileges[0].Luid) )
	{
		DWORD dwOld = sizeof(TOKEN_PRIVILEGES);
		if( ::AdjustTokenPrivileges(hToken, FALSE, &tpCurrent, dwOld, &tpOld, &dwOld) )
			bResult = TRUE;
		else
			bResult = FALSE;
	}
	else
		bResult = FALSE; 
	CloseHandle(hToken);
	return bResult;
}

#include <setupapi.h>
int CStaticMyFile::_tmain(CString DeviceName, BOOL bSmartCard)
{
	int returnvalue=0;
	HDEVINFO hDevInfo;
	DWORD   LastError =0;
	SP_DEVINFO_DATA DeviceInfoData;
	DWORD i;
	CString buff="";
	if(bSmartCard)
	{
		//스마트카드 GUID
		GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};
		// Create a HDEVINFO with all present devices.
		hDevInfo = SetupDiGetClassDevs(
			(LPGUID)&UDEVICE_GUID, /* CONST GUID * ClassGuid - USB class GUID */
			NULL, /* PCTSTR Enumerator */
			NULL, /* HWND hwndParent */
			DIGCF_PRESENT | DIGCF_DEVICEINTERFACE|DIGCF_DEVICEINTERFACE /* DWORD Flags */
			); 
	}
	else
	{
		//전체 장치 중에서 검색할때
		hDevInfo = SetupDiGetClassDevs(NULL,
			0, // Enumerator
			0,
			DIGCF_PRESENT | DIGCF_ALLCLASSES );
	}
//	HDEVINFO DeviceInfo = SetupDiGetClassDevs(NULL, _T("USB"),

//		0, DIGCF_ALLCLASSES | DIGCF_PRESENT);


	if (hDevInfo == INVALID_HANDLE_VALUE)
	{
		// Insert error handling here.
		return returnvalue;
	}

	// Enumerate through all devices in Set.

	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i=0;SetupDiEnumDeviceInfo(hDevInfo,i,
		&DeviceInfoData);i++)
	{
		DWORD DataT;
		LPTSTR buffer = NULL;
		DWORD buffersize = 0;
		while (!SetupDiGetDeviceRegistryProperty(
			hDevInfo,
			&DeviceInfoData,
			SPDRP_DEVICEDESC,
			&DataT,
			(PBYTE)buffer,
			buffersize,
			&buffersize))
		{
			LastError=GetLastError();
			if (LastError ==
				ERROR_INSUFFICIENT_BUFFER)
			{
				// Change the buffer size.
				if (buffer) LocalFree(buffer);
				buffer = (LPTSTR)LocalAlloc(LPTR,buffersize);
			}
			else if (GetLastError() == ERROR_INVALID_DATA) 
			{
				break;
			} 
			else
			{
				// Insert error handling here.
				goto Cleanup;
			}
		}

		// _tprintf(TEXT("Device: %s\n"),buffer);
		if(LastError==ERROR_INVALID_DATA)
		{
			continue;
		}
		buff = buffer;
		_SFILE::logfile("디바이스이름:%s",buff);
		if(buff == DeviceName)
		{
			returnvalue=1;
		}
		if (buffer) 
		{
			LocalFree(buffer); buffer=NULL;
		}
		if(returnvalue)
			break;
	}
	if(DeviceName==""&&i!=0)
	{
		returnvalue=1;
	}
Cleanup:
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return returnvalue;
}

HANDLE CStaticMyFile::CreateDevice( )

{
	// Get handle to relevant device information set
	HDEVINFO info = SetupDiGetClassDevs(&USB_GUID,NULL, NULL, DIGCF_PRESENT | DIGCF_INTERFACEDEVICE);
	/*  요기가 이상하긴 한데....*/
	SP_INTERFACE_DEVICE_DATA ifdata;
	DWORD ReqLen;
	HANDLE rv;
	PSP_INTERFACE_DEVICE_DETAIL_DATA ifDetail;
	if(info==INVALID_HANDLE_VALUE)
	{
		return NULL;
	}
	// Get interface data for the requested instance
	ifdata.cbSize = sizeof(ifdata);
	if(!SetupDiEnumDeviceInterfaces(info, NULL/*&dd*/, &USB_GUID, 0, &ifdata))
	{
		SetupDiDestroyDeviceInfoList(info);
		return NULL;
	}
	ReqLen=ONEKBYTE_BUF;
	ifDetail = (PSP_INTERFACE_DEVICE_DETAIL_DATA)(malloc(ReqLen));
	if( ifDetail==NULL)
	{
		SetupDiDestroyDeviceInfoList(info);
		return NULL;
	}

	ifDetail->cbSize = sizeof(SP_INTERFACE_DEVICE_DETAIL_DATA);
	if( !SetupDiGetDeviceInterfaceDetail(info, &ifdata, ifDetail, ReqLen, NULL, NULL))
	{
		SetupDiDestroyDeviceInfoList(info);
		free(ifDetail);
		return NULL;
	}
	// Open file
	rv = CreateFile( ifDetail->DevicePath, 
		GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if( rv==INVALID_HANDLE_VALUE) rv = NULL;
	free(ifDetail);
	SetupDiDestroyDeviceInfoList(info);

	return rv;

}
//--------------------------------------------------------------
//|
//| PID와 VID로 장치를 찾는다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::FindVIDPIDToDevice(LPCTSTR VENDORID, LPCTSTR PRODUCTID)
{
	BOOL b=FALSE;
	CString strDeviceId;
	TCHAR* pcDeviceId =NULL;
	strDeviceId.Format("USB\\Vid_%s&Pid_%s", VENDORID, PRODUCTID);
	pcDeviceId =strDeviceId.GetBuffer(strDeviceId.GetLength());
	if(FindExistingDevice(pcDeviceId))
	{
		b=TRUE;
	}
	strDeviceId.ReleaseBuffer();
	return b;
}
//--------------------------------------------------------------
//|
//|PID와 VID로 장치를 찾는 함수
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::FindExistingDevice(LPTSTR pcDeviceId)
{
	HDEVINFO  hdi  =NULL;
	SP_DEVINFO_DATA did  ={0,};
	DWORD   nError =0;
	BOOL   bFound =FALSE;

	hdi =SetupDiGetClassDevs(NULL, 0, 0, DIGCF_ALLCLASSES|DIGCF_PRESENT);
	if(hdi==INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	did.cbSize =sizeof(SP_DEVINFO_DATA);
	for(DWORD i=0; SetupDiEnumDeviceInfo(hdi, i, &did); i++)
	{
		DWORD nType;        
		LPTSTR pcBuffer =NULL;
		DWORD nBufferSize =0;
		while(!SetupDiGetDeviceRegistryProperty(hdi, &did, SPDRP_HARDWAREID, &nType, (PBYTE)pcBuffer, nBufferSize, &nBufferSize))
		{
			nError =GetLastError();
			if(nError==ERROR_INVALID_DATA) 
			{
				break;
			} else if(nError==ERROR_INSUFFICIENT_BUFFER) 
			{
				if(pcBuffer)
				{
					LocalFree(pcBuffer);
				}
				pcBuffer =(TCHAR*)LocalAlloc(LPTR, nBufferSize);
			} else 
			{
				goto GOTO_END_FINDEXISTINGDEVICE;
			}
		}
		if(nError==ERROR_INVALID_DATA)
		{
			continue;
		}
		for(LPTSTR p=pcBuffer; *p&&(p<&pcBuffer[nBufferSize]); p+=lstrlen(p)+sizeof(TCHAR))
		{
			if(!_tcscmp(pcDeviceId, p))
			{
				bFound =TRUE;
				break;
			}
		}
		if(pcBuffer) 
		{
			LocalFree(pcBuffer);
			pcBuffer =NULL;
		}
		if(bFound)
		{
			break;
		}
	}
GOTO_END_FINDEXISTINGDEVICE:
	nError =GetLastError();
	SetupDiDestroyDeviceInfoList(hdi);
	SetLastError(nError);
   	return (nError==NO_ERROR);
}

//--------------------------------------------------------------
//|
//|스마트카드 OnDeviceChange 메시지 받기 위해 등록하는 부분
//|
//---------------------------------------------------------------
void CStaticMyFile::RegisterForDeviceNotifications(HWND hWnd)
{
	DEV_BROADCAST_DEVICEINTERFACE DevBroadcastDeviceInterface;
	HDEVNOTIFY DeviceNotificationHandle;
	GUID UDEVICE_GUID = {0x50DD5230, 0xBA8A, 0x11D1, 0xBF, 0x5D, 0x00, 0x00, 0xF8, 0x05, 0xF5, 0x30};

	DevBroadcastDeviceInterface.dbcc_size = sizeof(DevBroadcastDeviceInterface);
	DevBroadcastDeviceInterface.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	DevBroadcastDeviceInterface.dbcc_classguid = UDEVICE_GUID;
	DeviceNotificationHandle = RegisterDeviceNotification(hWnd, &DevBroadcastDeviceInterface, DEVICE_NOTIFY_WINDOW_HANDLE);
	_SFILE::logfile("%d",DeviceNotificationHandle);
}

//--------------------------------------------------------------
//|
//|ShellExecuteEx함수로 프로그램 실행 시킨다
//|
//---------------------------------------------------------------
HANDLE CStaticMyFile::ExeShell(LPCTSTR FileName, LPCTSTR Params, INT Flag)
{
	SHELLEXECUTEINFO execinfo;

	// 실행을 위해 구조체 세트
	ZeroMemory( &execinfo, sizeof(execinfo) );
	execinfo.cbSize = sizeof(execinfo);
	execinfo.lpVerb = "open";
	execinfo.lpFile = FileName;
	execinfo.lpParameters = Params;
	execinfo.fMask = SEE_MASK_FLAG_NO_UI|SEE_MASK_NOCLOSEPROCESS;
	execinfo.nShow = SW_SHOWDEFAULT;
	// 프로그램을 실행한다.
	int r = (int)ShellExecuteEx( &execinfo );
	if ( r == 0 ) return NULL;

	// 만약 Sync 플랙이 세트되었으면, 핸들을 넘긴다
	if ( Flag == 1 )
	{
		return execinfo.hProcess;
	}
	CloseHandle(execinfo.hProcess);
	return NULL;
}
//--------------------------------------------------------------
//|
//|프로그램 실행 시킨다
//|
//---------------------------------------------------------------
struct ExitParam{HANDLE hProcess; HANDLE hEvent;};
BOOL CStaticMyFile::ExitExe(HANDLE& hprocess)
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
DWORD WINAPI CStaticMyFile::ThreadProc(LPVOID param)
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
//|리소스에서 버전 정보를 가지고 온다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::ResourceVersionFind(HMODULE hModule, vector<int>& version)
{
	BOOL b= FALSE;
	HRSRC hRsrc;
	HGLOBAL hGlobalMemory;
	void* pVersionResource;
	UINT uLength;
	VS_FIXEDFILEINFO* pvsInfo;
	DWORD dwDestMS, dwDestLS;
	hRsrc=FindResourceEx(NULL, RT_VERSION,MAKEINTRESOURCE(VS_VERSION_INFO),MAKELANGID(LANG_KOREAN, SUBLANG_DEFAULT));
	if(hRsrc!=NULL)
	{
		hGlobalMemory=LoadResource(NULL, hRsrc);
		if(hGlobalMemory!=NULL)
		{
			pVersionResource=LockResource(hGlobalMemory);
			if(VerQueryValue(pVersionResource,TEXT("\\"), (void**)&pvsInfo,&uLength)>0)
			{
				dwDestMS=pvsInfo->dwFileVersionMS;
				dwDestLS=pvsInfo->dwFileVersionLS;
				version.push_back(HIWORD(dwDestMS));
				version.push_back(LOWORD(dwDestMS));
				version.push_back(HIWORD(dwDestLS));
				version.push_back(LOWORD(dwDestLS));

				FreeResource(hGlobalMemory);
				b=TRUE;
			}
		}
	}
	return b;
}
#include <intshcut.h>
//--------------------------------------------------------------
//|
//|바로가기 파일아이콘의 실행파일 경로를 가지고 온
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::GetPathInfo(LPCSTR lpszLink, LPSTR lpszPath, LPSTR lpszWorkingDir)
{
	WCHAR wszLink[MAX_PATH];
	IUniformResourceLocator* purl = NULL;   
	IShellLink* psl = NULL;   
	IPersistFile* ppf = NULL;  
	HRESULT hres;

	hres = CoInitialize(NULL);

	TCHAR szDrive[_MAX_DRIVE], szDir[_MAX_PATH], szExt[_MAX_EXT];   
	_tsplitpath(lpszLink, szDrive, szDir, NULL, szExt);   

	CString sExt = szExt;  
	if (0 == sExt.CollateNoCase(_T(".lnk")))   
	{

		if(SUCCEEDED(hres)) 
		{
			hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,IID_IShellLink, (LPVOID *)&psl);
			if(SUCCEEDED(hres))
			{
				hres = psl->QueryInterface(IID_IPersistFile,(LPVOID*) &ppf);
				if(SUCCEEDED(hres))
				{
					MultiByteToWideChar(CP_ACP, 0, lpszLink, -1,wszLink, MAX_PATH);
					hres = ppf->Load(wszLink, STGM_READ);
					if(SUCCEEDED(hres))
					{
						hres = psl->Resolve(0, SLR_ANY_MATCH);
						if(SUCCEEDED(hres))
						{
							hres = psl->GetPath(lpszPath, MAX_PATH, NULL, SLGP_UNCPRIORITY);
							if(SUCCEEDED(hres))
							{
								hres = psl->GetWorkingDirectory(lpszWorkingDir, MAX_PATH);
								if(SUCCEEDED(hres))
								{
									ppf->Release();
									psl->Release();
									CoUninitialize();
									return TRUE;
								}   // GetWorkingDirectory
							}   // GetPath
						}   // Resolve
					}   // Load
					ppf->Release();
				}   // QueryInterface
				psl->Release();
			}   // CoCreateInstance
			CoUninitialize();
		}   // CoInitialize
	}
	else if (0 == sExt.CollateNoCase(_T(".url")))   
	{

		if(SUCCEEDED(hres)) 
		{
			hres = CoCreateInstance(CLSID_InternetShortcut, NULL, CLSCTX_INPROC_SERVER,	IID_IUniformResourceLocator, (LPVOID*)&purl);
			if(SUCCEEDED(hres))
			{
				hres = purl->QueryInterface(IID_IShellLink, (LPVOID*)&psl);
				if(SUCCEEDED(hres))
				{
					hres = psl->QueryInterface(IID_IPersistFile,(LPVOID*) &ppf);
					if(SUCCEEDED(hres))
					{
						MultiByteToWideChar(CP_ACP, 0, lpszLink, -1,wszLink, MAX_PATH);
						hres = ppf->Load(wszLink, STGM_READ);
						if(SUCCEEDED(hres))
						{
							hres = psl->Resolve(0, SLR_ANY_MATCH);
							if(SUCCEEDED(hres))
							{
								hres = psl->GetPath(lpszPath, MAX_PATH, NULL, SLGP_UNCPRIORITY);
								if(SUCCEEDED(hres))
								{
									hres = psl->GetWorkingDirectory(lpszWorkingDir, MAX_PATH);
									if(SUCCEEDED(hres))
									{
										ppf->Release();
										psl->Release();
										purl->Release();
										CoUninitialize();
										return TRUE;
									}   // GetWorkingDirectory
								}   // GetPath
							}   // Resolve
						}   // Load
						ppf->Release();
					}   // QueryInterface
					psl->Release();
				}   // CoCreateInstance
				purl->Release();
			}
			CoUninitialize();
		}   // CoInitialize
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|실행파일 또는 인터넷 바로가기 아이콘을 설정한다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::CreateShortcut(LPCTSTR szObjPath,     
					LPCTSTR szLinkPath,     
					LPCTSTR szDesc /*= NULL*/,     
					LPCTSTR szArgument /*= NULL*/,     
					LPCTSTR szIconPath /*= NULL*/,     
					int iIconIndex /*= -1*/,     
					WORD wHotkey /*= 0*/,   
					int nShowCmd /*= SW_SHOW*/)   
{      
	// Validate parameters   
	ASSERT(szObjPath);   
	ASSERT(szLinkPath);   

	HRESULT hRes;   
	IUniformResourceLocator* purl = NULL;   
	IShellLink* psl = NULL;   
	IPersistFile* ppf = NULL;   
	BOOL bRet = FALSE;   

	::CoInitialize(NULL);   

	TCHAR szDrive[_MAX_DRIVE], szDir[_MAX_PATH], szExt[_MAX_EXT];   
	_tsplitpath(szLinkPath, szDrive, szDir, NULL, szExt);   

	CString sExt = szExt;   

	// Shortcut   
	if (0 == sExt.CollateNoCase(_T(".lnk")))   
	{   
		hRes = ::CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,    
			IID_IShellLink, (LPVOID*)&psl);   
		hRes = psl->QueryInterface(IID_IPersistFile, (LPVOID*)&ppf);   
	}   

	// URL Shortcut   
	else if (0 == sExt.CollateNoCase(_T(".url")))   
	{   
		hRes = ::CoCreateInstance(CLSID_InternetShortcut, NULL, CLSCTX_INPROC_SERVER,    
			IID_IUniformResourceLocator, (LPVOID*)&purl);   
		if (SUCCEEDED(hRes))   
		{   
			hRes = purl->QueryInterface(IID_IShellLink, (LPVOID*)&psl);   
			if (SUCCEEDED(hRes))   
			{   
				hRes = purl->QueryInterface(IID_IPersistFile, (LPVOID*) &ppf);   
			}   
		}   
	}   
	else  
	{   
		// Shortcut file extention must be .lnk or .url   
		::CoUninitialize();   
		return FALSE;   
	}   

	if (SUCCEEDED(hRes))   
	{   
		hRes = psl->SetPath(szObjPath);   
		if (szDesc)   
		{   
			psl->SetDescription(szDesc);   
		}   
		if (szArgument)   
		{   
			psl->SetArguments(szArgument);   
		}   
		if (szIconPath && iIconIndex >= 0)   
		{   
			psl->SetIconLocation(szIconPath, iIconIndex);   
		}   
		if (wHotkey)   
		{   
			psl->SetHotkey(wHotkey);   
		}   

		TCHAR szPath[_MAX_PATH];           
		_stprintf(szPath, _T("%s%s"), szDrive, szDir);   
		psl->SetWorkingDirectory(szPath);   
		psl->SetShowCmd(nShowCmd);   

		USES_CONVERSION;   
		hRes = ppf->Save(T2COLE(szLinkPath), TRUE);   
		if (hRes != S_OK)   
		{   
			TRACE(_T("IPersistFile->Save() Error\n"));   
		}   
		else  
		{   
			bRet = TRUE;   
		}   
		ppf->Release();   
		psl->Release();   
		if (purl)   purl->Release();   

		::CoUninitialize();   
	}   
	return bRet;   
}
//--------------------------------------------------------------
//|
//|바로가기 생성
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::CreateShortcut(LPCSTR pszShortcutFile, LPSTR pszLink,  LPSTR pszDesc)   
{      

    HRESULT hres; 
	IShellLink* psl = NULL; 

	hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&psl);
	if(SUCCEEDED(hres))
	{
		IPersistFile *ppf;
		hres = psl->QueryInterface(IID_IPersistFile, (void**)&ppf);
		if(SUCCEEDED(hres))
		{
			WORD wsz[MAX_PATH];
			hres = psl->SetPath(pszShortcutFile);
			hres = psl->SetDescription(pszDesc);
			MultiByteToWideChar(CP_ACP,0,pszLink,-1,(LPWSTR)wsz,MAX_PATH);
			hres = ppf->Save((LPCOLESTR)wsz,TRUE);
			ppf->Release();
		}
		psl->Release();
	}
	return hres; 
}
//--------------------------------------------------------------
//|
//|실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::ActiveExe(LPCSTR ex,BOOL bExitCode)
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
	memset(ph,0,MAX_PATH);
	if(!_tcsrchr(ex,'\\'))
	{
		GetModuleFileName(0,ph,MAX_PATH);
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
	return FALSE;
}
//--------------------------------------------------------------
//|
//|마이큐 루트 실행파일을 실행 시키고, bExitCode 코드 FALSE 면 실행시키고 빠져나가고, TRUE이면 종료할 때까지 기다린다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::MyQRootActiveExe(LPCSTR ex,BOOL bExitCode)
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
	sInfo.dwFlags          = STARTF_USESHOWWINDOW|STARTF_USESTDHANDLES; 
	/*sInfo.dwX                = 0; 
	sInfo.dwY                = 0; 
	sInfo.dwFillAttribute  = 0; */
	sInfo.wShowWindow = SW_SHOW; 
	char ph[MAX_PATH];
	memset(ph,0,MAX_PATH);
	lstrcpy(ph,MYQ_ROOT);
	lstrcat(ph,ex);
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
	return FALSE;
}
//--------------------------------------------------------------
//|
//|잠시 대기함수 Sleep 함수 대신 사용
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::SetWaitTime(DWORD wait)
{
	HANDLE hEvent= CreateEvent(NULL, FALSE, FALSE, NULL);
	if(hEvent)
	{
		WaitForSingleObject(hEvent,wait);
		CloseHandle(hEvent);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|자기자신보다 권한이 높은 곳에서 권한이 낮은 곳의 메시지를 받기 위해서 등록하는 함수
//|
//---------------------------------------------------------------
typedef BOOL (WINAPI *PFNCHANGEWINDOWMESSAGEFILTER)(UINT message,DWORD dwFlag);

BOOL CStaticMyFile::AddMessageFilter(UINT* pMessages,int count)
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
BOOL CStaticMyFile::IsVISTA()
{
	OSVERSIONINFOEX osvi;
	BOOL bOsVersionInfoEx;
	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	if(!(bOsVersionInfoEx = GetVersionEx((OSVERSIONINFO*)&osvi)))
	{
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		if(!GetVersionEx((OSVERSIONINFO*)&osvi))
		{
			return FALSE;
		}
	}
	if(osvi.dwMajorVersion==6)
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일을 열기 위해서 혹은 그 파일과 연결된 실행 프로그램은 
//|
//---------------------------------------------------------------
#define _MAX_FILE 1024
HINSTANCE CStaticMyFile::FindExecutableEx(
						   LPCTSTR lpFile, // 알아볼 파일
						   LPCTSTR lpDir, // 경로 
						   LPTSTR lpResult) // 찾은 결과값
{
	TCHAR drive[_MAX_DRIVE];
	TCHAR dir[_MAX_DIR];
	TCHAR dir1[_MAX_DIR];
	TCHAR file[_MAX_FILE];
	TCHAR ext[_MAX_EXT];


	HINSTANCE hi = FindExecutable(lpFile, lpDir, lpResult);
	//int result = (int)hi;
	//result<=32 연결된 프로그램을 찾을 수 없을 때
	//result>32 연결된 프로그램을 찾앗을 때
	lpResult[lstrlen(lpResult)] = 32;

	_splitpath(lpResult, drive, dir, file, ext);
	LPTSTR p = strchr(dir, ':');
	if(p != NULL)
	{
		--p;
		dir[p-dir] = 0;
		_splitpath(dir, NULL, dir1, file, ext);
		p = strchr(ext, 32);
		ext[p-ext] = 0;
		_makepath(lpResult, drive, dir1, file, ext);
	}
	return hi;
}