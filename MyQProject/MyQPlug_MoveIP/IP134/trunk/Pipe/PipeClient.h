
#ifndef __PIPECLIENT_H__
#define __PIPECLIENT_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CPipeClient
{
public:
	//持失切
	CPipeClient(void);
	//社瑚切
	~CPipeClient(void);
	void init();
	HANDLE hPipe;
};
#endif// __PIPECLIENT_H__
