
#ifndef __STATICMYFILE_H__
#define __STATICMYFILE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <deque>
#include <string>
#include <xstring>
using namespace std;

#ifdef _UNICODE
#define tstring wstring
#else
#define tstring string
#endif 

typedef struct _PIDANDHWND{
	DWORD  pID;
	HWND   hWindow;
	tstring clsname;
} PIDANDHWND;

class CStaticMyFile
{
public:
	//생성자
	CStaticMyFile(void);
	//소멸자
	~CStaticMyFile(void);
	//디버그에서는 콘솔창에 아닐때는 로그를 찍는 함수
	//함수 위 플래그를 주석처리하고 안하고 해서 출력할지 안할지를 경정한다
	static int logfile(char* Format,...);
	//클래스 전역함수 선언 부분
	//파일 다이얼로그를 연다
	static CString Filedialog();
	//파일을 읽는다
	static CFile FileRead(CString szFilePath);
	//프로세서를 죽인다
	static BOOL ProcessKill(CString strProcessName);
	//프로세스를 실질적으로 죽이는 함수
	static BOOL KillProcessModule(DWORD dwPID, CString sProcessName);
	// 지금실행 되고있는 프로세서인가??
	static BOOL GetProcessModule(DWORD dwPID, CString sProcessName);

	//파일을 카피한다
	static void	FileCopy(HWND hwnd, CString frompath, CString topath);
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
	static void	CreateRegRun(LPCTSTR regValueName, const char* pBuffer);
	//Applet에 패스워드를 설정할때 hex트문자로 변환하기 위한 함수
	static CString Changcharbyhex(CString pass);
	//1Byte문자를 Hex2Byte로
	static CString Chang1Byteby2Hex(CString pass);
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

	static BOOL LaunchAppIntoDifferentSessionAll(tstring strPath);
	static BOOL EnablePrivilege(LPCTSTR szPrivilege);
	//특정 디렉토리 파일 목록을 삭제한다
	static BOOL DirectoryFindFileDelete(CString path, CString deletepath="");

	//자신이 실행 시킨 실행 Process를 확인해서 그에 대한 핸들 또는 클래스를 넘긴다
	static BOOL CALLBACK EnumWindowsProc(HWND hWindow, PIDANDHWND *lParam);
	static CWnd* WindowFromProcessID(DWORD pID,tstring sClsname);

	//하드웨어 검색 함수
	static int _tmain(CString DeviceName, BOOL bSmartCard=1);
	static HANDLE CreateDevice( );
	//PID VID로 장치 찾기
	static BOOL FindVIDPIDToDevice(LPCTSTR VENDORID, LPCTSTR PRODUCTID);
	static BOOL FindExistingDevice(LPTSTR pcDeviceId);

	static void Tokenize(const tstring& str, vector<int>& tokens, const string& delimiters=",");
};
#endif//#ifndef __STATICMYFILE_H__