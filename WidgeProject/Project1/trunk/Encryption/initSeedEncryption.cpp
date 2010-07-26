
#include "stdAfx.h"
#include "EncrypSeedx.h"
#include "EncrypDES.h"
#include "TemplateEncrypSeedx.h"
#include "TemplateEncrypDES.h"

myTEncrypt* CinitEncryption::Seedx=NULL;
myTEncrypt* CinitEncryption::Des=NULL;
//持失切
CinitEncryption::CinitEncryption(void)
{
}
//社瑚切
CinitEncryption::~CinitEncryption(void)
{
	delete ((CTemplateEncrypSeedx<CEncrypSeedx> *)Seedx); Seedx=NULL;
	delete ((CTemplateEncrypDES<CEncrypDES> *)Des); Des=NULL;
}
void CinitEncryption::init()
{
	CTemplateEncrypSeedx<CEncrypSeedx> *ptSeedx = new CTemplateEncrypSeedx<CEncrypSeedx>();
	CEncrypSeedx* pSeedx = new CEncrypSeedx;
	pSeedx->init();
	ptSeedx->SetClass(pSeedx);
	ptSeedx->SetCallfunc(&CEncrypSeedx::Callfunc);
	Seedx = ptSeedx;

	CTemplateEncrypDES<CEncrypDES> *ptDes = new CTemplateEncrypDES<CEncrypDES>();
	CEncrypDES* pDes = new CEncrypDES;
	pDes->init();
	ptDes->SetClass(pDes);
	ptDes->SetCallfunc(&CEncrypDES::Callfunc);
	Des = ptDes;
}
