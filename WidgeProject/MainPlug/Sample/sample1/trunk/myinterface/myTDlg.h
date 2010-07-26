
#ifndef __MYTDLG_H__
#define __MYTDLG_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
//--------------------------------------------------------------
//|
//|다이얼로그 인터페이스
//|
//---------------------------------------------------------------
interface myTDlg
{
	virtual void init()=0;
	virtual void Show()=0;
	virtual void Hide()=0;
	virtual void SetPos()=0;
	virtual CString Callfunc(UINT callfunc)=0;
	virtual void step(float _et=0)=0;
};

#endif //__MYTDLG_H__