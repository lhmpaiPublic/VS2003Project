
#ifndef __DIALOGREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DIALOGREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CDialogRepository : public DlgRepoInterface
{
	CAtlMap<UINT,vecDlgRgn> mapMask; 
	CAtlMap<UINT,vecDlgSkin> mapSkin; 
public:
	//-------------인터페이스 재정의 ------------------//
	virtual vecDlgRgn GethRen(UINT uid);
	virtual CRgnHandle GethRen(UINT uid, UINT Num);
	virtual vecDlgSkin GetSkin(UINT uid);
	virtual CBitmapHandle  GetSkin(UINT uid, UINT Num);
	//================================================//
	//생성자
	CDialogRepository(void);
	//소멸자
	~CDialogRepository(void);
	void init();
};
#endif// __DIALOGREPOSITORY_B7A15A9D01DC403996FC45F7F92F52D3_H__
