
#ifndef __DLGGDIINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__
#define __DLGGDIINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|Calling 인터페이스
//|
//---------------------------------------------------------------
interface DlgGdiInterface
{
	virtual void DrawPaint(CDCHandle dc)=0;
	virtual void Show()=0;
	virtual void Hide()=0;
};

#endif //__DLGGDIINTERFACE_B7A15A9D01DC403996FC45F7F92F52D3_H__