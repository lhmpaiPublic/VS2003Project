

#include "StdAfx.h"
#include <Shlwapi.h>
#pragma comment(lib, "shlwapi.lib")
#include "staticmyfile.h"
#include <deque>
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
	// poko.exe 파일 유무 체크 및 Copy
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
BOOL CStaticMyFile::RemveFile(const char* file)
{
	char *lpStr = const_cast<char*>(file);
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