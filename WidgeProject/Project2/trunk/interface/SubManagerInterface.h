
#ifndef __SUBMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __SUBMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|인터페이스
//|
//---------------------------------------------------------------
interface SubManagerInterface : ManagerInterface
{
	virtual void CallSubDlg(UINT nSubId)=0;
};

#endif //__SUBMANAGERINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__