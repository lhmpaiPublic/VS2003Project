

#include "StdAfx.h"
#include <Shlwapi.h>
#include "staticmyfile.h"
#include <WtsApi32.h>
#include <TlHelp32.h>
#include <io.h>
#include <UserEnv.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <direct.h>
#include <fcntl.h>
#include "staticmyfile.h"

using namespace std;

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "userenv.lib")
#pragma comment(lib, "Wtsapi32.lib")
//#pragma comment(lib, "Kernel32.lib")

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
//| 콜백 함수로써 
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
CWnd* CStaticMyFile::WindowFromProcessID(DWORD pID,string sClsname)
{
	PIDANDHWND Param;
	Param.pID     = pID;
	Param.hWindow = 0;
	Param.clsname=sClsname;
	EnumWindows((WNDENUMPROC)EnumWindowsProc, (LPARAM)&Param);
	return CWnd::FromHandle(Param.hWindow);

}
//--------------------------------------------------------------
//|
//|로그 출력 함수
//|
//---------------------------------------------------------------
//디버그로 출력 또는 로그파일로  상황을 출력 해준다
#define  _LOGFILE // <=======출력 디파인 값을 설정해야 출력한다
int CStaticMyFile::logfile(char* Format,...)
{
#ifdef _LOGFILE
	va_list		ap;
	char		sBuf[4096];

	va_start(ap, Format); 
	vsprintf(sBuf, Format, ap);
	va_end(ap);
	char CurrentName[256];
	GetModuleFileName(0,CurrentName,sizeof(CurrentName));
	char * ActiveName =strrchr(CurrentName,'\\');
	ActiveName++;

#ifndef _DEBUG
	int		file;
	time_t  t;
	struct  tm* tm;
	t = time(NULL);
	memset(&tm,0,sizeof(struct  tm));
	tm = localtime(&t);
	char	wrt_buff[4096+1];
	char	wrt_file[100];
	memset(wrt_file, 0x00, sizeof(wrt_file));
	sprintf(wrt_file, "C:\\Anyq\\log\\%s_LOG%04d%02d%02d.log",ActiveName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
	if(!FindFileAndFolder(wrt_file))
	{
		if(!FindFileAndFolder("C:\\Anyq\\log"))
		{
			CreateDirectory("C:\\Anyq",NULL);
			CreateDirectory("C:\\Anyq\\log",NULL);
		}
		else
			DirectoryFindFileDelete("C:\\Anyq\\log",ActiveName);
	}
	if((file = _open((char *)wrt_file, _O_WRONLY | _O_CREAT, _S_IREAD | _S_IWRITE | _O_TEXT)) < 0)
	{
		return (-1);
	}
	_lseek(file, 0L, SEEK_END);
	memset(wrt_buff, 0x00, sizeof(wrt_buff));
	sprintf(wrt_buff,"%04d-%02d-%02d %02d:%02d:%02d %s\n", 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday, 
		tm->tm_hour, tm->tm_min, tm->tm_sec,
		sBuf);

	_write(file, wrt_buff, strlen(wrt_buff));
	_close(file);
#else
	printf("%s_%s\n",ActiveName, sBuf);
#endif
#endif
	return 0;
}
//--------------------------------------------------------------
//|
//|파일다이얼로그로 선택된 파일의 이름 을 가지고 온다
//|
//---------------------------------------------------------------
CString CStaticMyFile::Filedialog() 
{
	CFileDialog *pcBrowse;  //Need a file open dialog  
	CString returndata;
	pcBrowse = (CFileDialog*)new CFileDialog(TRUE,_T("iso"),NULL,NULL,_T("ISO Files(*.iso)|*.iso|All Files (*.*)|*.*||"), NULL);
	pcBrowse->DoModal();  
	returndata = pcBrowse->GetPathName();  
	delete pcBrowse; 
	return returndata;
}
//--------------------------------------------------------------
//|
//|다시 
//|
//---------------------------------------------------------------
CFile CStaticMyFile::FileRead(CString szFilePath)
{
	CFile hFile = CreateFile(szFilePath, GENERIC_READ, 0, NULL,OPEN_EXISTING, 
		FILE_ATTRIBUTE_NORMAL, NULL);
	DWORD dwFileSize = GetFileSize(hFile, NULL);
	HANDLE hFileMapping  = CreateFileMapping(hFile, NULL, PAGE_WRITECOPY, 0, dwFileSize, NULL); //=>//메모리에 쓰여진 파일 내용을 확인 하자
	//함수 MapviewOfFile()는 리턴 타임이 LPVOID이며 (char*)szFileViewer캐스팅
	char* szFileViewer = (char*)MapViewOfFile(hFileMapping, FILE_MAP_COPY, 0,0, 0);
	return hFile;
}
//--------------------------------------------------------------
//|
//|char를 hex로 변환
//|
//---------------------------------------------------------------
CString CStaticMyFile::Changcharbyhex(CString pass)
{
	CString retvalue="";
	CString temp;
	char *a = pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%X", a[i]);
		retvalue += temp;
	}
	return retvalue;
}
//--------------------------------------------------------------
//|
//|스크링을 1바이트 문자를 2바이트 HEX로 변환한다
//|
//---------------------------------------------------------------
CString CStaticMyFile::Chang1Byteby2Hex(CString pass)
{
	CString retvalue="";
	CString temp;
	BYTE *a = (BYTE*)pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%02X", a[i]);
		retvalue += temp;
	}
	return retvalue;
}
#include <tlhelp32.h>
#include ".\staticmyfile.h"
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
						unsigned long nCode; //프로세스 종료 상태 
						GetExitCodeProcess(hProcess, &nCode);
						CloseHandle(hProcess);	CloseHandle (hModuleSnap); 			return TRUE;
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
//|파일묵음을 복사한다
//|
//---------------------------------------------------------------
void CStaticMyFile::FileCopy(HWND hwnd, CString frompath, CString topath)
{
	SHFILEOPSTRUCT    shfo;
	TCHAR        pszTo[1024] = {0};
	TCHAR        pszFrom[1024] = {0};
	TCHAR        pszTitle[MAX_PATH] = {0};

	sprintf(pszTo,"%s\0\0",topath);
	sprintf(pszFrom,"%s\0\0",frompath);

	ZeroMemory(&shfo, sizeof shfo);
	shfo.hwnd = hwnd; 
	shfo.wFunc = FO_COPY;
	shfo.fFlags = FOF_SIMPLEPROGRESS|FOF_MULTIDESTFILES ;
	shfo.lpszProgressTitle=pszTitle;
	shfo.pTo=pszTo;
	shfo.pFrom=pszFrom;
	SHFileOperation(&shfo);
}
//--------------------------------------------------------------
//|
//|폴더전체를 카피한다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::CopyFolder(CString strFromFolder, CString strToFolder)
{
	int nLenFrom = strFromFolder.GetLength()+1;
	int nLenTo = strToFolder.GetLength()+1;
	LPCSTR lpszBufFrom = strFromFolder.GetBuffer(nLenFrom);
	LPCSTR lpszBufTo = strToFolder.GetBuffer(nLenTo);
	SHFILEOPSTRUCT fo = {0};
	fo.wFunc = FO_COPY;
	fo.pFrom = lpszBufFrom;
	fo.pTo = lpszBufTo;
	fo.fFlags = FOF_SILENT|FOF_NOERRORUI;
	int nRtn = SHFileOperation(&fo);
	strFromFolder.ReleaseBuffer();
	strToFolder.ReleaseBuffer();
	return (nRtn==0);
}
//--------------------------------------------------------------
//|
//|파일 디렉토리 전체를 삭제한다
//|
//---------------------------------------------------------------
int CStaticMyFile::RemoveDirectoryS(const char* FileName, HWND hwnd)
{
	int nResult;
	SHFILEOPSTRUCT FileOp = {0};
	char szTemp[MAX_PATH];
	strcpy(szTemp, FileName);
	szTemp[strlen(FileName)+1]=NULL;
	FileOp.hwnd = hwnd;
	FileOp.wFunc = FO_DELETE;
	FileOp.pFrom = szTemp;
	FileOp.pTo = NULL;
	FileOp.fFlags = FOF_NOCONFIRMATION|FOF_NOERRORUI;
	FileOp.fAnyOperationsAborted = false;
	FileOp.hNameMappings = NULL;
	FileOp.lpszProgressTitle = NULL;
	nResult = SHFileOperation(&FileOp);
	return nResult;
}
//--------------------------------------------------------------
//|
//|파일이나 폴더 이름이 있는가를 찾는다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::FindFileAndFolder(CString findfile)
{
	//파일 유무 체크 및 Copy
	if(PathFileExists(findfile))
	{
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일을 삭제한다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::RemveFile(CString file)
{
	char *lpStr = (LPSTR)(LPCTSTR)file;
	if(PathFileExists(lpStr))
	{
		SetFileAttributes(file, FILE_ATTRIBUTE_NORMAL);
		CStdioFile::Remove(file);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Rename될 파일이 있으면 삭제하고 Rename시킨다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::FileRemoveandRename(CString path,CString oldfile, CString newfile)
{
	CString lpStrnew = path+newfile;
	CString lpStrold = path+oldfile;
	if(PathFileExists(lpStrnew))
	{
		if(PathFileExists(lpStrold))
		{
			SetFileAttributes(lpStrold, FILE_ATTRIBUTE_NORMAL);		CStdioFile::Remove(lpStrold);	
		}
		CStdioFile::Rename(lpStrnew, lpStrold); 		return TRUE;
	}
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
	RegSetValueEx(hkey, regValueName, 0, REG_SZ, (const unsigned char*)pBuffer, strlen(pBuffer));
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
		RegSetValueEx(Key, valuename, 0, REG_SZ, (LPBYTE)lpData, strlen(valuename)+1);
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
		RegSetValueEx(createkey, valuename, 0, REG_SZ, (LPBYTE)lpData, strlen(valuename)+1);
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
			bCurrent = GetProcessModule(pe32.th32ProcessID,strProcessName);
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
				bCurrent = GetProcessModule(pe32.th32ProcessID,dat[i]);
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
		OutputDebugString(_T("Vista, 라이브러리 로딩 시도"));
		hModule = ::LoadLibrary(_T("Kernel32.dll"));
		if( hModule != NULL )
		{
			OutputDebugString(_T("Vista, 함수 로딩 시도"));
			fnWTSGetActiveConsoleSessionId = (pfnWTSGetActiveConsoleSessionId) GetProcAddress(hModule, "WTSGetActiveConsoleSessionId");
			if( fnWTSGetActiveConsoleSessionId == NULL )
				OutputDebugString(_T("WTSGetActiveConsoleSessionId 함수 로딩 실패")); 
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
				OutputDebugString(_T("Vista"));
				dwWinlogonPID = pe32.th32ProcessID;
				IsExistsWinlogon = TRUE;
				break;
			}
			else if( bRet && (osi.dwMajorVersion == 5) )
			{
				// 2000 ~ XP
				OutputDebugString(_T("2000/XP"));
				dwSessionId = dwWLSessionID;
				dwWinlogonPID = pe32.th32ProcessID;
				IsExistsWinlogon = TRUE;
				break;
			}
		}
	} while ( Process32Next(hSnap, &pe32) ); 
	if( IsExistsWinlogon == FALSE )
	{
		OutputDebugString(_T("Winlogon.exe 검색 실패"));
		bResult = FALSE;
		goto CleanUP;
	} 
	// WINLOGON 프로세스 열고 토큰 복사하여 특정 세션 지정
	HANDLE hProcess = ::OpenProcess(MAXIMUM_ALLOWED, FALSE, dwWinlogonPID);
	HANDLE hToken = NULL;
	HANDLE hTokenDup = NULL;
	if( hProcess == NULL )
		goto CleanUP;
	if( !::OpenProcessToken(hProcess,/* TOKEN_ADJUST_PRIVILEGES|*/TOKEN_QUERY|TOKEN_QUERY_SOURCE|TOKEN_ASSIGN_PRIMARY|TOKEN_DUPLICATE/*|TOKEN_ASSIGN_PRIMARY|TOKEN_ADJUST_SESSIONID|TOKEN_READ|TOKEN_WRITE*/, &hToken))
	{
		getchar();
		OutputDebugString(_T("OpenProcessToken Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	LUID luid;
	if( !LookupPrivilegeValue(NULL,SE_DEBUG_NAME, &luid) )
	{
		OutputDebugString(_T("LookupPrivilegeValue Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	TOKEN_PRIVILEGES tp;
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	if( !DuplicateTokenEx(hToken, MAXIMUM_ALLOWED, NULL, SecurityIdentification, TokenPrimary, &hTokenDup) )
	{
		OutputDebugString(_T("DuplicateTokenEx Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	SetTokenInformation(hTokenDup, TokenSessionId, (LPVOID)&dwSessionId, sizeof(DWORD));
	if( !AdjustTokenPrivileges(hTokenDup, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), (PTOKEN_PRIVILEGES)NULL,NULL) )
	{
		OutputDebugString(_T("AdjustTokenPrivileges Failed"));
		bResult = FALSE;
		goto CleanUP;
	}
	if( GetLastError() == ERROR_NOT_ALL_ASSIGNED )
	{
		OutputDebugString(_T("AdjustTokenPrivileges Assign Failed"));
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
    CreatePipe( &hReadPipe, &hWritePipe, &sa, 1024 );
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
		OutputDebugString(_T("Path String Assign Failed"));
		bResult = FALSE;
		goto CleanUP;
	} 
	OutputDebugString(lpszPath); 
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
		OutputDebugString(_T("CreateProcessAsUser Failed"));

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
//--------------------------------------------------------------
//|
//|특정 디렉토리에 있는 파일를 삭제한다
//|
//---------------------------------------------------------------
BOOL CStaticMyFile::DirectoryFindFileDelete(CString path, CString deletepath)
{
	WIN32_FIND_DATA w32fd;
	CString strPath; 
	//아래의 path + "\\" + "*.*" 은 path 라는 경로 안의 모든 디렉토리와 파일을 얻겠다는 뜻 
	HANDLE hFindFile = FindFirstFile(path + "\\" + "*.*", &w32fd);
	if(hFindFile == INVALID_HANDLE_VALUE)
		return false;
	do{
		// 아래의 두 경우 다 w32fd.cFileName 이 이름이 된다.
		// 다시말하면 이것은 디렉토리인 경우에는 디렉토리의 이름,
		// 파일인 경우에는 파일의 이름이 되는 문자열이다.
		strPath=w32fd.cFileName;
		if(w32fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) 
		{
			// 디렉토리인 경우
		}
		else
		{
			// 파일인 경우
			if((strPath.Left(deletepath.GetLength())==deletepath)||(deletepath==""))
				RemveFile(path+"\\"+ strPath);
		}

	}while(FindNextFile(hFindFile, &w32fd) != FALSE);
	FindClose(hFindFile);
	return TRUE;
}