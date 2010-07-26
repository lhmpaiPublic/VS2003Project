
#ifndef __MYTSCARD_H__
#define __MYTSCARD_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|스마트카드 인터페이스
//|
//---------------------------------------------------------------
#define _SCARD CInitSCardinfo::GetSCPointer()
interface myTSCard
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual void TakeSCardInfo()=0;
	virtual void LoadSCardInfo()=0;
	virtual void step(float _floop=0)=0;
};

#endif //__MYTSCARD_H__