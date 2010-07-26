
#ifndef __BASEDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __BASEDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//| 인터페이스
//|
//---------------------------------------------------------------
interface BaseDlgInterface
{
	virtual void CloseDialog()=0;
	virtual void SetMaskDraw(float et)=0;
	virtual void Draw()=0;
	virtual void SetAnimation(BOOL bAllani)=0;
};

#endif //__BASEDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__