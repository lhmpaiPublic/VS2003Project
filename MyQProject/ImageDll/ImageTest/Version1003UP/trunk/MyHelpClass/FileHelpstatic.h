
#ifndef __FILEHELPSTATIC_H__
#define __FILEHELPSTATIC_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _SFILE  CFileHelpstatic
class CFileHelpstatic
{
public:
	//생성자
	CFileHelpstatic(void);
	//소멸자
	~CFileHelpstatic(void);
	//디버그에서는 콘솔창에 아닐때는 로그를 찍는 함수
	//함수 위 플래그를 주석처리하고 안하고 해서 출력할지 안할지를 경정한다
	static int logfile(char* Format,...);
	//숫자 문자로
	static inline void NtoA(int &n);
	//대문자 소문자로
	static inline void UtoL(char &c);
	// 소문자 대문자로
	static inline void LtoU(char &c);
	//아키브객체 이용 파일 저장하기
	static BOOL FileArchiveStore(LPCTSTR PathName,vector<CString> strUrl);
	//아키브객체 이용 파일 불러오기
	static BOOL FileArchiveLoad(LPCTSTR PathName,vector<CString>& strUrl);

	//파일을 카피한다
	static void	FileCopy(HWND hwnd, CString frompath, CString topath);
	static BOOL FileCopy2(HWND hwnd, CString strFrom, CString strTo);
	//폴더를 카피한다(
	static BOOL CopyFolder(CString strFromFolder, CString strToFolder);
	//디렉토리를 삭제한다
	static int RemoveDirectoryS(const char* FileName, HWND hwnd=NULL);
	//파일을 삭제한다
	static BOOL RemveFile(CString file);
	//기존의 파일을 지우고 새로운파일을 기존의 파일 이름으로 바꾼다
	static BOOL FileRemoveandRename(CString path,CString oldfile, CString newfile);
	//Folder를 찾는다
	static BOOL FindFileAndFolder(CString findfile);
	//
	static BOOL IsFileFolder(CString isfile);
	//특정 디렉토리 파일 목록을 삭제한다
	static BOOL DirectoryFindFileDelete(CString path, CString deletepath="");
	//파일 다이얼로그를 연다
	static CString Filedialog(BOOL bOpSa, CString strFilter,DWORD dwListType=0, DWORD dwFlag=OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT);
	//파일을 읽는다
	static CFile FileRead(CString szFilePath);
	//Applet에 패스워드를 설정할때 hex트문자로 변환하기 위한 함수
	static CString Changcharbyhex(CString pass);
	//
	static CString Changbytetohex(BYTE* byt, int len);
	//1Byte문자를 Hex2Byte로
	static CString Chang1Byteby2Hex(CString pass);
	//핵사 스트링값을 문자 스트링값으로 변환
	static CString HexStringToCharString(CString st);
	//bk스트링 까지 읽어서 변환하고 bk점을 리턴한다(
	static int HexStringToCharString(CString st,CString& revel,CString bk);

	//STL 알고리즘으로 ,(콤마)로 스트링을 분리하여 넘긴다
	static void Tokenize(const tstring& str, vector<int>& tokens, const string& delimiters=",");
	//STL 알고리즘으로 ,(콤마)로 스트링을 분리하여 넘긴다
	static void Tokenize(const tstring& str, vector<CString>& tokens, const tstring& delimiters=",");

	//벡터에서 인텍스 값을 삭제 한다
	static BOOL DeleteVector(vector<CString>& str ,int  index);
	//문자열 중에서 특정 문자열을 찾는 함수
	static BOOL findstring(const char* str ,const char*  fstr);
	static BOOL findCString(CString str ,CString  fstr);

	//파일 삭제
	static BOOL deletefile(CString filepath);
	//파일 복사
	static BOOL copyfile(CString ofile,CString cfile);
	//
	static BOOL FileRemoveCopy(CString oldfile, CString newfile,BOOL bDel=TRUE);
	//string wstring로 변환
	static std::wstring AnsiToUnicode(const std::string& s);
	//
	static std::string wstringTostring(const std::wstring& strSrc);
	//
	static CString bstrToCString(BSTR bstr);
	//id로 폴더 경로 가지고 오기
	static BOOL GetCLSIDToFolderpath(HWND hwnd, int csidl, TCHAR* path);
	//환경변수이름의 경로 가지고 오기
	static BOOL GetPATHToFolderpath(LPCTSTR lpsrc, TCHAR*& path);
	//Driver sys파일 검사
	static BOOL FindDriverFile(LPCTSTR sys);
	//Program파일 밑에 파일 검사
	static BOOL FindProgramFile(LPCTSTR file);
	//파일 사이즈 구하기
	static DWORD FileSize(LPCTSTR file);
	//파일이 존재하는지 검사
	static DWORD_PTR ExistFile(CString rFilePath);
	//파일정보 가져오기
	static CString GetFileVersion(CString strPath);
};
#endif// __FILEHELPSTATIC_H__
