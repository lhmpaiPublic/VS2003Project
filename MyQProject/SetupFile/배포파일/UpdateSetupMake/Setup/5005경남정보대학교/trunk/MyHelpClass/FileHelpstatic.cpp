
#include "stdAfx.h"
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "ExFileDialog.h"
using namespace std;

TCHAR CFileHelpstatic::ProgramPath[MAX_PATH]={0,};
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
/*
char	szLibDir[200];
UINT	nSize = 0;
memset(szLibDir, 0x00, sizeof(szLibDir));
nSize = GetCurrentDirectory(200, szLibDir);

SYSTEMTIME systime;
GetLocalTime(&systime);
memset(m_strLogFilename, 0x00, sizeof(m_strLogFilename));
sprintf((char *)m_strLogFilename, "C:\\AnyQuitous_%02u%02u%02u.log",systime.wYear, systime.wMonth, systime.wDay);
*/
//디버그로 출력 또는 로그파일로  상황을 출력 해준다
#define  _LOGFILE // <=======출력 디파인 값을 설정해야 출력한다
//#define  _MODULENAME_
#define LOGROOT "C:\\WINDOWS\\Anyq"
#define LOGPATH "C:\\WINDOWS\\Anyq\\log"
int CFileHelpstatic::logfile(char* Format,...)
{
#ifdef _LOGFILE
	va_list		ap;
	char		sBuf[MYHELP_BUFFK];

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
	struct  tm* tm=NULL;
	t=time(NULL);
	tm = localtime(&t);
	char	wrt_buff[MYHELP_BUFFK+1];
	char	wrt_file[100];
	memset(wrt_file, 0x00, sizeof(wrt_file));
#ifndef _MODULENAME_
	sprintf(wrt_file, "%s\\%s_LOG%04d%02d%02d.log",LOGPATH,ActiveName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
#else
	sprintf(wrt_file, "%s_LOG%04d%02d%02d.log",CurrentName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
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
	if((file = _open((char *)wrt_file, _O_WRONLY | _O_CREAT, _S_IREAD | _S_IWRITE | _O_TEXT)) < 0)
	{
		return (-1);
	}
	_lseek(file, 0L, SEEK_END);
	memset(wrt_buff, 0x00, sizeof(wrt_buff));
	sprintf(wrt_buff,"%04d-%02d-%02d %02d:%02d:%02d %s\n", 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday, 
		tm->tm_hour, tm->tm_min, tm->tm_sec,
		sBuf);

	_write(file, wrt_buff,(unsigned int)strlen(wrt_buff));
	_close(file);
#else
	printf("%s_%s\n",ActiveName, sBuf);
#endif
#endif
	return 0;
}

//--------------------------------------------------------------
//|
//|파일 저장(Archive 객체 이용)
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FileArchiveStore(LPCTSTR PathName,vector<CString> strUrl)
{
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,PathName);
	CFile file;
	if(!file.Open(Path,CFile::modeCreate|CFile::modeWrite|CFile::typeBinary))
	{
		_SFILE::logfile("16010");
		AfxMessageBox("파일을 생성하지 못했습니다");
		return FALSE;
	}
	CArchive *ar = new CArchive(&file, CArchive::store);
	for(int i = 0; i < (int)strUrl.size(); i++)
	{
		ar->WriteString(strUrl[i]+"\r\n");
	}
	delete ar;
	file.Close();
	return TRUE;
}
//--------------------------------------------------------------
//|
//|파일 읽기(Archive 객체 이용)
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FileArchiveLoad(LPCTSTR PathName,vector<CString>& strUrl)
{
	char Path[128];
	GetModuleFileName(0,Path,sizeof(Path));
	char * ActiveName =strrchr(Path,'\\');
	ActiveName++;
	strcpy(ActiveName,PathName);
	if(_SFILE::FindFileAndFolder(Path))
	{
		CFile file;
		if(!file.Open(Path,CFile::modeRead|CFile::typeBinary))
		{
			_SFILE::logfile("16011");
			AfxMessageBox("파일을 열수 없습니다");
			return FALSE;
		}
		CArchive *ar = new CArchive(&file, CArchive::load);
		CString str;
		if(strUrl.size())
			strUrl.clear();
		for(;;)
		{
			ar->ReadString(str);
			if(str.GetLength())
				strUrl.push_back(str);
			else
				break;
		}
		delete ar;
		file.Close();
		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일묵음을 복사한다
//|
//---------------------------------------------------------------

void CFileHelpstatic::FileCopy(HWND hwnd, CString frompath, CString topath)
{
	SHFILEOPSTRUCT    shfo;
	TCHAR        pszTo[MYHELP_BUFOK] = {0};
	TCHAR        pszFrom[MYHELP_BUFOK] = {0};
	TCHAR        pszTitle[MAX_PATH] = {0};

	sprintf(pszTo,"%s\0\0",topath);
	sprintf(pszFrom,"%s\0\0",frompath);

	ZeroMemory(&shfo, sizeof shfo);
	shfo.hwnd = hwnd; 
	shfo.wFunc = FO_COPY;
	shfo.fFlags = FOF_SIMPLEPROGRESS|FOF_MULTIDESTFILES|FOF_NOCONFIRMATION ;//FOF_NOCONFIRMATION//노메시지 
	shfo.lpszProgressTitle=pszTitle;
	shfo.pTo=pszTo;
	shfo.pFrom=pszFrom;
	int nRtn  = SHFileOperation(&shfo);
}
BOOL CFileHelpstatic::FileCopy2(HWND hwnd, CString strFrom, CString strTo)
{
	SHFILEOPSTRUCT shfo;   
	WORD   wfunc;   
	TCHAR   pszTo[MYHELP_BUFOK];   
	TCHAR   pszFrom[MYHELP_BUFOK];   
	TCHAR   pszTitle[MYHELP_BUFOK] = {0};   
	wfunc = FO_COPY;
	memset(pszTo, 0, sizeof(pszTo));   // 중요   
	memset(pszFrom, 0, sizeof(pszFrom));
	ZeroMemory(&shfo, sizeof(shfo));
	_tcscpy(pszTitle, _T("파일 복사"));
	_tcscpy(pszTo, strTo);
	_tcscpy(pszFrom , strFrom);  

	shfo.hwnd = hwnd;
	shfo.wFunc = wfunc;
	shfo.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SIMPLEPROGRESS | FOF_MULTIDESTFILES;
	shfo.lpszProgressTitle=pszTitle;   
	shfo.pTo=pszTo;   
	shfo.pFrom=pszFrom;   

	int ret = SHFileOperation(&shfo);   
	return shfo.fAnyOperationsAborted;
}

//--------------------------------------------------------------
//|
//|폴더전체를 카피한다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::CopyFolder(CString strFromFolder, CString strToFolder)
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
int CFileHelpstatic::RemoveDirectoryS(const char* FileName, HWND hwnd)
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
//|파일을 삭제한다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::RemveFile(CString file)
{
	char *lpStr = (LPSTR)(LPCTSTR)file;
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
//|파일이 있는가 검사
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::IsFileFolder(CString isfile)
{
	WIN32_FIND_DATA FindFileData;
	if (FindFirstFile(isfile, &FindFileData) == INVALID_HANDLE_VALUE) 
	{
		return FALSE;  
	}
	return TRUE;
}
//--------------------------------------------------------------
//|
//|Rename될 파일이 있으면 삭제하고 Rename시킨다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FileRemoveandRename(CString path,CString oldfile, CString newfile)
{
	CString lpStrnew = path+newfile;
	CString lpStrold = path+oldfile;
	if(PathFileExists(lpStrnew))
	{
		if(PathFileExists(lpStrold))
		{
			SetFileAttributes(lpStrold, FILE_ATTRIBUTE_NORMAL);		DeleteFile(lpStrold);	
		}
		CStdioFile::Rename(lpStrnew, lpStrold); 		return TRUE;
	}
	return FALSE;
}
//--------------------------------------------------------------
//|
//|파일을 old파일이 있으면 삭제하고 새로운 파일을 삭제한 파일로 대체한다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FileRemoveCopy(CString oldfile, CString newfile,BOOL bDel)
{
	if(PathFileExists(newfile))
	{
		if(PathFileExists(oldfile))
		{
			if(DeleteFile(oldfile)) 
			{

				if (CopyFile(newfile, oldfile, false)) 
				{
					if(bDel)
						DeleteFile(newfile);
					return TRUE;
				}
				//if(copyfile(newfile, oldfile))
				//{
				//	if(bDel)
				//		DeleteFile(newfile);
				//	return TRUE;
				//}
			}
		}
		else
		{
			if(bDel)
				DeleteFile(newfile);
		}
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
//|파일다이얼로그로 선택된 파일의 이름 을 가지고 온다
//|
//---------------------------------------------------------------
CString CFileHelpstatic::Filedialog(BOOL bOpSa, CString strFilter,DWORD dwListType, DWORD dwFlag) 
{
	CString returndata="";
	CExFileDialog::LISTVIEWCMD type;
	switch(dwListType)
	{
	case 0: type=CExFileDialog::LISTVIEWCMD::ODM_VIEW_THUMBS;
		break;
	case 1:type=CExFileDialog::LISTVIEWCMD::ODM_VIEW_ICONS;
		break;
	case 2:type=CExFileDialog::LISTVIEWCMD::ODM_VIEW_LIST;
		break;
	case 3:type=CExFileDialog::LISTVIEWCMD::ODM_VIEW_TILES;
		break;
	default:type=CExFileDialog::LISTVIEWCMD::ODM_VIEW_DETAIL;
		break;
	}
	CExFileDialog OpenFileDialog(TRUE, NULL, NULL, dwFlag, strFilter,NULL, type);
	if(OpenFileDialog.DoModal() == IDOK)
	{
		returndata = OpenFileDialog.GetPathName();  
	}
	return returndata;
}
//--------------------------------------------------------------
//|
//|다시 
//|
//---------------------------------------------------------------
CFile CFileHelpstatic::FileRead(CString szFilePath)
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
//|파일 삭제
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::deletefile(CString filepath) 
{ 
	if(_unlink(filepath.GetBuffer(0)))
	{
		return FALSE;
	}
	return TRUE;
} 
//--------------------------------------------------------------
//|
//|파일복사
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::copyfile(CString ofile,CString cfile) 
{ 
	CFile readfile;
	CFile writefile;
	BYTE pbuf[MYHELP_BUFNK];
	if(readfile.Open(ofile, CFile::modeRead|CFile::typeBinary)==NULL)
	{
		logfile("16005");
		AfxMessageBox("읽기을 파일 열기 오류"); return FALSE;
	}
	if(writefile.Open(cfile,CFile::modeCreate|CFile::modeWrite)==NULL)
	{
		logfile("16006");
		AfxMessageBox("쓰기 파일 생성 오류"); return FALSE;
	}
	LONGLONG dwfilelen = 0;
	LONGLONG dwreadlen = readfile.GetLength();
	UINT readlen = 0;
	while(dwfilelen<dwreadlen)
	{
		readlen = readfile.Read(pbuf,MYHELP_BUFNK);
		writefile.Write(pbuf,readlen);
		dwfilelen += readlen;
	}
	readfile.Close();
	writefile.Close();
	if(dwfilelen==dwreadlen)
	{
		return TRUE;
	}
	logfile("16004");
	AfxMessageBox("파일복사 실패");
	return FALSE;
}

//--------------------------------------------------------------
//|
//|CLSID로 경로 찾기
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::GetCLSIDToFolderpath(HWND hwnd, int csidl, TCHAR* path)   
{  
	//CSIDL_SYSTEM
	return ::SHGetSpecialFolderPath(hwnd, path, csidl, FALSE );
} 
//--------------------------------------------------------------
//|
//|환경변수 Path로 경로 찾기
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::GetPATHToFolderpath(LPCTSTR lpsrc, TCHAR*& path)
{
	//"\"%Program Files%\""
	char m_szPathProgramFiles[MYHELP_BUFFK]="";
	return ExpandEnvironmentStrings(lpsrc, path, MYHELP_BUFFK);
}
//--------------------------------------------------------------
//|
//|드라이버 파일이 있는가
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FindDriverFile(LPCTSTR sys)
{
	TCHAR path[MAX_PATH]="";
	GetCLSIDToFolderpath(AfxGetMainWnd()->m_hWnd, CSIDL_SYSTEM, path);
	TCHAR DriverPath[MAX_PATH]="";
	wsprintf(DriverPath,"%s\\%s\\%s",path,"Drivers",sys);
	if(FindFileAndFolder(DriverPath))
		return TRUE;
	return FALSE;
} 
//--------------------------------------------------------------
//|
//|Program Files에 설치된 파일이 있는가를 찾는다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::FindProgramFile(LPCTSTR file)
{
	TCHAR path[MAX_PATH]="";
	GetCLSIDToFolderpath(AfxGetMainWnd()->m_hWnd, CSIDL_PROGRAM_FILES, path);
	TCHAR ProgramPath[MAX_PATH]="";
	wsprintf(ProgramPath,"%s\\%s",path,file);
	if(FindFileAndFolder(ProgramPath))
		return TRUE;
	return FALSE;
}
//--------------------------------------------------------------
//|
//|Program Files 파일 풀패스 리턴
//|
//---------------------------------------------------------------
CString CFileHelpstatic::ProgramPathMake(LPCTSTR file)
{
	TCHAR path[MAX_PATH]={0,};
	if(lstrlen(ProgramPath)==0)
	{	
		_SFILE::GetCLSIDToFolderpath(NULL, CSIDL_PROGRAM_FILES, ProgramPath);
	}
	wsprintf(path,"%s\\%s",ProgramPath,file);
	return path;
}
//--------------------------------------------------------------
//|
//|파일사이즈를 가지고 온다
//|
//---------------------------------------------------------------
DWORD CFileHelpstatic::FileSize(LPCTSTR file)
{
	HANDLE hFile; 
	hFile = CreateFile(file,		   // open .geb 					
		GENERIC_READ,              // open for reading 
		FILE_SHARE_READ,           // share for reading 
		NULL,                      // no security 
		OPEN_ALWAYS,             // existing file only 
		FILE_ATTRIBUTE_NORMAL,     // normal file 
		NULL);                     // no attr. template 
	if (hFile == INVALID_HANDLE_VALUE) 
	{ 
		_SFILE::logfile("16012");
		AfxMessageBox("파일을 못찾았습니다");
		return false;
	} 
	DWORD dwSize=GetFileSize(hFile,NULL);
	CloseHandle(hFile);
	return dwSize;
}
//--------------------------------------------------------------
//|
//|파일이 존재하는지 검사
//|
//---------------------------------------------------------------
DWORD CFileHelpstatic::ExistFile(CString rFilePath)
{
	DWORD b;
	SHFILEINFO sfi;
	memset(&sfi,0,sizeof(sfi));
	static TCHAR lpBuff[MAX_PATH];
	lpBuff[0] = TCHAR('\0');
	b =(DWORD) SHGetFileInfo(rFilePath,0,&sfi,sizeof(sfi),SHGFI_ATTRIBUTES);
	return b;
}
//--------------------------------------------------------------
//|
//|파일이 정보 가져오기
//|
//---------------------------------------------------------------
//FileVersion : 파일 버전
//InternalName : 내부이름
//LegalTrademarks :등록 상표
//OriginalFilename : 원본 파일 이름
//ProductVersion : 제품 버전
//CompanyName : 회사이름
CString CFileHelpstatic::GetFileVersion(CString strPath)
{
	DWORD dwSize = GetFileVersionInfoSize(strPath,0);
	if(dwSize==0)
		return "";
	char* buffer = new char[dwSize];
	memset(buffer,0,sizeof(char)*dwSize);

	GetFileVersionInfo(strPath,0,dwSize, buffer);
	struct LANGANDCODEPAGE
	{
		WORD wLanguage;
		WORD wCodePage;
	}*lpTranslate;
	UINT cbTransiate;
	UINT dwBytes;

	LPBYTE lpBuffer;
//	char* SubBlock;
	VerQueryValue(buffer, TEXT("\\VarFileInfo\\Translation"),(LPVOID*)&lpTranslate,&cbTransiate);
	CString strSub;
	strSub.Format("\\StringFileInfo\\%04x%04x\\ProductVersion",lpTranslate[0].wLanguage,lpTranslate[0].wCodePage);
	VerQueryValue(buffer, (LPTSTR)(LPCTSTR)strSub, (LPVOID*)&lpBuffer,&dwBytes);
	//여기서 dwBytes가 0이라면 lpBuffer는 trash이므로 error처리 필요
	CString strReturn =(char*)lpBuffer;
	delete[] buffer;
	return strReturn;
}
CString CFileHelpstatic::GetFileVersion_P(LPCTSTR pullpath)
{
	//TCHAR szFileName[MAX_PATH]     = { 0, };
	TCHAR szFileVersion[100]                           = { 0, };
	TCHAR szFormat[100]                                  = { 0, };
	BYTE*                                           pVersionInfo;   // all version info
	VS_FIXEDFILEINFO            fixedFileInfo;
//	DWORD                                         dwTransInfo;
	LPVOID                                          lpvi;
	DWORD                                         dwDummyHandle; // will always be set to zero
	UINT                                              nSize;
	//sprintf( (char*)szFileName, "%s", "C:\\Windows\\System32\\Drivers\\AnyV2310.sys" );
	nSize = GetFileVersionInfoSize( pullpath, &dwDummyHandle );
	if( nSize <= 0 )
	{
		return ""; 
	}
	pVersionInfo = (BYTE *)malloc(sizeof(BYTE) * nSize);
	if ( pVersionInfo == NULL )
	{
		return "";   
	}
	if( !GetFileVersionInfo(pullpath, 0, nSize, pVersionInfo ) ) 
	{
		return "";
	}
	if( !VerQueryValue(pVersionInfo, "\\", &lpvi, &nSize) )
	{
		return "";
	}
	memset(&fixedFileInfo, 0, sizeof(VS_FIXEDFILEINFO));
	memcpy(&fixedFileInfo, lpvi, nSize);
	sprintf( szFileVersion, "%d.%d.%d.%d", 
		HIWORD(fixedFileInfo.dwFileVersionMS), 
		LOWORD(fixedFileInfo.dwFileVersionMS), 
		HIWORD(fixedFileInfo.dwFileVersionLS), 
		LOWORD(fixedFileInfo.dwFileVersionLS) );
	if ( pVersionInfo != NULL )
	{
		free( pVersionInfo );
	}
	return szFileVersion;
}
CString CFileHelpstatic::determineSelfDir()
{
	HMODULE     hModule;
	TCHAR   sFilepath[MAX_PATH];
	DWORD   result;
	TCHAR*  p;
	//----------------------------------------------------------------------
	hModule = ::GetModuleHandle (NULL);
	//----------------------------------------------------------------------
	result = ::GetModuleFileName (hModule, sFilepath, MAX_PATH);
	if (result == 0)
	{
		return CString ("");
	}
	//----------------------------------------------------------------------
	p = _tcsrchr (sFilepath, '\\');
	if (p == NULL)
	{
		p = _tcsrchr (sFilepath, '/');

		if (p == NULL)
		{
			return CString ("");
		}

	}
	*p = 0;
	return CString (sFilepath);
}