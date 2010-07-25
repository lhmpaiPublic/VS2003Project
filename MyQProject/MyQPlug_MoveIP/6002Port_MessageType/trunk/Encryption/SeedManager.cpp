// Crypt.cpp: implementation of the CCrypt class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "SeedManager.h"
#include "seedx.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define SEEDKEY_BUF 32
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSeedManager::CSeedManager()
{
}

CSeedManager::~CSeedManager()
{
}
//--------------------------------------------------------------
//|
//|seedx 알고리즘으로 보안 데이타를 저장한다
//|
//---------------------------------------------------------------
CString CSeedManager::PinDeCrypt(BYTE* userkey,CString pin)
{
	///////////////////////////////////////////////////////////////////////////////////////////
	//static BYTE pbUserKey[] = {0x70,0x6C,0x67,0x4B,0x4C,0x37,0x6A,0x4A,0x6F,0x74,0x69,0x75,0x51,0x79,0x6E,0x41};
	DWORD pdwRoundKey[SEEDKEY_BUF];
	BYTE pbData[SEEDKEY_BUF];
	memset(pdwRoundKey,0,sizeof(DWORD)*SEEDKEY_BUF);
	memset(pbData,'0',sizeof(BYTE)*SEEDKEY_BUF);
	//for( int i = 0 ; i < SEEDKEY_BUF ; i++)
	//	pdwRoundKey[i] = 0x30;

	for( int j = 0 ; j < pin.GetLength() / 2; j++ )
	{
		pbData[j] = (((BYTE)pin.GetAt(j*2)) & 0x0F) << 4;

		if( (BYTE)pin.GetAt(j*2) > 0x39 )
			pbData[j] += 0x90;

		pbData[j] |= ((BYTE)pin.GetAt(j*2+1)) & 0x0F;

		if( (BYTE)pin.GetAt(j*2+1) > 0x39 )
			pbData[j] += 0x09;
	}
	SeedEncRoundKey (pdwRoundKey, userkey);
	SeedDecrypt (pbData,pdwRoundKey); //Decryption	
	CString text=_STRING::Changbytetohex(pbData,SEEDKEY_BUF);
	return text;
}