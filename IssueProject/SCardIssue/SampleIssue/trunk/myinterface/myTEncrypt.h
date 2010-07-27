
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
interface myTEncrypt
{
	virtual void Callfunc(UINT callfunc)=0;
	virtual void step(float _et=0)=0;
	virtual int Man_SessionKeyGeneration( BYTE szCardRandom[], BYTE szHostRandom[], BYTE szKey[], BYTE szResult[])=0;
	virtual int Seed_Encrypt(int nMode, BYTE *inData, int nLen, BYTE nKey[])=0;
};

#endif //__MYTENCRYPT_H__