
#ifndef __DLGREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DLGREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|인터페이스
//|
//---------------------------------------------------------------
interface DlgRepoInterface
{
	virtual vecDlgRgn GethRen(UINT uid)=0;
	virtual CRgnHandle GethRen(UINT uid, UINT Num)=0;
	virtual vecDlgSkin GetSkin(UINT uid)=0;
	virtual CBitmapHandle  GetSkin(UINT uid, UINT Num)=0;
};

#endif //__DLGREPOINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__