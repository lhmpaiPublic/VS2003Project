
#include "stdAfx.h"
#include "SCardinfo.h"
#include "TemplateSCard.h"


myTSCard* CInitSCardinfo::card=NULL;
//持失切
CInitSCardinfo::CInitSCardinfo(void)
{
}
//社瑚切
CInitSCardinfo::~CInitSCardinfo(void)
{
	delete ((CTemplateSCard<CSCardinfo> *)card); card=NULL;
}
void CInitSCardinfo::init()
{
	CTemplateSCard<CSCardinfo> *ptempcard = new CTemplateSCard<CSCardinfo>();
	CSCardinfo* cardinfo = new CSCardinfo;
	cardinfo->init();
	ptempcard->SetClass(cardinfo);
	ptempcard->SetCallfunc(&CSCardinfo::Callfunc);
	ptempcard->SetTakeScardInfo(&CSCardinfo::TakeSCardList);
	ptempcard->SetScardInfo(&CSCardinfo::SCDeviceInfo);
	ptempcard->SetScardInfoDel(&CSCardinfo::SCDeviceInfoDel);
	ptempcard->Setstep(&CSCardinfo::step);
	ptempcard->SetSCardConnect(&CSCardinfo::SCardConnect);
	ptempcard->SetSCardDisConnect(&CSCardinfo::SCardDisConnect);
	ptempcard->SetCommandT0(&CSCardinfo::CommandT0);
	ptempcard->SetCommandT1(&CSCardinfo::CommandT1);
	ptempcard->SetCommandAll(&CSCardinfo::CommandAll);
	card = ptempcard;
}