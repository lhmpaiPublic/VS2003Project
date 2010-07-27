
#ifndef __MYTENCRYPT_H__
#define __MYTENCRYPT_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//--------------------------------------------------------------
//|
//|ISSUE 인터페이스
//|
//---------------------------------------------------------------
#define _SEEDX CinitEncryption::GetSeedxPointer()
#define _DES CinitEncryption::GetDESPointer()
interface myTEncrypt
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual void step(float _et=0)=0;
};

#endif //__MYTENCRYPT_H__