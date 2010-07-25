
#include "stdAfx.h"
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <algorithm>
#include "ExFileDialog.h"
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
int CFileHelpstatic::logfile(char* Format,...)
{
#ifdef _LOGFILE
	va_list		ap;
	char		sBuf[HKM_BUF];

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
	char	wrt_buff[HKM_BUF+1];
	char	wrt_file[100];
	memset(wrt_file, 0x00, sizeof(wrt_file));
#ifndef _MODULENAME_
	sprintf(wrt_file, "C:\\Anyq\\log\\%s_LOG%04d%02d%02d.log",ActiveName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
#else
	sprintf(wrt_file, "%s_LOG%04d%02d%02d.log",CurrentName, 1900+tm->tm_year, tm->tm_mon + 1, tm->tm_mday);
#endif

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
//|숫자를 문자로
//|
//---------------------------------------------------------------
inline void CFileHelpstatic::NtoA(int &n) 
{ 
	n |= 0x30; 
} 

//--------------------------------------------------------------
//|
//|대문자 소문자로
//|
//---------------------------------------------------------------
inline void CFileHelpstatic::UtoL(char &c) 
{ 
	c |= 0x20; 
} 
//--------------------------------------------------------------
//|
//|소문자 대문자로
//|
//---------------------------------------------------------------
inline void CFileHelpstatic::LtoU(char &c) 
{ 
	c &= 0xDF; // ~(0x20) 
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
		AfxMessageBox("파일을 생성하지 못했습니다");
		return FALSE;
	}
	CArchive *ar = new CArchive(&file, CArchive::store);
	for(int i = 0; i < (int)strUrl.size(); i++)
	{
		ar->WriteString(strUrl[i]+"\n");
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
	TCHAR        pszTo[ONEKBYTE_BUF] = {0};
	TCHAR        pszFrom[ONEKBYTE_BUF] = {0};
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
	TCHAR   pszTo[ONEKBYTE_BUF];   
	TCHAR   pszFrom[ONEKBYTE_BUF];   
	TCHAR   pszTitle[ONEKBYTE_BUF] = {0};   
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
//|char를 hex로 변환
//|
//---------------------------------------------------------------
CString CFileHelpstatic::Changcharbyhex(CString pass)
{
	CString retvalue="";
	CString temp;
	char *a = pass.GetBuffer(0);
	for( int i = 0; i < pass.GetLength(); i++ )
	{
		temp.Format("%02X", a[i]);
		retvalue += temp;
	}
	return retvalue;
}
//--------------------------------------------------------------
//|
//|BYTE를 hex로 변환
//|
//---------------------------------------------------------------
CString CFileHelpstatic::Changbytetohex(BYTE* byt, int len)
{
	CString temp;
	CString rest="";
	for( int i = 0; i < (int)len; i++ )
	{
		temp.Format("%02X", byt[i]);
		rest += temp;
	}
	if(len==(rest.GetLength()/2))
		return rest;
	return "";
}
//--------------------------------------------------------------
//|
//|Hex스트링을값을 문자스트링값으로 변환한다(예 "303041413961"=>"00AA9a"
//|
//---------------------------------------------------------------
CString CFileHelpstatic::HexStringToCharString(CString st)
{
	CString revel="";
	for(int i=0; i < st.GetLength() ; i += 2)
	{
		CString str = "0x";
		char* stop;
		char cha[2];
		str += st.Mid(i,2);
		BYTE ch = (unsigned char)strtol(str, &stop, 16);
		sprintf(cha, "%c", ch);
		revel += cha;
	}
	return revel;
}
//--------------------------------------------------------------
//|
//|Hex스트링을값을 문자스트링값으로 변환한다(예 "303041413961"=>"00AA9a") bk가 설정한 문자까지 읽는다
//|
//---------------------------------------------------------------
int CFileHelpstatic::HexStringToCharString(CString st,CString& revel,CString bk)
{
	revel="";
	for(int i=0; i < st.GetLength() ; i += 2)
	{
		CString str = "0x";
		char* stop;
		char cha[2];
		str += st.Mid(i,2);
		if(str==bk)
			break;
		BYTE ch = (unsigned char)strtol(str, &stop, 16);
		sprintf(cha, "%c", ch);
		revel += cha;
	}
	return i;
}
//--------------------------------------------------------------
//|
//|스크링을 1바이트 문자를 2바이트 HEX로 변환한다
//|
//---------------------------------------------------------------
CString CFileHelpstatic::Chang1Byteby2Hex(CString pass)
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
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 int로 넘긴다 vector
//|
//---------------------------------------------------------------
void CFileHelpstatic::Tokenize(const tstring& str, vector<int>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back(atoi((str.substr(lastPos, pos-lastPos)).c_str()));
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
//--------------------------------------------------------------
//|
//|스트링 구분자로 스트링을 분류하여 CString로 넘긴다 vector
//|
//---------------------------------------------------------------
void CFileHelpstatic::Tokenize(const tstring& str, vector<CString>& tokens, const tstring& delimiters)
{
	//맨 첫 글자가 구분자인 경우 무시
	tstring::size_type lastPos = str.find_first_not_of(delimiters,0);
	tstring::size_type pos = str.find_first_of(delimiters, lastPos);
	while(tstring::npos!=pos||tstring::npos!=lastPos)
	{
		tokens.push_back((str.substr(lastPos, pos-lastPos)).c_str());
		lastPos = str.find_first_not_of(delimiters, pos);
		pos=str.find_first_of(delimiters, lastPos);
	}
}
BOOL CFileHelpstatic::DeleteVector(vector<CString>& str ,int  index)
{
	str.erase (str.begin()+index);
	return TRUE;
}
//--------------------------------------------------------------
//|
//|문자열 중에서 특정 문자열을 찾아 본다
//|
//---------------------------------------------------------------
BOOL CFileHelpstatic::findstring(const char* str ,const char*  fstr)
{
	vector<char> _chVec(str, str + strlen(str));
	vector<char> _CchVec(fstr, fstr + strlen(fstr));

	vector<char>::iterator ppnt;
	ppnt = search(_chVec.begin(), _chVec.end(), _CchVec.begin(), _CchVec.end());						// Search Algorithm
	if ( ppnt == _chVec.end())
	{
		return FALSE;
	}
	return TRUE;
}
BOOL CFileHelpstatic::findCString(CString str ,CString  fstr)
{
	// Search Algorithm
	if (str.Find(fstr)==-1)
	{
		return FALSE;
	}
	return TRUE;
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
	BYTE pbuf[HKM_BUF];
	if(readfile.Open(ofile, CFile::modeRead|CFile::typeBinary)==NULL)
	{
		AfxMessageBox("읽기을 파일 열기 오류"); return FALSE;
	}
	if(writefile.Open(cfile,CFile::modeCreate|CFile::modeWrite)==NULL)
	{
		AfxMessageBox("쓰기 파일 생성 오류"); return FALSE;
	}
	LONGLONG dwfilelen = 0;
	LONGLONG dwreadlen = readfile.GetLength();
	UINT readlen = 0;
	while(dwfilelen<dwreadlen)
	{
		readlen = readfile.Read(pbuf,HKM_BUF);
		writefile.Write(pbuf,readlen);
		dwfilelen += readlen;
	}
	readfile.Close();
	writefile.Close();
	if(dwfilelen==dwreadlen)
	{
		logfile("파일 복사 성공");
		return TRUE;
	}
	AfxMessageBox("파일복사 실패");
	return FALSE;
}
//--------------------------------------------------------------
//|
//|string Unicode로 변환
//|
//---------------------------------------------------------------
std::wstring CFileHelpstatic::AnsiToUnicode(const std::string& s)
{
	std::wstring ret(s.length(),' ');
	std::copy(s.begin(), s.end(), ret.begin());
	return ret;
}
//--------------------------------------------------------------
//|
//|wstring strng로 변환
//|
//---------------------------------------------------------------
std::string CFileHelpstatic::wstringTostring(const std::wstring& strSrc)
{
	char* szRet = NULL;
	int len = ::WideCharToMultiByte(CP_ACP, 0, strSrc.c_str(), -1, szRet, 0, NULL, NULL);
	if(0 < len)
	{
		szRet = new char[len];
		::ZeroMemory(szRet, len);
		::WideCharToMultiByte(CP_ACP, 0, strSrc.c_str(), -1, szRet, len, NULL, NULL);
		std::string strRet(szRet);
		delete [] szRet;
		return strRet;
	}
	return std::string(""); 
}
//--------------------------------------------------------------
//|
//|BSTR => CString 로 변환
//|
//---------------------------------------------------------------
CString CFileHelpstatic::bstrToCString(BSTR bstr)   
{   
	char* pbstr;   
	USES_CONVERSION; //convert를 위한 매크로   
	pbstr=OLE2A(bstr); //bstr을 char로 convert   
	return CString(pbstr);   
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
	char m_szPathProgramFiles[KM_BUF]="";
	return ExpandEnvironmentStrings(lpsrc, path, KM_BUF);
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
DWORD_PTR CFileHelpstatic::ExistFile(CString rFilePath)
{
	SHFILEINFO sfi;
	memset(&sfi,0,sizeof(sfi));
	static TCHAR lpBuff[MAX_PATH];
	lpBuff[0] = TCHAR('\0');
	return SHGetFileInfo(rFilePath,0,&sfi,sizeof(sfi),SHGFI_ATTRIBUTES);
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
	char* buffer = new char[dwSize];
	memset(buffer,0,dwSize);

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