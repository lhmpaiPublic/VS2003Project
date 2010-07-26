
#ifndef __SUBDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUBDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//| 인터페이스
//|
//---------------------------------------------------------------
interface SubDlgInterface : BaseDlgInterface
{
	virtual void Show(int nCmdShow)=0;
};

#endif //__SUBDLGINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__