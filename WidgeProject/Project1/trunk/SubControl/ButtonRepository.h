
#ifndef __BUTTONREPOSITORY_H__
#define __BUTTONREPOSITORY_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CButtonRepository
{
	CAtlMap<UINT,HRGN> mapMask; 
	CAtlMap<UINT,vecBut> mapSkin; 
public:
	//持失切
	CButtonRepository(void);
	//社瑚切
	~CButtonRepository(void);
	void init();
	HRGN GethRen(UINT uid);
	vecBut GetSkin(UINT uid);
};
#endif// __BUTTONREPOSITORY_H__
