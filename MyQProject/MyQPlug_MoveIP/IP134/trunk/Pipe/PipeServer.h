
#ifndef __PIPESERVER_H__
#define __PIPESERVER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CPipeServer
{
public:
	//생성자
	CPipeServer(void);
	//소멸자
	~CPipeServer(void);
	BOOL init();
	HANDLE hPipe;
	//쓰래드
	static UINT PipeThreadFunc (LPVOID pParam);
	//
	CWinThread* pThread;
};
#endif// __PIPESERVER_H__
