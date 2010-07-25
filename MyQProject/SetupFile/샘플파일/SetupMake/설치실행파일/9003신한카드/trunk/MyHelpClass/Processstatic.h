
#ifndef __PROCESSSTATICE_H__
#define __PROCESSSTATICE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _PROC  CProcessstatic
class CProcessstatic
{
public:
	//생성자
	CProcessstatic(void);
	//소멸자
	~CProcessstatic(void);
	//윈도우 버전 스트링 값
	static CString OSversion;
	//윈도우 버전 스트링 세팅 함수
	static BOOL WindowsVersion();
	//프로세서를 죽인다
	static BOOL ProcessKill(CString strProcessName);
	//프로세스를 실질적으로 죽이는 함수
	static BOOL KillProcessModule(DWORD dwPID, CString sProcessName);
	// 지금실행 되고있는 프로세서인가??
	static BOOL GetProcessModule(DWORD dwPID, CString sProcessName);

	//실행중인 프로세서 핸들얻기 얻은 핸들을 꼭 해지할것
	static HANDLE ProcessHandle(CString strProcessName);
	//프로세스가 실행되고 있는가를 알아보기 위한 함수
	static bool ExistProcess(CString strProcessName);
	//프로세스가 실행되고 있으면 
	static bool ExistKillProcess(std::deque<CString> dat);
	//실행되고 있는 프로세스가 있는가
	static bool FindProcess(std::deque<CString> dat);
	//비스타에서 상위 SendMessage 등록
	static BOOL AddMessageFilter(UINT* pMessages,int count);
	//비스타 운영체제에서 실행 상태인가?
	static BOOL GetWidowsVersion(CString ver);

	//윈도우 창 지우기
	static BOOL KillWndMemory(char root);
	//시스템 창 지우기
	static BOOL KillSystemWindow(CString sysname);

};
#endif// __PROCESSSTATICE_H__
