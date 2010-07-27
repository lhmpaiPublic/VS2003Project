
#ifndef __MYTDESENCRYPT_H__
#define __MYTDESENCRYPT_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|ISSUE 인터페이스
//|
//---------------------------------------------------------------
#define _DES CinitDESEncryption::GetDESPointer()
interface myTDESEncrypt
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual void step(float _et=0)=0;
};

#endif //__MYTENCRYPT_H__