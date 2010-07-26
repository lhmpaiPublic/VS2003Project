
#ifndef __BUTTONREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __BUTTONREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CButtonRepository : public ButRepoInterface
{
	CAtlMap<UINT,HRGN> mapMask; 
	CAtlMap<UINT,vecbmBut> mapSkin; 
public:
	//----------------인터페이스 재정의 -------------//
	virtual HRGN GethRen(UINT uid);
	virtual vecbmBut GetSkin(UINT uid);
	//================================================//
	//생성자
	CButtonRepository(void);
	//소멸자
	~CButtonRepository(void);
	void init();
};
#endif// __BUTTONREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__
