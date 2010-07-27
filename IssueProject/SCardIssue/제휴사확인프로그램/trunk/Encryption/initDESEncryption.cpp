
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
void CinitDESEncryption::init()
{
	CTemplateEncrypDES<CEncrypDES> *ptDes = new CTemplateEncrypDES<CEncrypDES>();
	CEncrypDES* pDes = new CEncrypDES;
	pDes->init();
	ptDes->SetClass(pDes);
	ptDes->SetCallfunc(&CEncrypDES::Callfunc);
	Des = ptDes;
}
