
#ifndef __WATCHINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __WATCHINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|Calling 인터페이스
//|
//---------------------------------------------------------------
interface WatchInterface
{
	virtual void Show()=0;
	virtual void Hide()=0;
	virtual void step(float et)=0;
	virtual void Draw()=0;
};

#endif //__WATCHINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__