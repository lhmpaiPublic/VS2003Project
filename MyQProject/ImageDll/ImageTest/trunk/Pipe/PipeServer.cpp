
#include "stdAfx.h"
#include "PipeServer.h"
#include "Property.h"

//--------------------------------------------------------------
//|
//|전역변수
//|
//---------------------------------------------------------------

//--------------------------------------------------------------
//|
//|생성자
//|
//---------------------------------------------------------------
CPipeServer::CPipeServer(void):
hPipe(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CPipeServer::~CPipeServer(void)
{
	if(pThread)
	{
		if(pThread->m_hThread)
		{
			pThread->PostThreadMessage(WM_QUIT, 0,0);
		}
	}
}
//--------------------------------------------------------------
//|
//|초기화
//|
//---------------------------------------------------------------
BOOL CPipeServer::init()
{
	hPipe = CreateNamedPipe( 
		PIPENAME,                 // pipe name 
		PIPE_ACCESS_DUPLEX,       // read/write access 
		PIPE_TYPE_MESSAGE |       // message type pipe 
		PIPE_READMODE_MESSAGE |   // message-read mode 
		PIPE_WAIT,                // blocking mode 
		PIPE_UNLIMITED_INSTANCES, // max. instances  
		OUT_BUFF_SIZE,            // output buffer size 
		IN_BUFF_SIZE,             // input buffer size 
		NMPWAIT_USE_DEFAULT_WAIT, // client time-out 
		NULL);                    // default security attribute 

	if ( hPipe == INVALID_HANDLE_VALUE )
	{
		_SFILE::logfile("fail to CreateNamedPipe(), %d\n", GetLastError());
		return FALSE;
	}
	pThread = AfxBeginThread(PipeThreadFunc,(PVOID)hPipe);
	if(pThread)
	{
		pThread->m_bAutoDelete = FALSE;
	}
	return TRUE;
}
UINT CPipeServer::PipeThreadFunc(LPVOID pParam)
{
	int nLen = 0;
	DWORD dwWrite = 0;
	DWORD cbRead = 0;
	time_t tNow = 0;
	struct tm *t = NULL;
	BOOL bRet = FALSE;
	char szTime[0xFF] = {0};
	HANDLE hPipe = (HANDLE)pParam;
	while (1)
	{
		if ( ConnectNamedPipe(hPipe, NULL) )
		{
			_SFILE::logfile("접속");
			bRet = ReadFile(hPipe, szTime, 0xFF, &cbRead, NULL);
			_SFILE::logfile("받은데이타:%s",szTime);
			tNow = time(0);
			t = localtime(&tNow);
			nLen = _snprintf(szTime, 0xFF, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);
			bRet = WriteFile(hPipe, szTime, nLen, &dwWrite, NULL);
			if ( (!bRet) || (nLen != (int)dwWrite))
			{
				_SFILE::logfile("fail to WriteFile, %d\n", GetLastError());
				DisconnectNamedPipe(hPipe);
				continue;
			}
			_SFILE::logfile("보낼데이타:%s",szTime);
			FlushFileBuffers(hPipe);
			DisconnectNamedPipe(hPipe);
		}
	}
	return 0;
}