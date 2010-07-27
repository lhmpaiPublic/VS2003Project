#ifndef __ENCRYPSEEDX_H__
#define __ENCRYPSEEDX_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CEncrypSeedx
{
public:
	//持失切
	CEncrypSeedx(void);
	//社瑚切
	~CEncrypSeedx(void);
	void init();
	void Callfunc(UINT callfunc);
};
#endif//#ifndef __ENCRYPSEEDX_H__
