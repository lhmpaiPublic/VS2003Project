#include <winsock.h>

int SockConnect(char *socketip, int port)
{
	int retval=0;
	int fd;
	struct sockaddr_in sa;

	int nTimeout;

	fd = socket (AF_INET, SOCK_STREAM, 0);
	if(fd < 0)
	{
		return -1;
	}

	memset (&sa, '\0', sizeof(sa));
	sa.sin_family      = AF_INET;
	sa.sin_addr.s_addr = inet_addr (socketip);		/* Server IP */
	sa.sin_port        = htons (port);				/* Server Port number */

	nTimeout = (2*1000);

	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, (char *)&nTimeout, sizeof(nTimeout) );
	setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, (char *)&nTimeout, sizeof(nTimeout) );	
	
	retval = connect(fd, (struct sockaddr*) &sa, sizeof(sa));
	if(retval < 0)
	{
		return retval;
	}

	return fd;
}

int SockOpenServer(int n_port)
{
	int			nSize = 1;
	int			nSockFd;
	struct		sockaddr_in serv_addr;

	if ((nSockFd = socket( AF_INET, SOCK_STREAM, 0)) < 0) return(nSockFd);

	if (setsockopt( nSockFd, SOL_SOCKET, SO_REUSEADDR,
					(char *) &nSize, sizeof(nSize)) < 0) {
		closesocket(nSockFd);
		return(-2);
	}

	memset( (char *) &serv_addr, 0x00, sizeof(serv_addr));
	serv_addr.sin_family			= AF_INET;
	serv_addr.sin_addr.s_addr		= htonl(INADDR_ANY);
	serv_addr.sin_port				= htons(n_port);

	if ( bind(nSockFd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
		return(-3);
	}

	listen( nSockFd, 100);

	return(nSockFd);
}

int SockSelectTimeOut(int fd, int timeout)
{
	int retval = 0;
	fd_set rset;
	struct timeval tm;

	tm.tv_usec	= 0;
	tm.tv_sec	= timeout;

	FD_ZERO(&rset);
	FD_SET((u_int)fd, &rset);

	retval = select(fd + 1, &rset, NULL, NULL, &tm);

	if (FD_ISSET(fd, &rset))
	{
		return retval;
	}
	return retval;
}

int SockRecvData(int fd, char *recvdata)
{
	char buff[4096];
	int ret;
	memset(buff, 0x00, sizeof(buff));

	ret = recv(fd, buff, sizeof(buff), 0);
	memcpy(recvdata, buff, ret);

	return ret;
}

int SockSendData(int fd, char *senddata)
{
	char buff[4096];
	int ret;
	memset(buff, 0x00, sizeof(buff));
	memcpy(buff, senddata, strlen(senddata));

	ret = send(fd, buff, strlen(buff), 0);

	return ret;
}

void SockClose(int fd)
{
    closesocket(fd);
}

int SockReceiveTimeOut(int fd, char *recvdata, int timeout)
{
	int retval = 0;

	char buff[4096];
	
	fd_set rset;
	struct timeval tm;

	tm.tv_usec	= 0;
	tm.tv_sec	= timeout;

	FD_ZERO(&rset);
	FD_SET((u_int)fd, &rset);

	retval = select(fd + 1, &rset, NULL, NULL, &tm);

	if (FD_ISSET(fd, &rset))
	{
		memset(buff, 0x00, sizeof(buff));

		retval = recv(fd, buff, sizeof(buff), 0);
		memcpy(recvdata, buff, retval);

		return retval;
	}
	return 0;
}