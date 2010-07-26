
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
	ptempcard->SetLoadScardInfo(&CSCardinfo::LoadSCardInfo);
	ptempcard->Setstep(&CSCardinfo::step);
	card = ptempcard;
}