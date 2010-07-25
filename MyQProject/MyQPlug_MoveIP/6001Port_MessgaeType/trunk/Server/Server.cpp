
#include "stdAfx.h"
#include "../Memory/UDLLControl.h"
#include "Server.h"

#define  SSERVER_PORT 20001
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
CServer::CServer(void):
CloseServer(TRUE),
pThread(NULL)
{
}
//--------------------------------------------------------------
//|
//|소멸자
//|
//---------------------------------------------------------------
CServer::~CServer(void)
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
void CServer::init()
{
	pThread = AfxBeginThread(ThreadFunc,(PVOID)this);
	if(pThread)
	{
		pThread->m_bAutoDelete = FALSE;
	}
}
UINT CServer::ThreadFunc (LPVOID pParam)
{
	CServer* pdlg = (CServer*) pParam;
	pdlg->ConnectLoop();
	return 0;
}
//--------------------------------------------------------------
//|
//|Error 처리 메시지
//|
//---------------------------------------------------------------
void CServer::err_quit(char* msg)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,WSAGetLastError(),MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	::MessageBox(NULL, (LPCTSTR)lpMsgBuf, msg, MB_ICONERROR);
	LocalFree(lpMsgBuf);
	exit(-1);
}
//--------------------------------------------------------------
//|
//|서버 루프
//|
//---------------------------------------------------------------
typedef struct _SockData{SOCKET client_sock; SOCKADDR_IN clientaddr;}SockData;
int CServer::ConnectLoop()
{
	int retval;
	WSADATA wsa;
	if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
		return -1;
	//socket()
	SOCKET listen_sock = socket(AF_INET, SOCK_STREAM,0);
	if(listen_sock==INVALID_SOCKET) err_quit("socket()");
	//connect()
	SOCKADDR_IN serveraddr;
	ZeroMemory(&serveraddr, sizeof(serveraddr));
	serveraddr.sin_family=AF_INET;
	serveraddr.sin_port=htons(SSERVER_PORT);
	serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	retval=bind(listen_sock, (SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR) err_quit("bind()");
	//listen()
	retval= listen(listen_sock, SOMAXCONN);
	if(retval==SOCKET_ERROR) err_quit("listen()");

	//데이타통신할 변수
	SockData data;
	int addrlen;
	while(CloseServer)
	{
		//accept()
		addrlen=sizeof(data.clientaddr);
		data.client_sock = accept(listen_sock, (SOCKADDR*)&data.clientaddr, &addrlen);
		if(data.client_sock==INVALID_SOCKET){_SFILE::logfile("accept()continue"); continue;}
		_SFILE::logfile("\n[TCP 서버]클라이언트접속:IP주소=%s, 포트번호=%d\n", inet_ntoa(data.clientaddr.sin_addr), ntohs(data.clientaddr.sin_port));
		CWinThread* pClientThread = AfxBeginThread(ClientThreadFunc,(PVOID)&data);
		if(pClientThread)
		{
			pClientThread->m_bAutoDelete = TRUE;
		}
	}
	//closesocket()
	closesocket(listen_sock);
	//윈속 종료
	WSACleanup();
	return 0;
}
UINT CServer::ClientThreadFunc (LPVOID pParam)
{
	int retval;
	char buf[HKM_BUF+1];
	char sbuf[HKM_BUF+1]={0,};
	SockData sockdata = *(SockData*)pParam;
	//클라이언트와 데이타통신
	while (1)
	{
		//데이타받기
		ZeroMemory(&buf,sizeof(buf));
		retval = recv(sockdata.client_sock, buf, HKM_BUF, 0);
		if(retval==SOCKET_ERROR){_SFILE::logfile("recv()brack"); break;}
		else if(retval==0) 
		{
			_SFILE::logfile("[TCP/%s:%d]접속해지\n", inet_ntoa(sockdata.clientaddr.sin_addr),ntohs(sockdata.clientaddr.sin_port));
			break;
		}
		buf[retval]='\0';
		_SFILE::logfile("[TCP/%s:%d]데이타:%s\n", inet_ntoa(sockdata.clientaddr.sin_addr),ntohs(sockdata.clientaddr.sin_port),buf);
	
		//보낼 데이타
		ZeroMemory(&sbuf,sizeof(sbuf));
		char* addr = inet_ntoa(sockdata.clientaddr.sin_addr);
		memcpy(sbuf,addr,strlen(addr));
		//CUDLLControl::UDLL->ReciveWebCashData(buf,sbuf);
		//데이타 보내기
		int senddatalen = (int)strlen(sbuf);
		if(senddatalen)
		{
			retval = send(sockdata.client_sock, sbuf, senddatalen, 0);
			if(retval==SOCKET_ERROR){_SFILE::logfile("send()brack"); break;}
		}
	}
	//closesocket()
	closesocket(sockdata.client_sock);
	return 0;
}