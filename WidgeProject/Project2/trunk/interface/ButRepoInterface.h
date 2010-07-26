
#ifndef __BUTREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __BUTREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|인터페이스
//|
//---------------------------------------------------------------
interface ButRepoInterface
{
	virtual HRGN GethRen(UINT uid)=0;
	virtual vecbmBut GetSkin(UINT uid)=0;
};

#endif //__BUTREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__