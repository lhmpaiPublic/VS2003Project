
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
	virtual CString StrToEnc(CString szSour, CString szKey, int nFlag=0)=0;
	virtual int SessionKeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )=0;
	virtual int VOP_MAC(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum )=0;
	virtual int MAC_KeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )=0;
	virtual int VOP_MAC_SCP02(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum )=0;
};

#endif //__MYTENCRYPT_H__