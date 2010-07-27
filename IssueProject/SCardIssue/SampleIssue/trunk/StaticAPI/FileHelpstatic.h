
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
	static int logfile(TCHAR* Format,...);
	//Folder를 찾는다
	static BOOL FindFileAndFolder(CString findfile);
	//특정 디렉토리 파일 목록을 삭제한다
	static BOOL DirectoryFindFileDelete(CString path, CString deletepath="");
	//디렉토리 검색
	static void FindFiles(char *path);
	//파일을 삭제한다
	static BOOL RemveFile(CString file);
	//
	static BOOL CreateReadFile(CString filename, vecString& file);
	//
	static BOOL CreateWriteFile(CString filename, vecString& file);
	//
	static BOOL CreateWriteFile(LPTSTR filename, LPTSTR file);
	//파일 읽기
	static DWORD readfile(CString sFName, LPBYTE& szReadFile);
};
#endif// __FILEHELPSTATIC_H__
