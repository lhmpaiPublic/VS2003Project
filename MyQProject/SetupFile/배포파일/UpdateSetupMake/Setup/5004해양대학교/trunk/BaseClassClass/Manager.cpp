#include "stdAfx.h"
#include "Manager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//생성자
CManager::CManager(void)
{
	dqManager.clear();
}
//소멸자
CManager::~CManager(void)
{
	dqManager.clear();
}
void CManager::SetManger(CManager* pManager)
{
	dqManager.push_back(pManager);
}
/***************초기화 함수******************************************************/
BOOL CManager::init()
{
	return TRUE;
}
BOOL CManager::reinit()
{
	return TRUE;
}
BOOL CManager::initMenu()
{
	return TRUE;
}
/***********************진행 함수***********************************************/
void CManager::step(BYTE et)
{
}
void CManager::Draw()
{
}
void CManager::CallDlg(char Flag)
{
}
BOOL CManager::SetImageChang(UINT nID, UINT* GetnID)
{
	return TRUE;
}
