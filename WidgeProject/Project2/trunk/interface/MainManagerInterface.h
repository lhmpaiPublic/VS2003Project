
#ifndef __MAINMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __MAINMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|Animation그리기 인터페이스
//|
//---------------------------------------------------------------
interface MainManagerInterface : ManagerInterface
{
	virtual void SetAnimation()=0;
	virtual void ShowWin(int nShow=SW_SHOW)=0;
};

#endif //__MAINMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__