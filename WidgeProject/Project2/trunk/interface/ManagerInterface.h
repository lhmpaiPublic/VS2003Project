
#ifndef __MANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __MANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|Animation그리기 인터페이스
//|
//---------------------------------------------------------------
interface ManagerInterface
{
	virtual void step(float et)=0;
	virtual void Draw()=0;
	virtual void releaseDlgManager()=0;
};

#endif //__MANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__