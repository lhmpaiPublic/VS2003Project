#include <WinSock2.h>
#include <stdlib.h>
#include <stdio.h>

#define  BUFSIZE 4096


void err_quit(char* msg)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,WSAGetLastError(),MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	::MessageBox(NULL, (LPCTSTR)lpMsgBuf, msg, MB_ICONERROR);
	LocalFree(lpMsgBuf);
	exit(-1);
}

void err_display(char* msg)
{
	LPVOID lpMsgBuf;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER|FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,WSAGetLastError(),MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	printf("[%s] %s",msg,(LPCTSTR)lpMsgBuf);
	LocalFree(lpMsgBuf);
}
int main(int argc, char* argv[])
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
	serveraddr.sin_port=htons(9000);
	serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	retval=bind(listen_sock, (SOCKADDR*)&serveraddr, sizeof(serveraddr));
	if(retval==SOCKET_ERROR) err_quit("bind()");
	//listen()
	retval= listen(listen_sock, SOMAXCONN);
	if(retval==SOCKET_ERROR) err_quit("listen()");

	//데이타통신할 변수
	SOCKET client_sock;
	SOCKADDR_IN clientaddr;
	int addrlen;
	char buf[BUFSIZE+1];
	while(1)
	{
		//accept()
		addrlen=sizeof(clientaddr);
		client_sock = accept(listen_sock, (SOCKADDR*)&clientaddr, &addrlen);
		if(client_sock==INVALID_SOCKET){err_display("accept()"); continue;}
		printf("\n[TCP 서버]클라이언트접속:IP주소=%s, 포트번호=%d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));
		//클라이언트와 데이타통신
		while (1)
		{
			//데이타받기
			retval = recv(client_sock, buf, BUFSIZE, 0);
			if(retval==SOCKET_ERROR){err_display("recv()"); break;}
			else if(retval==0) break;
			buf[retval]='\0';
			printf("[TCP/%s:%d]%s\n", inet_ntoa(clientaddr.sin_addr),ntohs(clientaddr.sin_port),buf);

			//데이타 보내기
			retval = send(client_sock, buf, retval, 0);
			if(retval==SOCKET_ERROR){err_display("send()"); break;}
		}
		//closesocket()
		closesocket(client_sock);
		printf("\n[TCP 서버]클라이언트종료:IP주소=%s, 포트번호=%d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));
	}
	//closesocket()
	closesocket(listen_sock);
	//윈속 종료
	WSACleanup();
	return 0;
}