
#include "stdAfx.h"
#include <io.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <conio.h>
using namespace std;

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CFileHelpstatic::CFileHelpstatic(void)
{

}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CFileHelpstatic::~CFileHelpstatic(void)
{
}
//--------------------------------------------------------------
//|
//|로그 출력 함수
//|
//---------------------------------------------------------------

//디버그로 출력 또는 로그파일로  상황을 출력 해준다
#define  _LOGFILE // <=======출력 디파인 값을 설정해야 출력한다
//#define  _MODULENAME_
#define LOGROOT _T("C:\\WINDOWS\\Anyq")
#define LOGPATH _T("C:\\WINDOWS\\Anyq\\log")
int CFileHelpstatic::logfile(TCHAR* Format,...)
{
	
#ifdef _LOGFILE
	va_list		ap;
	TCHAR		sBuf[MAX_PATH];

	va_start(ap, Format); 
	_vstprintf(sBuf, Format, ap);
	va_end(ap);
	TCHAR CurrentName[MAX_PATH];
	GetModuleFileName(0,CurrentName,sizeof(CurrentName));
	TCHAR* ActiveName =_tcsrchr(CurrentName,'\\');
	ActiveName++;

#ifndef _DEBUG
	time_t  t;
	struct  tm* tm=NULL;
	t=time(NULL);
	tm = localtime(&t);
	TCHAR	wrt_buff[HKM_BUF+1];
	TCHAR	wrt_file[100];
	memset(wrt_file, 0x00, sizeof(wrt_file));
#ifndef _MODULENAME_
	_stprintf(wrt_file, _T("%s\\%s_LOG%04d%02d%02d.log"),LOGPATH,ActiveName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
#else
	_stprintf(wrt_file, _T("%s_LOG%04d%02d%02d.log"),CurrentName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
#endif
	if(!FindFileAndFolder(wrt_file))
	{
		if(!FindFileAndFolder(LOGPATH))
		{
			CreateDirectory(LOGROOT,NULL);
			CreateDirectory(LOGPATH,NULL);
		}
		else
			DirectoryFindFileDelete(LOGPATH,ActiveName);
	}
	memset(wrt_buff, 0, sizeof(wrt_buff));
	wsprintf(wrt_buff,_TEXT("%04d-%02d-%02d %02d:%02d:%02d %s"), 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday, 
		tm->tm_hour, tm->tm_min, tm->tm_sec,sBuf);
	CreateReadFile(wrt_file,"");
	CreateWriteFile(wrt_file,wrt_buff);
#else
	_tcprintf(_T("%s_%s\n"),ActiveName, sBuf);
#endif
#endif
	return 0;
}
//--------------------------------------------------------------
//|
//|파일이나 폴더 이름이 있는가를 찾는다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FindFileAndFolder(CString findfile)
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
//|특정 디렉토리에 있는 파일를 삭제한다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::DirectoryFindFileDelete(CString path, CString deletepath)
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
//--------------------------------------------------------------
//|
//|파일을 삭제한다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::RemveFile(CString file)
{
	TCHAR *lpStr = (LPTSTR)(LPCTSTR)file;
	if(PathFileExists(lpStr))
	{
		SetFileAttributes(file, FILE_ATTRIBUTE_NORMAL);
		DeleteFile(file);
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일을 읽는다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::CreateReadFile(CString filename, CString file)
{
	TCHAR buf[MAX_PATH];
	int len;
	FILE *fp = _tfopen(filename,_T("rb"));
	if(fp)
	{
		while(1)
		{
			_fgetts(buf,MAX_PATH,fp);
			len  = _tcslen(buf);
			if(len==0) break;
			_tcprintf(_T("%s"),buf);
			buf[0]= '\0';
		}
		fclose(fp);
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일을 읽는다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::CreateWriteFile(LPTSTR filename, LPTSTR file)
{
	DWORD dwWrite;
	HANDLE hFile = CreateFile(filename,GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
	DWORD sz = GetFileSize(hFile,NULL);
	DWORD dwW = SetFilePointer(hFile,0,NULL,FILE_END);
	if(dwW==0)
	{
		WORD wd = 0xFEFF;
		WriteFile(hFile,&wd,2,&dwWrite,NULL);
	}
	else
	{
		WriteFile(hFile,_T("\r\n"),4,&dwWrite,NULL);
	}
	if (hFile != INVALID_HANDLE_VALUE)
	{
		WriteFile(hFile,file,(DWORD)_tcslen(file)*sizeof(TCHAR),&dwWrite,NULL);
		CloseHandle(hFile);
		return TRUE;
	}
	return FALSE;
}
DWORD CFileHelpstatic::readfile(CString sFName, LPBYTE& szReadFile)
{
	HANDLE hFile; 
	hFile = CreateFile(sFName,		   // open .geb 					
		GENERIC_READ,              // open for reading 
		FILE_SHARE_READ,           // share for reading 
		NULL,                      // no security 
		OPEN_ALWAYS,             // existing file only 
		FILE_ATTRIBUTE_NORMAL,     // normal file 
		NULL);                     // no attr. template 
	if (hFile == INVALID_HANDLE_VALUE) 
	{ 
		_SFILE::logfile("16012");
		return false;
	} 
	DWORD dwRead;
	DWORD dwSize=GetFileSize(hFile,NULL);
	szReadFile=new BYTE[dwSize+1];
	ReadFile(hFile,szReadFile,dwSize,&dwRead,NULL);
	CloseHandle(hFile);
	return dwRead;
}
int CFileHelpstatic::printclip(HWND hWnd, void *source, UINT len, UINT nFormat)
{
	int ok = OpenClipboard(hWnd); //현재 작업창의 핸들
	if (!ok) return 0;
	HGLOBAL clipbuffer;
	void * buffer;
	EmptyClipboard();
	clipbuffer = GlobalAlloc(GMEM_DDESHARE, len+1);
	if(clipbuffer)
	{
		buffer = GlobalLock(clipbuffer);
		memcpy(buffer, source, len);
		GlobalUnlock(clipbuffer);
		SetClipboardData(nFormat,clipbuffer);
		CloseClipboard();
		return 1;
	}
	return 0;
}