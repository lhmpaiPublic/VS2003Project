
#ifndef __STATICMYFILE_H__
#define __STATICMYFILE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef struct _PIDANDHWND{
	DWORD  pID;
	HWND   hWindow;
	tstring clsname;
} PIDANDHWND;
//숫자를 맞교환 알고리즘
#define INT_SWAP(a,b)  {(a)^=(b)^=(a)^=(b);} 
#define _MFILE CStaticMyFile
class CStaticMyFile
{
public:
	//생성자
	CStaticMyFile(void);
	//소멸자
	~CStaticMyFile(void);

	//클래스 전역함수 선언 부분
	//프로세서를 죽인다
	static BOOL ProcessKill(CString strProcessName);
	//프로세스를 실질적으로 죽이는 함수
	static BOOL KillProcessModule(DWORD dwPID, CString sProcessName);
	// 지금실행 되고있는 프로세서인가??
	static BOOL GetProcessModule(DWORD dwPID, CString sProcessName);

	//실행중인 프로세서 핸들얻기 얻은 핸들을 꼭 해지할것
	static HANDLE ProcessHandle(CString strProcessName);
	static void	CreateRegRun(LPCTSTR regValueName, const char* pBuffer);
	//레지스트리 키값에 해당하는 스트링을 읽어온다
	static CString GetHkeyReadStringData(HKEY LKey, LPCTSTR subkey, LPCTSTR valuename);
	//레지스트 쓰기 위한 키생성
	static HKEY CreateWriteKey(HKEY KeyOp, LPCTSTR subkey, BYTE opt=1);
	//위 생성한 키리턴값으로 스트링(문자)을 추가한다
	static void SetHkeyWriteStringData(HKEY Key, LPCTSTR valuename, LPBYTE lpData, BYTE keyclose=0);
	//위 두함수를 합친함수다
	static HKEY CStaticMyFile::CreateKeyWriteString(HKEY& Key, LPCTSTR valuename, LPBYTE lpData, BYTE keyclose=0, HKEY KeyOp=NULL, LPCTSTR subkey=NULL,BYTE opt=1);
	//프로세스가 실행되고 있는가를 알아보기 위한 함수
	static bool ExistProcess(CString strProcessName);
	//프로세스가 실행되고 있으면 
	static bool ExistKillProcess(std::deque<CString> dat);
	//실행되고 있는 프로세스가 있는가
	static bool FindProcess(std::deque<CString> dat);
	//User 권한 실행... 구현중
	static BOOL LaunchAppIntoDifferentSessionAll(tstring strPath);
	static BOOL EnablePrivilege(LPCTSTR szPrivilege);

	//자신이 실행 시킨 실행 Process를 확인해서 그에 대한 핸들 또는 클래스를 넘긴다
	static BOOL CALLBACK EnumWindowsProc(HWND hWindow, PIDANDHWND *lParam);
	static CWnd* WindowFromProcessID(DWORD pID,tstring sClsname);

	//하드웨어 검색 함수(장치관리자)
	static int _tmain(CString DeviceName, BOOL bSmartCard=1);
	static HANDLE CreateDevice( );

	//PID VID로 장치 찾기(디바이스의 프로덱터아이디와 벤더아디로 찾는다)
	static BOOL FindVIDPIDToDevice(LPCTSTR VENDORID, LPCTSTR PRODUCTID);
	static BOOL FindExistingDevice(LPTSTR pcDeviceId);

	//스마트카드 디바이스 메시지 받기 위해서 등록하는 함수
	static void RegisterForDeviceNotifications(HWND hWnd);

	//ShellExecuteEx  //프로그램을 실행 시킨고 핸들을 넘긴다 , 넘긴핸들을 바로 해지 하던가 다른곳에 쓸곳이 있으면 쓰고 해지한다
	static HANDLE ExeShell(LPCTSTR FileName, LPCTSTR Params, INT Flag);
	//실행중인 프로세서 핸들로 지금 실행상태인지 죽은 상태인지를 검사해 프로세서가 죽었으면 빠져나온다 CloseHandle를 호출하지 않아도 된다
	static BOOL ExitExe(HANDLE& hprocess);
	static DWORD WINAPI ThreadProc(LPVOID param);

	//버전 읽어오기
	static BOOL ResourceVersionFind(HMODULE hModule, vector<int>& version);

	//바로가기 아이콘의 실제 파일경로를 가지고 온다
	static BOOL GetPathInfo(LPCSTR lpszLink, LPSTR lpszPath, LPSTR lpszWorkingDir);

	//설정한 경로에 바로가기 아이콘을 만든다
	static BOOL CreateShortcut(LPCTSTR szObjPath,	LPCTSTR szLinkPath, LPCTSTR szDesc = NULL,   LPCTSTR szArgument = NULL,     
		LPCTSTR szIconPath = NULL,  int iIconIndex = -1,  WORD wHotkey = 0, 	int nShowCmd = SW_SHOW); 
	//바로가기 생성
	static BOOL CreateShortcut(LPCSTR pszShortcutFile, LPSTR pszLink,  LPSTR pszDesc);
	//실행파일을 실행 시킨다 bExitCode가 TRUE 일 경우 실행한 파일이 죽을 때가지 빠져 나온다
	static BOOL ActiveExe(LPCSTR ex,BOOL bExitCode=FALSE);
	//마이큐 루트 파일 실행 시킨다
	static BOOL MyQRootActiveExe(LPCSTR ex,BOOL bExitCode);
	//잠시 대기함수
	static BOOL SetWaitTime(DWORD wait);
	//비스타에서 상위 SendMessage 등록
	static BOOL AddMessageFilter(UINT* pMessages,int count);
	//비스타 운영체제에서 실행 상태인가?
	static BOOL IsVISTA();
	//
	static HINSTANCE FindExecutableEx(LPCTSTR lpFile,LPCTSTR lpDir,	LPTSTR lpResult);
};
#endif//#ifndef __STATICMYFILE_H__

/*--------------------------------필요한 함수들--------------------------------------------------
1, 현재 실행되고 있는 자신의 경로와 파일명 가져오기
	TCHAR pszPathName[_MAX_PATH] 
	::GetModuleFileName(::AfxGetInstanceHandle(), pszPathName, _MAX_PATH);

2, 함수 Prototype을 선언하면 사용할 수 있습니다. 
	extern "C" DWORD WINAPI SHFormatDrive(HWND hwnd, UINT drive, UINT fmtID, UINT options); 
	예제 
	// 디스크 포맷 
	extern "C" DWORD WINAPI SHFormatDrive(HWND hwnd, UINT drive, UINT fmtID, UINT options); 
	::SHFormatDrive(m_hWnd, nDrive, -1, 0);

3, 컴퓨터가 인터넷에 연결되어 있는지 확인하는 방법은 윈도우즈의 간단한 쉘 함수를 사용하여 확인할 수 있습니다. 
	BOOL InetIsOffline( DWORD dwFlags, 	); 
	이때 dwFlags 는 추후 업데이트를 위해서 남겨놓은 것으로써, 현재로써는 0을 사용하면 됩니다. 
	리턴값은 
	TRUE : 인터넷에 연결되어 있지 않음 
	FALSE : 인터넷에 연결되어 있음 
	입니다. 
	------------------------------------- 
	사용가능한 환경은 Shell32.dll 의 버전이 4.0 이상이면 되고, 윈도우즈 95 이상에서는 사용가능하다고 합니다. 
	필요한 헤더 파일은 
	intshcut.h 

--------------------------------------------------------------------------------------------*/