#include "stdAfx.h"
#include "WidgetUpdateDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BOOL CInstallClassManager::bUnInstall=FALSE;
//생성자
CInstallClassManager::CInstallClassManager(void)
{
	MemDlg.clear();
}
//소멸자
CInstallClassManager::~CInstallClassManager(void)
{
	DeleteDlgClass();
}
/***************초기화 함수******************************************************/
BOOL CInstallClassManager::init()
{
	initDlgClass();
	return TRUE;
}
BOOL CInstallClassManager::reinit()
{
	return TRUE;
}
BOOL CInstallClassManager::initMenu()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CInstallClassManager::step(BYTE et)
{
	int szM =(int) MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->step(et);
		}
	}
}
void CInstallClassManager::Draw()
{
	int szM =(int) MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->Draw();
		}
	}
}
void CInstallClassManager::CallDlg(char Flag)
{

}
void CInstallClassManager::initLoadImage()
{
	
}
void CInstallClassManager::DeleteItemAll(void)
{
	
}
void CInstallClassManager::initDlgClass()
{
	CBaseDlg* pBase=NULL;
	pBase=new CWidgetUpdateDlg;
	if(pBase)
	{
		pBase->Create(CWidgetUpdateDlg::IDD);
		pBase->SetManager(this);
		pBase->initActive();
		pBase->ShowWindow(SW_HIDE);
		MemDlg.push_back(pBase);
	}
}
void CInstallClassManager::DeleteDlgClass(void)
{
	int szM = (int)MemDlg.size();
	for(int i=0; i < szM; i++)
	{ 
		if(MemDlg[i])
		{
			MemDlg[i]->DestroyWindow();
			delete MemDlg[i]; MemDlg[i]=NULL;
		}
	}
	MemDlg.clear();
}
//--------------------------------------------------------------
//|
//|드라이버 파일이 있고 드라이버 통신이 정상적일 때
//|
//---------------------------------------------------------------
BOOL CInstallClassManager::IsDriverExamination(LPCTSTR sys,LPCTSTR DeviceName)
{
	if(_SFILE::FindDriverFile(sys))
	{
		//_GRAPHICGDI::SetWaitTime(2000);	
		//if(_DEVCE::_tmain(DeviceName))
			return TRUE;
	}
	return FALSE;
}