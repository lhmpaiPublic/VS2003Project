
#include "stdAfx.h"
#include "SCardIssue.h"
#include "TemplateSCardIssue.h"

myTSCardIssue* CinitSCardIssue::Issue=NULL;
//持失切
CinitSCardIssue::CinitSCardIssue(void)
{
}
//社瑚切
CinitSCardIssue::~CinitSCardIssue(void)
{
	delete ((CTemplateSCardIssue<CSCardIssue> *)Issue); Issue=NULL;
}
void CinitSCardIssue::init()
{
	CTemplateSCardIssue<CSCardIssue> *ptIssue = new CTemplateSCardIssue<CSCardIssue>();
	CSCardIssue* pIssue = new CSCardIssue;
	pIssue->init();
	ptIssue->SetClass(pIssue);
	ptIssue->SetCallfunc(&CSCardIssue::Callfunc);
	ptIssue->SetTakeScardInfo(&CSCardIssue::TakeSCardInfo);
	ptIssue->SetDeleteScardInfo(&CSCardIssue::DeleteSCardInfo);
	ptIssue->SetPrograssSetting(&CSCardIssue::PrograssSetting);
	ptIssue->SetPrograssString(&CSCardIssue::PrograssString);
	ptIssue->SetIssueFunc(&CSCardIssue::IssueFunc);
	Issue = ptIssue;
	pIssue->MakeThread();
}
void CinitSCardIssue::StartEvent()
{
	(((CTemplateSCardIssue<CSCardIssue> *)Issue)->GetClass())->StartEvent();
}