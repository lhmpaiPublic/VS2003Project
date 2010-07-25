
#ifndef __SERVER_H__
#define __SERVER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#define  _SERVER CServer
class CServer
{
public:
	//생성자
	CServer(void);
	//소멸자
	~CServer(void);
	void init();
	void err_quit(char* msg);
	int ConnectLoop();
	//메모리콘트롤 UDLL
	BOOL CloseServer;
	//받는 함수
	int recvn(SOCKET s, char* buf, int len , int flags);
	//클라이언트 데이타 쓰래드
	static UINT ClientThreadFunc (LPVOID pParam);
	//접속 쓰래드
	static UINT ThreadFunc (LPVOID pParam);
	//
	CWinThread* pThread;
};
#endif// __SERVER_H__
