
#include "stdAfx.h"
#include "EncrypSeedx.h"
#include "TemplateEncrypSeedx.h"

myTEncrypt* CinitEncryption::Seedx=NULL;

//持失切
CinitEncryption::CinitEncryption(void)
{
}
//社瑚切
CinitEncryption::~CinitEncryption(void)
{
	delete ((CTemplateEncrypSeedx<CEncrypSeedx> *)Seedx); Seedx=NULL;
}
void CinitEncryption::init()
{
	CTemplateEncrypSeedx<CEncrypSeedx> *ptSeedx = new CTemplateEncrypSeedx<CEncrypSeedx>();
	CEncrypSeedx* pSeedx = new CEncrypSeedx;
	pSeedx->init();
	ptSeedx->SetClass(pSeedx);
	ptSeedx->SetCallfunc(&CEncrypSeedx::Callfunc);
	ptSeedx->SetMan_SessionKeyGeneration(&CEncrypSeedx::Man_SessionKeyGeneration);
	ptSeedx->SetSeed_Encrypt(&CEncrypSeedx::Seed_Encrypt);
	Seedx = ptSeedx;
}
