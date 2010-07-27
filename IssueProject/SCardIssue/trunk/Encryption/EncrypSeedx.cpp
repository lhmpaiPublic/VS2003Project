
#include "stdAfx.h"
#include "EncrypSeedx.h"
#include "seedx.h"

//생성자
CEncrypSeedx::CEncrypSeedx(void)
{
}
//소멸자
CEncrypSeedx::~CEncrypSeedx(void)
{
}
void CEncrypSeedx::init()
{
}
void CEncrypSeedx::Callfunc(UINT callfunc)
{
	switch(callfunc)
	{
	case 0:MessageBox(NULL,_T("1"),_T(""),MB_OK);
		break;
	case 1:MessageBox(NULL,_T("2"),_T(""),MB_OK);
		break;
	default:MessageBox(NULL,_T("3"),_T(""),MB_OK);
		break;
	}
}
int CEncrypSeedx::Seed_Encrypt(int nMode, BYTE *inData, int nLen, BYTE nKey[])
{
	//입력 16 Byte, 키 16 Byte, 출력 16 Byte
	DWORD pdwRoundKey[32];
	/* Key Schedule Algorithm */
	SeedEncRoundKey(pdwRoundKey, nKey);	
	if ( nMode == 0 )
	{
		SeedEncrypt(inData, pdwRoundKey);	/* Encryption Algorithm */
	}
	else
	{
		SeedDecrypt(inData, pdwRoundKey);	/* Decryption Algorithm */
	}

	return 0;
}
int CEncrypSeedx::Man_SessionKeyGeneration( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	BYTE szData[20] ;
	BYTE szData2[20] ;
	BYTE szTEMP[20];

	memset( szData , 0x00 , 20 ) ;
	memset( szTEMP , 0x00 , 20 ) ;
	memcpy( szData , &szCardRandom[0] , 16 ) ;
	Seed_Encrypt(0, szData, 16, szKey);

	memset( szData2 , 0x00 , 20 ) ;
	memset( szResult , 0x00 , 20 ) ;
	memcpy( szData2 , &szHostRandom[0] , 16 ) ;
	Seed_Encrypt(0, szData2, 16, szData);

	memcpy( szResult, szData2, 16);
	return 1 ;
}