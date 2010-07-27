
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
void CinitSCardIssue::init(vecString capdata)
{
	CTemplateSCardIssue<CSCardIssue> *ptIssue = new CTemplateSCardIssue<CSCardIssue>();
	CSCardIssue* pIssue = new CSCardIssue;
	pIssue->init(capdata);
	ptIssue->SetClass(pIssue);
	ptIssue->SetCallfunc(&CSCardIssue::Callfunc);
	ptIssue->SetTakeScardInfo(&CSCardIssue::TakeSCardInfo);
	ptIssue->SetIssueThreadFind(&CSCardIssue::IssueThreadFind);
	ptIssue->SetDeleteScardInfo(&CSCardIssue::DeleteSCardInfo);
	ptIssue->SetPrograssSetting(&CSCardIssue::PrograssSetting);
	ptIssue->SetPrograssString(&CSCardIssue::PrograssString);
	ptIssue->SetIssueFunc(&CSCardIssue::IssueFunc);
	Issue = ptIssue;
	pIssue->MakeThread();
}
void CinitSCardIssue::StartEvent(BOOL binit, BOOL bapp, BOOL bMag, BOOL bquiry, BOOL bmybiinfo)
{
	(((CTemplateSCardIssue<CSCardIssue> *)Issue)->GetClass())->StartEvent(binit, bapp, bMag, bquiry, bmybiinfo);
}
void CinitSCardIssue::CapFileLoading(vecString cappath)
{
	(((CTemplateSCardIssue<CSCardIssue> *)Issue)->GetClass())->CapFileLoading(cappath);
}
void CinitSCardIssue::AppletDel(vecDelApp Appdel)
{
	(((CTemplateSCardIssue<CSCardIssue> *)Issue)->GetClass())->DelEvent(Appdel);
}
void CinitSCardIssue::FuseSet(BOOL bFuse)
{
	(((CTemplateSCardIssue<CSCardIssue> *)Issue)->GetClass())->FuseSet(bFuse);
}