
#include "stdAfx.h"
#include "EncrypDES.h"
#include "DES.h"

//생성자
CEncrypDES::CEncrypDES(void)
{
}
//소멸자
CEncrypDES::~CEncrypDES(void)
{
}
void CEncrypDES::init()
{
}
void CEncrypDES::Callfunc(UINT callfunc)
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
//입력 최대 16, 출력 최대 32로 제한
CString CEncrypDES::StrToEnc(CString szSour, CString szKey, int nFlag)
{
	CString szTemp, szNSour;
	BYTE DesKey[MAX_PATH],DesData[MAX_PATH],DesResult[MAX_PATH],DesTemp[MAX_PATH],szTEMP[MAX_PATH];


	_TYPE::StrToBCD((LPSTR&)szSour,szSour.GetLength(),&szTEMP[0]);		
	for (int i=0;i<16;i++) DesData[i] = szTEMP[i];

	_TYPE::StrToBCD((LPSTR&)szKey,32,&szTEMP[0]);
	for (i=0;i<16;i++) DesKey[i] = szTEMP[i];

	if (nFlag == 0) 
		Encipher_TowKey(&DesData[0],&DesKey[0],&DesResult[0]);
	else if (nFlag == 1) 
		Decipher_TwoKey(&DesData[0],&DesKey[0],&DesResult[0]);
	DesResult[15]='\0';

	memset(DesTemp, 0x00, 32);
	_TYPE::BCDToStr(&DesResult[0],16,&DesTemp[0]);
	szTemp = szTemp + DesTemp;

	return szTemp;
}
int CEncrypDES::SessionKeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] )
{
	int nRet = 0 ;
	BYTE szData[20] ;

	memset( szData , 0x00 , 20 ) ;
	szData[0] = 0x01;
	szData[1] = 0x82;
	memcpy( &szData[2] , &szCardRandom[0] , 2 ) ;
	Encipher_CBC(szData, szKey, szResult); 
	return nRet ;
}