
#include "stdAfx.h"
#include "EncrypDES.h"
#include "TemplateEncrypDES.h"

myTDESEncrypt* CinitDESEncryption::Des=NULL;
//持失切
CinitDESEncryption::CinitDESEncryption(void)
{
}
//社瑚切
CinitDESEncryption::~CinitDESEncryption(void)
{
	delete ((CTemplateEncrypDES<CEncrypDES> *)Des); Des=NULL;
}
CString StrToEnc(CString szSour, CString szKey, int nFlag);
int SessionKeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] );
int VOP_MAC(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum );
int MAC_KeyGeneration_SCP02( BYTE szCardRandom[] , BYTE szHostRandom[] , BYTE szKey[] , BYTE szResult[] );
int VOP_MAC_SCP02(BYTE * Sv , BYTE * PBlock , BYTE * Key , int nNum );
void CinitDESEncryption::init()
{
	CTemplateEncrypDES<CEncrypDES> *ptDes = new CTemplateEncrypDES<CEncrypDES>();
	CEncrypDES* pDes = new CEncrypDES;
	pDes->init();
	ptDes->SetClass(pDes);
	ptDes->SetCallfunc(&CEncrypDES::Callfunc);
	ptDes->SetStrToEnc(&CEncrypDES::StrToEnc);
	ptDes->SetSessionKeyGeneration_SCP02(&CEncrypDES::SessionKeyGeneration_SCP02);
	ptDes->SetVOP_MAC(&CEncrypDES::VOP_MAC);
	ptDes->SetMAC_KeyGeneration_SCP02(&CEncrypDES::MAC_KeyGeneration_SCP02);
	ptDes->SetVOP_MAC_SCP02(&CEncrypDES::VOP_MAC_SCP02);
	Des = ptDes;
}
