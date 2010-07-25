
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

	//파일 삭제
	static BOOL deletefile(CString filepath);
	//파일 복사
	static BOOL copyfile(CString ofile,CString cfile);
	//
	static BOOL FileRemoveCopy(CString oldfile, CString newfile,BOOL bDel=TRUE);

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
	static DWORD ExistFile(CString rFilePath);
	//파일정보 가져오기
	static CString GetFileVersion(CString strPath);
	//실행파일 경로 알아오기
	static CString determineSelfDir();
	//파일 정보 스트링 0.0.0.0 형태로 가지고 오기
	static CString GetFileVersion_P(LPCTSTR pullpath);

	static TCHAR ProgramPath[MAX_PATH];
	static CString ProgramPathMake(LPCTSTR file);
};
#endif// __FILEHELPSTATIC_H__
