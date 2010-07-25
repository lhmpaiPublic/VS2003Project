
#ifndef __EXECUTION_H__
#define __EXECUTION_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  _RUN  CExecution
class CExecution
{
public:
	//생성자
	CExecution(void);
	//소멸자
	~CExecution(void);
	//실행중인 프로세서 핸들로 지금 실행상태인지 죽은 상태인지를 검사해 프로세서가 죽었으면 빠져나온다 CloseHandle를 호출하지 않아도 된다
	static BOOL ExitExe(HANDLE& hprocess);
	static DWORD WINAPI ThreadProc(LPVOID param);
	//실행파일을 실행 시킨다 bExitCode가 TRUE 일 경우 실행한 파일이 죽을  빠져 나온다
	static BOOL ActiveExe(LPCSTR ex,BOOL bExitCode=FALSE);
	//컴퓨터 리붓 명령
	static BOOL RebootComputer();
	static DWORD WINAPI RebootThreadProc(LPVOID param);
};
#endif// __EXECUTION_H__
