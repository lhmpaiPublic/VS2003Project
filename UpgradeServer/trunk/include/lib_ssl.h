int SSL_SendData(SSL *ssl, char *data, int datasize)
{
    int ret;

	ret = SSL_write((SSL *)ssl, (char *)data, (int)datasize);

	return ret;
}

int SSL_RecvData(SSL *ssl, char *data, int datasize)
{
	int ret;
   
	ret = SSL_read((SSL *)ssl, (char *)data, (int)datasize);
	
	return ret;
}

int SSL_SelectTimeOut(int fd, int timeout)
{
	int ret = 0;
	fd_set rset;
	struct timeval tm;

	tm.tv_usec	= 0;
	tm.tv_sec	= timeout;

	FD_ZERO(&rset);
	FD_SET((u_int)fd, &rset);

	ret = select(fd + 1, &rset, NULL, NULL, &tm);

	if (FD_ISSET(fd, &rset))
	{
		return ret;
	}
	return ret;
}